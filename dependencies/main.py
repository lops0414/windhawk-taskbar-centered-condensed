from abc import ABC, abstractmethod
import os
import requests
import re
import subprocess

from art import *

# Active upstream inputs are pinned to an immutable 6-character commit prefix, never a
# movable ref. Resolve a full commit SHA first, then put its unique 6-hex prefix here and
# rebuild the corresponding patch with tools/make_patch.py --write whenever it changes.
UPSTREAM_PIN_RE = re.compile(r"^[0-9a-f]{6}$")


def validate_upstream_pin(hash_sha):
    if not isinstance(hash_sha, str) or not UPSTREAM_PIN_RE.fullmatch(hash_sha):
        raise ValueError(
            "upstream pin must be exactly 6 lowercase hex characters from a full commit SHA; "
            "branches, tags, HEAD and longer abbreviations are not allowed: "
            f"{hash_sha!r}")
    return hash_sha

# 初始定义（后续会被主函数覆盖）
mod_parts_dir = "mod-parts"
hooks_dir = os.path.join(mod_parts_dir, "hooks")

# Absolute paths, so injection works no matter which directory the generator is
# started from.
MOD_PARTS_DIR = os.path.normpath(
    os.path.join(os.path.dirname(os.path.abspath(__file__)), os.pardir, "mod-parts"))
HOOKS_DIR = os.path.join(MOD_PARTS_DIR, "hooks")


def read_file(path):
    with open(path, 'r', encoding='utf-8') as f:
        contents = f.read()
    return contents



def generate_slash_block(name):
    name = text2art(name, font="starwars")
    padding_length = max(len(line) for line in name.splitlines()) + 12
    name = '\n'.join(['////  ' + line + '  ////' for line in name.splitlines()])

    line_of_slashes = "/" * padding_length
    total_padding = padding_length - len(name) - 2
    left_padding = total_padding // 2
    right_padding = total_padding - left_padding
    content = f"""{line_of_slashes}
{line_of_slashes}
{line_of_slashes}
{'/' * left_padding}{name}{'/' * right_padding}
{line_of_slashes}
{line_of_slashes}
{line_of_slashes}
"""
    return content


######################################################################


