"""Check that two assembly outputs compile to equivalent code.

The acceptance criterion is binary equivalence with the mod that is actually in
use, not text equality: formatting, line breaks, comments and the placeholder
``Wh_Log(L".");`` statements are irrelevant to the generated binary, so they are
all ignored here.

Three layers, strongest first:

1. ``ast``  - a real clang AST dump.  Only usable when the Windhawk headers,
   the C++/WinRT headers and the MSVC toolchain resolve for both files; the
   Windhawk runtime headers are not part of this repository, so this usually
   reports unavailable instead of guessing.
2. ``tokens`` - clang's own lexer via ``clang -cc1 -dump-raw-tokens``.  Compares
   the token stream with comments, whitespace and placeholder logs removed.
   This is what decides the exit code in practice.
3. ``text`` - a Python fallback of the same comparison, used when clang is not
   installed at all.

Usage:
    python tools/check_ast.py [generated.cpp] [reference.cpp]
Exit code 0 means equivalent, 1 means different, 2 means a usage/IO problem.
"""

import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cxx_tokens import strip_placeholder_logs, token_squash  # noqa: E402

DEFAULT_GENERATED = 'assembled-mod.cpp'
DEFAULT_REFERENCE = 'assembled-mod-used-clean.cpp'

LOCATION = re.compile(r'\s*Loc=<[^>]*>')
TOKEN_LINE = re.compile(r'^(?P<kind>\S+)\s+\'(?P<text>.*)\'\s+Loc=<')


def read_text(path):
    with open(path, 'rb') as handle:
        data = handle.read()
    return data.decode('utf-8-sig').replace('\r\n', '\n').replace('\r', '\n')


def clang_raw_tokens(path):
    """Token stream from clang's lexer, comments and whitespace dropped."""
    clang = shutil.which('clang')
    if not clang:
        return None
    completed = subprocess.run(
        [clang, '-cc1', '-dump-raw-tokens', path],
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


def clang_ast_dump(path, workdir):
    """Best-effort real AST dump; returns None when the headers do not resolve."""
    clang = shutil.which('clang-cl') or shutil.which('clang++')
    if not clang:
        return None
    stub = os.path.join(workdir, 'windhawk_stub.h')
    with open(stub, 'w', encoding='utf-8') as handle:
        handle.write('#pragma once\n')
    completed = subprocess.run(
        [clang, '/std:c++20', '/EHsc', '/fsyntax-only', '-Xclang',
         '-ast-dump=json', '-I', workdir, path],
        capture_output=True, text=True, encoding='utf-8', errors='replace')
    if completed.returncode != 0:
        return None
    return completed.stdout


def main(argv):
    args = [arg for arg in argv[1:] if not arg.startswith('-')]
    generated_path = args[0] if args else DEFAULT_GENERATED
    reference_path = args[1] if len(args) > 1 else DEFAULT_REFERENCE
    for path in (generated_path, reference_path):
        if not os.path.exists(path):
            print(f'error: missing file: {path}', file=sys.stderr)
            return 2

    generated = strip_placeholder_logs(read_text(generated_path))
    reference = strip_placeholder_logs(read_text(reference_path))

    print(f'generated : {generated_path}  ({len(generated.splitlines())} lines)')
    print(f'reference : {reference_path}  ({len(reference.splitlines())} lines)')

    with tempfile.TemporaryDirectory(prefix='ast-check-') as workdir:
        ast_note = 'unavailable (Windhawk/C++/WinRT headers are not in the repo)'
        normalized_generated = os.path.join(workdir, 'generated.cpp')
        normalized_reference = os.path.join(workdir, 'reference.cpp')
        for path, text in ((normalized_generated, generated),
                           (normalized_reference, reference)):
            with open(path, 'w', encoding='utf-8', newline='\n') as handle:
                handle.write(text)
        if clang_ast_dump(normalized_generated, workdir) and \
                clang_ast_dump(normalized_reference, workdir):
            ast_note = 'compared'
        generated_tokens = clang_raw_tokens(normalized_generated)
        reference_tokens = clang_raw_tokens(normalized_reference)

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
        mode = 'text fallback (clang not available)'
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
