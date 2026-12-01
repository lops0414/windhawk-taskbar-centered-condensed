import glob
import os
import re
import sys

# @version is locked while the assembled output is being reconciled against the
# reference artifact; override with `python assemble-mod.py --version X.Y.Z`.
LOCKED_VERSION = "1.4.251"

TYPE_MAP = {
    "signed int": "Integer (whole number)",
    "int": "Integer (whole number)",
    "unsigned int": "Non-negative integer",
    "float": "Decimal number",
    "double": "Decimal number",
    "string": "Text",
    "bool": "Boolean (true/false)"
}


def generate_options_table(mod_settings_contents):
    blocks = [b.strip() for b in mod_settings_contents.strip().split('\n\n') if b.strip()]
    props = {}
    for index, block in enumerate(blocks):
        lines = block.splitlines()
        first_line_match = re.match(r'-\s*(\S+):\s*(.*)', lines[0])
        if not first_line_match:
            continue
        prop = first_line_match.group(1)
        prop_code = f"`{prop}`"
        name = description = type_info = ""
        for line in lines[1:]:
            line = line.strip()
            if line.startswith('$name:'):
                name = line.split(':', 1)[1].strip()
            elif line.startswith('$description:'):
                description = line.split(':', 1)[1].strip()
            elif line.startswith('$type:'):
                type_info = line.split(':', 1)[1].strip()
        user_friendly_type = TYPE_MAP.get(type_info, type_info)
        props[prop] = (index, (prop_code, name, description, user_friendly_type))
    rows = [row for _, row in sorted(props.values(), key=lambda item: item[0])]

    header = "| Property | Name | Description | Accepted values |\n| --- | --- | --- | --- |"
    table_rows = "\n".join(f"| {prop} | {name} | {desc} | {type} |" for prop, name, desc, type in rows)
    table_md = f"{header}\n{table_rows}"
    return table_md


def remove_options_section(readme_contents):
    pattern = re.compile(r"(?:^|\n)#\s*Options\b.*?(?=\n##\s|\Z)", re.DOTALL)
    new_contents, _ = pattern.subn("\n", readme_contents)
    return new_contents.strip()


def read_file(path):
    with open(path, 'r', encoding='utf-8') as f:
        contents = f.read()
    return contents


def remove_cpp_comments(code: str) -> str:
    code = re.sub(r'/\*.*?\*/', '', code, flags=re.DOTALL)
    code = re.sub(r'//.*', '', code)
    code = '\n'.join(line for line in (l.strip() for l in code.splitlines()) if line)
    return code


def write_file(path, content):
    with open(path, 'w') as f:
        f.write(content)


def read_version(version_file_path):
    if not os.path.exists(version_file_path):
        return None
    with open(version_file_path, 'r', encoding='utf-8') as f:
        version = f.read().strip()
    return version if version else None


def main(major_minor="1.4", version_override=None):
    base_dir = os.path.dirname(os.path.abspath(__file__))
    version_file_path = os.path.join(base_dir, 'mod-parts', 'mod-build-version.txt')

    # The version is locked on purpose: while the assembled output is being
    # reconciled against the reference artifact, an auto-incremented @version
    # would make every run differ in the header and hide real diffs.
    version = version_override or LOCKED_VERSION or f"{major_minor}.0"
    current_version = read_version(version_file_path)
    if current_version is not None and current_version != version:
        print(f"warning: {version_file_path} holds {current_version}, "
              f"locking it to {version}")

    with open(version_file_path, 'w', encoding='utf-8') as f:
        f.write(version)

    readme_path = os.path.join(base_dir, 'README.md')
    dependencies_dir_path = os.path.join(base_dir, 'dependencies', 'modified-dependencies')
    output_path = os.path.join(base_dir, 'assembled-mod.cpp')

    readme_contents = read_file(readme_path)
    header_contents = read_file(os.path.join(base_dir, 'mod-parts', 'win-dock-mod-header.txt'))
    mod_settings_contents = read_file(os.path.join(base_dir, 'mod-parts', 'mod-settings.yml'))

    options_table = generate_options_table(mod_settings_contents)
    options_section = f"# Options\n{options_table}\n"

    readme_no_options = remove_options_section(readme_contents).rstrip()
    new_readme_contents = f"{readme_no_options}\n{options_section}".strip()
    with open(readme_path, 'w', encoding='utf-8') as f:
        f.write(new_readme_contents)

    new_readme_for_header = new_readme_contents  # Use the updated README
    header_contents = header_contents.replace('{read_me_contents}', new_readme_for_header.strip())
    mod_settings_block = re.sub(r'^\s*\$type:.*$', '', mod_settings_contents, flags=re.MULTILINE).strip()
    mod_settings_block = re.sub(r'\n{2,}', '\n', mod_settings_block)
    header_contents = header_contents.replace('{mod_settings}', mod_settings_block)
    header_contents = header_contents.replace('{version_code}', version)

    merged_contents = header_contents.rstrip() + "\n"
    dependency_files = sorted(
        path
        for path in glob.glob(os.path.join(dependencies_dir_path, '*.cpp'))
        if '-modified' not in os.path.basename(path)
    )
    for cpp_file_path in dependency_files:
        with open(cpp_file_path, 'r', encoding='utf-8') as f:
            cpp_contents = f.read().rstrip('\n')
            merged_contents += f"{cpp_contents}\n"

    # The reference artifact keeps each mod-part's own line layout and joins the
    # header, the dependency mods and the parts with a single newline. Debug-log
    # injection and blank-line collapsing are gone: they made the injection point
    # depend on surrounding code, which is what kept the output from converging.
    part_files = [
        'ascii-art-and-imports.cpp',
        'utils-style-xml.cpp',
        'utils-string.cpp',
        'utils-debouncer.cpp',
        'utils-apply-style-helpers.cpp',
        'win-dock-mod.cpp',
    ]
    chunks = [merged_contents.strip()]
    for part_name in part_files:
        chunks.append(read_file(os.path.join(base_dir, 'mod-parts', part_name)).strip())
    merged_contents = "\n".join(chunks)

    merged_contents = merged_contents.replace("LoadLibrary(L", "GetModuleHandle(L")
    merged_contents = merged_contents.replace(
        "WindhawkUtils::Wh_SetFunctionHookT",
        "WindhawkUtils::SetFunctionHook",
    )
    merged_contents = merged_contents.strip()
    with open(output_path, 'w', encoding='utf-8', newline='') as f:
        f.write(merged_contents)

    print("Saved assembled mod")


if __name__ == '__main__':
    from dependencies import main as dependency_maker

    version_override = None
    argv = sys.argv[1:]
    for index, arg in enumerate(argv):
        if arg == '--version' and index + 1 < len(argv):
            version_override = argv[index + 1]
        elif arg.startswith('--version='):
            version_override = arg.split('=', 1)[1]

    dependency_maker.process_all_mods()
    main(version_override=version_override)
