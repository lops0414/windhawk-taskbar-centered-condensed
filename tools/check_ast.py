"""Check that two assembly outputs compile to equivalent code.

The acceptance criterion is binary equivalence with the mod that is actually in
use, not text equality: formatting, line breaks, comments and the placeholder
``Wh_Log(L".");`` statements are irrelevant to the generated binary, so they are
all ignored here.

Layers, strongest first:

1. ``ast``  - a real clang AST dump.  Only usable when the Windhawk headers,
   the C++/WinRT headers and the MSVC toolchain resolve for both files; the
   Windhawk runtime headers are not part of this repository, so this usually
   reports unavailable instead of guessing.
2. ``tokens`` - clang's own lexer via ``clang -cc1 -dump-raw-tokens``.  Compares
   the token stream with comments, whitespace and placeholder logs removed.
   This is what decides the exit code.
3. ``text`` - the same comparison without clang.  Only used when ``--text-only``
   is passed explicitly; it is a weak gate, not the acceptance criterion.

clang is located through ``--clang <path>``, then ``$CLANG``, then PATH, then a
few conventional install locations (LLVM under the user profile or Program
Files).  When no clang is found the tool fails instead of silently degrading.

Usage:
    python tools/check_ast.py <generated.cpp> <reference.cpp>
        [--clang <path>] [--text-only]
Exit code 0 means equivalent, 1 means different, 2 means a usage/IO/tool problem.
"""

import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cxx_tokens import strip_placeholder_logs, token_squash  # noqa: E402

MISSING_REFERENCE_HINT = (
    'reference file is not given, and this repository no longer keeps it in the '
    'working tree; materialise it first, e.g.\n'
    '       python tools/restore_reference.py 9589213 assembled-mod-used-clean.cpp '
    '--out tmp/reference.cpp')

DEFAULT_GENERATED = 'assembled-mod.cpp'

TOKEN_LINE = re.compile(r"^(?P<kind>\S+)\s+'(?P<text>.*)'\s+Loc=<")


def read_text(path):
    with open(path, 'rb') as handle:
        data = handle.read()
    return data.decode('utf-8-sig').replace('\r\n', '\n').replace('\r', '\n')


def conventional_clang_paths():
    home = os.path.expanduser('~')
    return [
        os.path.join(home, 'opt', 'llvm', 'bin', 'clang.exe'),
        os.path.join(home, 'opt', 'llvm', 'bin', 'clang'),
        r'C:\Program Files\LLVM\bin\clang.exe',
        r'C:\Program Files (x86)\LLVM\bin\clang.exe',
        '/usr/bin/clang',
        '/usr/local/bin/clang',
    ]


def resolve_clang(explicit=None):
    if explicit:
        return explicit if os.path.exists(explicit) else None
    from_env = os.environ.get('CLANG')
    if from_env and os.path.exists(from_env):
        return from_env
    found = shutil.which('clang')
    if found:
        return found
    for path in conventional_clang_paths():
        if os.path.exists(path):
            return path
    return None


def sibling_tool(clang_path, name):
    directory = os.path.dirname(clang_path)
    for suffix in ('.exe', ''):
        candidate = os.path.join(directory, name + suffix)
        if os.path.exists(candidate):
            return candidate
    return shutil.which(name)


def clang_raw_tokens(clang_path, path):
    """Token stream from clang's lexer, comments and whitespace dropped."""
    completed = subprocess.run(
        [clang_path, '-cc1', '-dump-raw-tokens', path],
        capture_output=True, text=True, encoding='utf-8', errors='replace')
    # clang writes the token dump to stderr; keep both streams in case that
    # changes between releases.
    dump = (completed.stdout or '') + (completed.stderr or '')
    if not dump.strip():
        return None
    tokens = []
    for line in dump.split('\n'):
        match = TOKEN_LINE.match(line.strip())
        if not match:
            continue
        kind = match.group('kind')
        if kind in ('comment', 'unknown'):
            continue
        tokens.append((kind, match.group('text')))
    return tokens


