"""Compile and link the assembled mod with Windhawk's own toolchain, locally.

Windhawk builds a mod by running its bundled clang against a fixed flag set, its
own headers (windhawk_api.h, windhawk_utils.h) and the libraries listed in the
mod header's ``@compilerOptions``. Reproducing that command turns "paste into the
GUI and hope" into a local gate:

* stage 1 ``-fsyntax-only`` catches parse/type errors and cross-module signature
  mismatches - this is where the Windows 26200 adaptation's five errors showed up;
* stage 2 links a real DLL with the ``@compilerOptions`` libraries, which catches
  missing libraries such as ``VerQueryValueW`` needing ``-lversion`` (the next
  error the user hit).

What it still cannot check: runtime symbol resolution against the live Windows
build (see tools/check_symbols.py) and Windhawk engine behaviour.

Usage:
    python tools/check_compile.py [assembled.cpp] [--compiler <dir>]
        [--max-errors N] [--no-link]

The compiler directory is located through --compiler, then $WINDHAWK_COMPILER, then
the default install location. It must contain bin/clang++.exe, compile_flags.txt
and include/windhawk_api.h.
Exit codes: 0 clean, 1 compile/link error, 2 usage/tooling problem.
"""

import glob
import os
import re
import subprocess
import sys

DEFAULT_COMPILER = r'D:\Apps\Windhawk\Compiler'
DEFAULT_SOURCE = 'assembled-mod.cpp'
LINK_OUTPUT = os.path.join('tmp', 'check-mod.dll')

COMPILER_OPTIONS = re.compile(r'^//\s*@compilerOptions\s+(.*)$', re.MULTILINE)


def parse_args(argv):
    positional = []
    compiler = None
    max_errors = 25
    link = True
    release = False
    index = 1
    while index < len(argv):
        arg = argv[index]
        if arg == '--compiler' and index + 1 < len(argv):
            compiler = argv[index + 1]
            index += 2
            continue
        if arg.startswith('--compiler='):
            compiler = arg.split('=', 1)[1]
            index += 1
            continue
        if arg == '--max-errors' and index + 1 < len(argv):
            max_errors = int(argv[index + 1])
            index += 2
            continue
        if arg == '--no-link':
            link = False
            index += 1
            continue
        if arg == '--release':
            release = True
            index += 1
            continue
        if arg.startswith('-'):
            index += 1
            continue
        positional.append(arg)
        index += 1
    return positional, compiler, max_errors, link, release


def resolve_compiler(explicit):
    candidates = [explicit, os.environ.get('WINDHAWK_COMPILER'), DEFAULT_COMPILER]
    for candidate in candidates:
        if candidate and os.path.isdir(candidate):
            return candidate
    return None


def read_flags(compiler_dir):
    flags_path = os.path.join(compiler_dir, 'compile_flags.txt')
    if not os.path.exists(flags_path):
        return None
    with open(flags_path, encoding='utf-8') as handle:
        return [line.strip() for line in handle if line.strip()]


def mod_identity(source_path):
    """Read @id and @version from the mod header."""
    identity = {'id': None, 'version': None}
    with open(source_path, encoding='utf-8') as handle:
        for line in handle:
            stripped = line.strip()
            if not stripped.startswith('//'):
                break
            # `// @id   taskbar-dock-like` -> `@id   taskbar-dock-like`
            content = stripped[2:].strip()
            for key, field in (('@id', 'id'), ('@version', 'version')):
                if content.startswith(key):
                    identity[field] = content.split(None, 1)[1].strip()
    return identity


def release_flags(flags, source_path):
    """Unused in release mode; kept so the editing path stays readable."""
    return flags


def find_windhawk_lib(compiler_dir, architecture='64'):
    """Locate the engine import library the real build links against.

    Windhawk's own build passes ``<engine>/<arch>/windhawk.lib`` so that the
    ``InternalWh_*`` calls in windhawk_api.h resolve (see
    windhawk-core/core/src/services/compiler/flags.rs, build_compile_args).
    """
    candidates = []
    for root in (os.environ.get('WINDHAWK_ENGINE'),
                 os.path.join(os.path.dirname(compiler_dir), 'Engine'),
                 r'D:\Apps\Windhawk\Engine'):
        if not root:
            continue
        candidates.extend(sorted(glob.glob(os.path.join(root, '*', architecture,
                                                        'windhawk.lib')),
                                 reverse=True))
        candidates.append(os.path.join(root, architecture, 'windhawk.lib'))
    for candidate in candidates:
        if os.path.exists(candidate):
            return candidate
    return None


def windhawk_version_hex(engine_lib):
    """`0x` + major/minor/patch bytes + `00`, the WH_WINDHAWK_VERSION format."""
    version = os.path.basename(os.path.dirname(os.path.dirname(engine_lib)))
    parts = [int(part) for part in version.split('.') if part.isdigit()]
    while len(parts) < 3:
        parts.append(0)
    return '0x{:02X}{:02X}{:02X}00'.format(*parts[:3])