class URLProcessor(ABC):
    def __init__(self, url, name, injection_order):
        self.url = url
        self.name = name
        self.injection_order = injection_order

        if os.path.exists("main.py"):
            self.output_folder = "modified-dependencies"
        else:
            self.output_folder = os.path.join("dependencies", "modified-dependencies")

        os.makedirs(self.output_folder, exist_ok=True)
        self.repo_root = os.path.abspath(
            os.path.join(os.path.dirname(__file__), os.pardir))
        self.patch_file = None

    def format_content(self, content):
        return content

    def download(self):
        # raw.githubusercontent.com times out often enough to break CI-like runs, so
        # retry transient failures. A real failure (non-200 after the retries) still
        # raises, so a broken pin is never silently accepted.
        last_error = None
        for attempt in range(1, 4):
            try:
                response = requests.get(self.url, timeout=60)
                if response.status_code == 200:
                    return response.text
                last_error = f"HTTP {response.status_code}"
            except requests.exceptions.RequestException as error:
                last_error = str(error)
            print(f"download attempt {attempt} failed for {self.url}: {last_error}")
        raise Exception(f"Failed to download {self.url}: {last_error}")

    def save(self, content, filename):
        filename = self.injection_order + "_" + filename
        filepath = os.path.join(self.output_folder, filename)
        with open(filepath, "w", encoding="utf-8", newline='\n') as file:
            file.write(content)
        print(f"Saved: {filepath}")
        return filepath

    def apply_generic_renames(self, content):
        """Rename the symbols that would clash once the mods are assembled."""
        content = re.sub(r"//\s+==WindhawkMod==.*?WindhawkModSettings==\s+(?=#include)",
                         "", content, flags=re.DOTALL)
        content = re.sub("g_settings", "g_settings_" + self.name.lower(), content,
                         flags=re.DOTALL)
        content = re.sub(r'Wh_Log\(L\">\"\);', r'', content, flags=re.DOTALL)
        content = re.sub(r"LoadSettings\(\)", r"LoadSettings" + self.name + "()",
                         content, flags=re.DOTALL)
        content = re.sub(r"ApplySettings\(", r"ApplySettings" + self.name + "(",
                         content, flags=re.DOTALL)
        content = re.sub(r"HookTaskbarDllSymbols\(\)",
                         r"HookTaskbarDllSymbols" + self.name + "()", content,
                         flags=re.DOTALL)
        content = re.sub(r"Wh_ModInit\(\)", r"Wh_ModInit" + self.name + "()",
                         content, flags=re.DOTALL)
        content = re.sub(r"Wh_ModAfterInit\(\)", r"Wh_ModAfterInit" + self.name + "()",
                         content, flags=re.DOTALL)
        content = re.sub(r"Wh_ModBeforeUninit\(\)",
                         r"Wh_ModBeforeUninit" + self.name + "()", content,
                         flags=re.DOTALL)
        content = re.sub(r"Wh_ModUninit\(\)", r"Wh_ModUninit" + self.name + "()",
                         content, flags=re.DOTALL)
        content = re.sub(r"\bWh_ModSettingsChanged\b", "Wh_ModSettingsChanged" + self.name,
                         content)
        content = re.sub(r"g_taskbarViewDllLoaded",
                         r"g_taskbarViewDllLoaded" + self.name, content,
                         flags=re.DOTALL)
        return content

    def inject_parts(self, content):
        """Insert the mod-parts this mod has to own in the assembly.

        These blocks are shared source files, not upstream edits, so they are
        injected here instead of being carried by the patch: that keeps the patch
        limited to the real changes.
        """
        return content

    def render_before_patch(self):
        """File content right before the patch is applied.

        tools/make_patch.py uses this exact function, so a generated patch is
        always expressed against the bytes the generator actually writes.
        """
        content = self.download().strip()
        content = self.apply_generic_renames(content)
        content = self.inject_parts(content)
        # Same substitutions the assembler applies, done here as well so the
        # patch never has to repeat a rename that assemble-mod.py already does.
        content = content.replace("LoadLibrary(L", "GetModuleHandle(L")
        content = content.replace("WindhawkUtils::Wh_SetFunctionHookT",
                                  "WindhawkUtils::SetFunctionHook")
        return generate_slash_block(self.name) + content

    def process(self):
        # What is left after this is carried by the patch, which only contains
        # edits that change the generated code - never formatting.
        content = self.render_before_patch()
        filename = self.url.split("/")[-1] or "output.mod"
        self.save(content, filename)
        self.apply_patch()

    def apply_patch(self):
        if not self.patch_file:
            return
        patch_path = os.path.join(self.repo_root, self.patch_file)
        if not os.path.exists(patch_path):
            raise RuntimeError(f"missing patch file: {patch_path}")
        # The patch is a diff between LF files, but a checkout with core.autocrlf=true
        # leaves CRLF in the working tree and then not a single context line matches the
        # tree the generator just wrote. Normalise the patch instead of depending on the
        # machine's git configuration.
        with open(patch_path, "rb") as handle:
            patch_bytes = handle.read().replace(b"\r\n", b"\n")
        result = subprocess.run(["git", "apply", "-"], cwd=self.repo_root,
                                input=patch_bytes, capture_output=True)
        if result.returncode != 0:
            raise RuntimeError(
                f"Failed to apply patch {patch_path}: "
                f"{result.stderr.decode('utf-8', 'replace').strip()}")


######################################################################

class TaskbarIconSizeMod(URLProcessor):
    def __init__(self, hash_sha: str):
        hash_sha = validate_upstream_pin(hash_sha)
        base_url_template = "https://raw.githubusercontent.com/ramensoftware/windhawk-mods/{}/mods/taskbar-icon-size.wh.cpp"
        url = base_url_template.format(hash_sha)
        super().__init__(url, "TBIconSize", "a")
        self.patch_file = os.path.join("dependencies", "patches", "a_taskbar-icon-size.wh.cpp.patch")

    def inject_parts(self, content):
        block = "\n".join(
            read_file(os.path.join(MOD_PARTS_DIR, name))
            for name in ("taskbar-states.cpp", "g_settings.cpp", "top-level-variables.cpp")
        )
        injected = "\n" + block + "\nSTDAPI GetDpiForMonitor"
        new_content, count = re.subn(r'STDAPI GetDpiForMonitor',
                                     lambda _match: injected, content, count=1)
        if count != 1:
            raise RuntimeError(
                "could not inject taskbar-states/g_settings/top-level-variables")
        return new_content