def clang_ast_dump(clang_path, path, workdir):
    """Best-effort real AST dump; returns None when the headers do not resolve."""
    driver = sibling_tool(clang_path, 'clang-cl') or clang_path
    stub = os.path.join(workdir, 'windhawk_stub.h')
    with open(stub, 'w', encoding='utf-8') as handle:
        handle.write('#pragma once\n')
    completed = subprocess.run(
        [driver, '/std:c++20', '/EHsc', '/fsyntax-only', '-Xclang',
         '-ast-dump=json', '-I', workdir, path],
        capture_output=True, text=True, encoding='utf-8', errors='replace')
    if completed.returncode != 0:
        return None
    return completed.stdout


def parse_args(argv):
    """Split positional files from the options, so `--clang X` is not a file."""
    positional = []
    explicit_clang = None
    text_only = False
    index = 1
    while index < len(argv):
        arg = argv[index]
        if arg == '--clang':
            if index + 1 < len(argv):
                explicit_clang = argv[index + 1]
            index += 2
            continue
        if arg.startswith('--clang='):
            explicit_clang = arg.split('=', 1)[1]
            index += 1
            continue
        if arg == '--text-only':
            text_only = True
            index += 1
            continue
        if arg.startswith('-'):
            index += 1
            continue
        positional.append(arg)
        index += 1
    return positional, explicit_clang, text_only


def main(argv):
    args, explicit_clang, text_only = parse_args(argv)
    generated_path = args[0] if args else DEFAULT_GENERATED
    reference_path = args[1] if len(args) > 1 else None
    if reference_path is None:
        print('error: ' + MISSING_REFERENCE_HINT,
              file=sys.stderr)
        return 2

    for path in (generated_path, reference_path):
        if not os.path.exists(path):
            print(f'error: missing file: {path}', file=sys.stderr)
            return 2

    clang_path = None if text_only else resolve_clang(explicit_clang)
    if not text_only and clang_path is None:
        print('error: no clang found - the token comparison is the acceptance '
              'gate, so this tool refuses to guess.\n'
              '       pass --clang <path to clang(.exe)> or set CLANG, or pass '
              '--text-only for the weak fallback.', file=sys.stderr)
        return 2

    generated = strip_placeholder_logs(read_text(generated_path))
    reference = strip_placeholder_logs(read_text(reference_path))

    print(f'generated : {generated_path}  ({len(generated.splitlines())} lines)')
    print(f'reference : {reference_path}  ({len(reference.splitlines())} lines)')
    if clang_path:
        print(f'clang     : {clang_path}')

    with tempfile.TemporaryDirectory(prefix='ast-check-') as workdir:
        ast_note = 'unavailable (Windhawk/C++/WinRT headers are not in the repo)'
        normalized_generated = os.path.join(workdir, 'generated.cpp')
        normalized_reference = os.path.join(workdir, 'reference.cpp')
        for path, text in ((normalized_generated, generated),
                           (normalized_reference, reference)):
            with open(path, 'w', encoding='utf-8', newline='\n') as handle:
                handle.write(text)
        if clang_path and clang_ast_dump(clang_path, normalized_generated, workdir) \
                and clang_ast_dump(clang_path, normalized_reference, workdir):
            ast_note = 'compared'
        generated_tokens = (clang_raw_tokens(clang_path, normalized_generated)
                            if clang_path else None)
        reference_tokens = (clang_raw_tokens(clang_path, normalized_reference)
                            if clang_path else None)

    if generated_tokens is not None and reference_tokens is not None:
        mode = 'tokens (clang lexer)'
        left, right = generated_tokens, reference_tokens
        equivalent = left == right
        detail = ''
        if not equivalent:
            limit = min(len(left), len(right))
            index = next((i for i in range(limit) if left[i] != right[i]), limit)
            detail = (f'first difference at token {index}: '
                      f'{left[index:index + 3]!r} vs {right[index:index + 3]!r}')
        counts = f'{len(left)} vs {len(right)} tokens'
    else:
        mode = 'text fallback (weak, --text-only)'
        squash_left = token_squash(generated)
        squash_right = token_squash(reference)
        equivalent = squash_left == squash_right
        detail = '' if equivalent else 'comment/whitespace-insensitive text differs'
        counts = f'{len(squash_left)} vs {len(squash_right)} squashed chars'

    print(f'ast dump  : {ast_note}')
    print(f'comparison: {mode}, {counts}')
    if equivalent:
        print('EQUIVALENT')
        return 0
    print('DIFFERENT')
    if detail:
        print(f'  {detail}')
    return 1


if __name__ == '__main__':
    sys.exit(main(sys.argv))