def release_command(clang, include_dir, source_path, output_path, engine_lib):
    """The exact argument vector Windhawk uses to build a mod.

    Mirrors build_compile_args(): the optimized, CFG-marked shared library,
    stripped, with the Windows-version defines, the WH_* macros, the engine
    import library and the mod's own @compilerOptions. Notably it does NOT
    define WH_EDITING - that macro is for the editor only and turns Wh_Log into
    an empty inline function.
    """
    identity = mod_identity(source_path)
    if not identity['id'] or not identity['version']:
        raise SystemExit('error: cannot read @id/@version from the mod header')
    return ([clang, '-I', include_dir, '-std=c++23', '-O2',
             '-ffp-exception-behavior=maytrap', '-mguard=cf-nochecks',
             '-shared', '-s',
             '-DUNICODE', '-D_UNICODE',
             '-Wno-unneeded-internal-declaration', '-Wno-deprecated-declarations',
             '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00', '-D_WIN32_IE=0x0A00',
             '-DNTDDI_VERSION=0x0A000008',
             '-D__USE_MINGW_ANSI_STDIO=0', '-DWH_MOD',
             f'-DWH_MOD_ID=L"{identity["id"]}"',
             f'-DWH_MOD_VERSION=L"{identity["version"]}"',
             f'-DWH_WINDHAWK_VERSION={windhawk_version_hex(engine_lib)}',
             engine_lib,
             '-x', 'c++', source_path,
             '-include', 'windhawk_api.h',
             '-target', 'x86_64-w64-mingw32',
             '-Wl,--export-all-symbols',
             '-o', output_path]
            + compiler_options(source_path))


def compiler_options(source_path):
    with open(source_path, encoding='utf-8') as handle:
        text = handle.read()
    match = COMPILER_OPTIONS.search(text)
    if not match:
        return []
    return match.group(1).split()


def report(output, max_errors):
    shown = 0
    for line in output.split('\n'):
        if 'error:' in line or 'undefined symbol' in line or '>>> referenced by' in line:
            print(f'  {line.strip()[:220]}')
            shown += 1
            if shown >= max_errors:
                print(f'  ... more diagnostics suppressed (--max-errors {max_errors})')
                break


def run(command):
    completed = subprocess.run(command, capture_output=True, text=True,
                               encoding='utf-8', errors='replace')
    return completed.returncode, (completed.stdout or '') + (completed.stderr or '')


def main(argv):
    positional, explicit_compiler, max_errors, link, release = parse_args(argv)
    source = positional[0] if positional else DEFAULT_SOURCE
    if not os.path.exists(source):
        print(f'error: missing source: {source}', file=sys.stderr)
        return 2

    compiler_dir = resolve_compiler(explicit_compiler)
    if compiler_dir is None:
        print('error: Windhawk compiler directory not found; pass --compiler <dir> '
              'or set WINDHAWK_COMPILER', file=sys.stderr)
        return 2

    clang = os.path.join(compiler_dir, 'bin', 'clang++.exe')
    include_dir = os.path.join(compiler_dir, 'include')
    flags = read_flags(compiler_dir)
    for path, label in ((clang, 'bin/clang++.exe'), (include_dir, 'include/'),
                        (flags, 'compile_flags.txt')):
        if not path:
            print(f'error: {label} missing under {compiler_dir}', file=sys.stderr)
            return 2

    if release:
        engine_lib = find_windhawk_lib(compiler_dir)
        if not engine_lib:
            print('error: windhawk.lib not found; set WINDHAWK_ENGINE to the '
                  'Engine directory', file=sys.stderr)
            return 2
        os.makedirs(os.path.dirname(LINK_OUTPUT) or '.', exist_ok=True)
        command = release_command(clang, include_dir, source, LINK_OUTPUT,
                                  engine_lib)
        print(f'compiler: {clang}')
        print(f'engine  : {engine_lib}')
        print(f'flags   : {" ".join(command[2:])}')
        code, output = run(command)
        if code != 0:
            print('RELEASE BUILD FAILED')
            report(output, max_errors)
            return 1
        size = os.path.getsize(LINK_OUTPUT)
        print(f'link    : OK -> {LINK_OUTPUT} ({size} bytes)')
        print('COMPILES AND LINKS CLEAN (release, as Windhawk builds it)')
        return 0

    print(f'compiler: {clang}')
    print(f'flags   : {" ".join(flags)}')

    syntax = [clang, '-fsyntax-only', '-I', include_dir, '-ferror-limit=0'] + flags + [source]
    code, output = run(syntax)
    if code != 0:
        print('SYNTAX FAILED')
        report(output, max_errors)
        return 1
    print('syntax  : OK')

    if not link:
        print('COMPILES CLEAN (link stage skipped)')
        return 0

    libs = compiler_options(source)
    os.makedirs(os.path.dirname(LINK_OUTPUT) or '.', exist_ok=True)
    # The mod calls InternalWh_* which the engine resolves at load time. lld leaves
    # those unresolved in a shared library by default (and rejects the GNU
    # --allow-shlib-undefined spelling), so no extra flag is needed here.
    link_command = ([clang, '-I', include_dir, '-shared', '-o', LINK_OUTPUT]
                    + flags + [source] + libs)
    code, output = run(link_command)
    print(f'libs    : {" ".join(libs) if libs else "(none declared)"}')
    if code != 0:
        print('LINK FAILED')
        report(output, max_errors)
        return 1

    size = os.path.getsize(LINK_OUTPUT)
    print(f'link    : OK -> {LINK_OUTPUT} ({size} bytes)')
    print('COMPILES AND LINKS CLEAN')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
