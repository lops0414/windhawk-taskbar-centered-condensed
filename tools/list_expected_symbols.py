"""List the symbol signatures the mod asks Windhawk to resolve.

Windhawk's SYMBOL_HOOK entries carry MSVC undecorated signatures such as
``public: virtual void __cdecl CTaskBand::RemoveIcon(struct ITaskItem *)``.
They are written as raw string literals ``LR"(...)"`` next to the hook that uses
them.  This tool extracts every such literal together with its source location so
the set can be checked against the symbols of the Windows build that is actually
installed.

Usage:
    python tools/list_expected_symbols.py [--json out.json]
"""

import glob
import json
import os
import re
import sys

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

SOURCE_GLOBS = [
    'mod-parts/*.cpp',
    'mod-parts/hooks/*.cpp',
    'dependencies/modified-dependencies/*.wh.cpp',
]

RAW_START = 'LR"('
RAW_END = ')"'


def strip_comments(text):
    """Drop // and /* */ comments so commented-out symbols are not reported."""
    out = []
    index = 0
    length = len(text)
    while index < length:
        pair = text[index:index + 2]
        if pair == '//':
            newline = text.find('\n', index)
            index = length if newline == -1 else newline
            continue
        if pair == '/*':
            end = text.find('*/', index + 2)
            index = length if end == -1 else end + 2
            continue
        out.append(text[index])
        index += 1
    return ''.join(out)


def extract(path):
    text = strip_comments(open(path, encoding='utf-8').read())
    results = []
    cursor = 0
    while True:
        start = text.find(RAW_START, cursor)
        if start == -1:
            break
        body_start = start + len(RAW_START)
        end = text.find(RAW_END, body_start)
        if end == -1:
            break
        body = text[body_start:end]
        line = text[:start].count('\n') + 1
        results.append({'file': path.replace('\\', '/'), 'line': line, 'symbol': body})
        cursor = end + len(RAW_END)
    return results


def main(argv):
    entries = []
    for pattern in SOURCE_GLOBS:
        for path in sorted(glob.glob(os.path.join(REPO_ROOT, pattern))):
            entries.extend(extract(os.path.relpath(path, REPO_ROOT)))

    seen = set()
    unique = []
    for entry in entries:
        key = (entry['file'], entry['line'], entry['symbol'])
        if key in seen:
            continue
        seen.add(key)
        unique.append(entry)

    print(f'{len(unique)} symbol signatures in {len({e["file"] for e in unique})} files')
    for entry in unique[:10]:
        print(f'  {entry["file"]}:{entry["line"]}: {entry["symbol"][:100]}')
    if len(unique) > 10:
        print(f'  ... {len(unique) - 10} more')

    for index, arg in enumerate(argv):
        if arg == '--json':
            out_path = argv[index + 1] if index + 1 < len(argv) else os.path.join('tmp', 'expected-symbols.json')
            os.makedirs(os.path.dirname(out_path) or '.', exist_ok=True)
            with open(out_path, 'w', encoding='utf-8', newline='\n') as handle:
                json.dump(unique, handle, ensure_ascii=False, indent=1)
            print(f'wrote {out_path}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