######################################################################


class StartButtonPosition(URLProcessor):
    def __init__(self, hash_sha: str):
        hash_sha = validate_upstream_pin(hash_sha)
        base_url_template = "https://raw.githubusercontent.com/ramensoftware/windhawk-mods/{}/mods/taskbar-start-button-position.wh.cpp"
        url = base_url_template.format(hash_sha)
        super().__init__(url, "StartButtonPosition", "b")
        self.patch_file = os.path.join(
            "dependencies", "patches",
            "b_taskbar-start-button-position.wh.cpp.patch")

    def inject_parts(self, content):
        injected = [
            (r"WindhawkUtils::SYMBOL_HOOK taskbarDllHooks\[\] = \{",
             lambda match: match.group(0) + read_file(
                 os.path.join(HOOKS_DIR, "taskbar.dll_sigs.cpp")),
             "taskbar.dll_sigs.cpp"),
            (r"WindhawkUtils::SYMBOL_HOOK symbolHooks\[\] = \{",
             lambda match: match.group(0) + read_file(
                 os.path.join(HOOKS_DIR, "Taskbar.View.dll_sigs.cpp")),
             "Taskbar.View.dll_sigs.cpp"),
            (r"bool HookTaskbarDllSymbolsStartButtonPosition\(\) \{",
             lambda _match: read_file(
                 os.path.join(HOOKS_DIR, "taskbar.dll_methods.cpp"))
             + "bool HookTaskbarDllSymbolsStartButtonPosition() {",
             "taskbar.dll_methods.cpp"),
            (r"bool HookTaskbarViewDllSymbols\(HMODULE module\) \{",
             lambda _match: read_file(
                 os.path.join(HOOKS_DIR, "Taskbar.View.dll_methods.cpp"))
             + "bool HookTaskbarViewDllSymbolsStartButtonPosition(HMODULE module) {",
             "Taskbar.View.dll_methods.cpp"),
        ]
        for pattern, replacement, name in injected:
            content, count = re.subn(pattern, replacement, content, count=1,
                                     flags=re.MULTILINE | re.DOTALL)
            if count != 1:
                raise RuntimeError(f"could not inject {name}")
        return content

######################################################################

class TaskbarStylerMod(URLProcessor):
    def __init__(self, hash_sha: str):
        hash_sha = validate_upstream_pin(hash_sha)
        base_url_template = "https://raw.githubusercontent.com/ramensoftware/windhawk-mods/{}/mods/windows-11-taskbar-styler.wh.cpp"
        url = base_url_template.format(hash_sha)
        super().__init__(url, "BlurBrush", "c")

    def format_content(self, content):
        content = content.split("#include <initguid.h>")[1]
        content = "#include <initguid.h>\n" + content
        content = content.split("void SetOrClearValue")[0]
        content = content.strip()
        if not (content.startswith("#include") and content.endswith("////////////////////////////////////////////////////////////////////////////////")):
            raise ValueError("Content must start w/ include and end with '/+'")
        return content


######################################################################

def generate_mod_art():
    print(generate_slash_block("WinDock"))


# Immutable upstream pins. Each prefix uniquely resolves to the full commit named beside it.
PIN_TASKBAR_ICON_SIZE = "318865"       # 3188655e208afff19e3cd85523aaeb949df54315, v1.3.11
PIN_START_BUTTON_POSITION = "54e95f"   # 54e95fd3803a9905cd554a31e1b0c9cab8130665, v1.3.5


def build_mods():
    return [
        TaskbarIconSizeMod(hash_sha=PIN_TASKBAR_ICON_SIZE),
        StartButtonPosition(hash_sha=PIN_START_BUTTON_POSITION),
        # TaskbarStylerMod(hash_sha="423d96")  # intentionally inactive, not part of WinDock
    ]


def process_all_mods():
    generate_mod_art()
    for m in build_mods():
        print(f"Processing: {m.name} \n  | download links: {m.url}")
        # Failures are not swallowed: a stale dependency mod would make the
        # assembled output look fine while it is not.
        m.process()


if __name__ == "__main__":
    script_path = os.path.abspath(__file__)
    script_dir = os.path.dirname(script_path)
    mod_parts_dir = os.path.normpath(os.path.join(script_dir, "..", "mod-parts"))
    hooks_dir = os.path.join(mod_parts_dir, "hooks")
    
    process_all_mods()