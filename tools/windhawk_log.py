"""Read the live Windhawk log without the GUI.

Windhawk's "Windhawk Log" output channel is a file under
``%ProgramData%\\Windhawk\\UIData\\user-data\\logs\\<session>\\window1\\exthost\\
output_logging_*\\N-Windhawk Log.log``. It is readable without elevation, so the
layout diagnostics can be inspected headlessly.

Usage:
    python tools/windhawk_log.py                     # last 40 interesting lines
    python tools/windhawk_log.py --tail 200          # more context
    python tools/windhawk_log.py --layout            # only `layout:` / `section` lines
    python tools/windhawk_log.py --dump              # write the last xaml-dump block
                                                     # to tmp/xaml-dump.log
    python tools/windhawk_log.py --file <log>

Exit codes: 0 ok, 1 nothing matched, 2 usage/log not found.
"""

import glob
import os
import re
import sys

LOG_GLOB = os.path.join(
    os.environ.get('ProgramData', r'C:\ProgramData'),
    'Windhawk', 'UIData', 'user-data', 'logs',
    '**', '*Windhawk Log*.log')

INTERESTING = ('layout: root=', 'section widget:', 'section taskbar:',
               'section tray:', 'xaml-dump:', 'xaml: ', 'applied: ')

DUMP_BEGIN = 'xaml-dump: begin'
DUMP_END = 'xaml-dump: end'


def newest_log():
    files = glob.glob(LOG_GLOB, recursive=True)
    if not files:
        return None
    return max(files, key=os.path.getmtime)


def parse_args(argv):
    options = {'tail': 40, 'layout_only': False, 'dump': False, 'file': None}
    index = 1
    while index < len(argv):
        arg = argv[index]
        if arg == '--tail' and index + 1 < len(argv):
            options['tail'] = int(argv[index + 1])
            index += 2
            continue
        if arg == '--layout':
            options['layout_only'] = True
            index += 1
            continue
        if arg == '--dump':
            options['dump'] = True
            index += 1
            continue
        if arg == '--file' and index + 1 < len(argv):
            options['file'] = argv[index + 1]
            index += 2
            continue
        index += 1
    return options


def read_lines(path):
    with open(path, encoding='utf-8', errors='replace') as handle:
        return handle.read().splitlines()


def extract_dump(lines):
    """Return the last complete xaml-dump block, or an empty list."""
    begin = None
    for index, line in enumerate(lines):
        if DUMP_BEGIN in line:
            begin = index
    if begin is None:
        return []
    block = []
    for line in lines[begin:]:
        block.append(line)
        if DUMP_END in line:
            return block
    return []


def main(argv):
    options = parse_args(argv)
    path = options['file'] or newest_log()
    if not path or not os.path.exists(path):
        print('error: no Windhawk log found', file=sys.stderr)
        return 2

    lines = read_lines(path)
    print(f'log: {path}')
    print(f'lines: {len(lines)}')

    if options['dump']:
        block = extract_dump(lines)
        if not block:
            print('no xaml-dump block; arm %TEMP%\\windock-dump-tree and re-apply')
            return 1
        out = os.path.join('tmp', 'xaml-dump.log')
        os.makedirs('tmp', exist_ok=True)
        with open(out, 'w', encoding='utf-8', newline='\n') as handle:
            handle.write('\n'.join(block) + '\n')
        print(f'wrote {out} ({len(block)} lines)')
        print('next: python tools/xaml_tree.py tmp/xaml-dump.log')
        return 0

    if options['layout_only']:
        wanted = ('layout: root=', 'section widget:', 'section taskbar:',
                  'section tray:')
    else:
        wanted = INTERESTING

    matches = [line for line in lines if any(token in line for token in wanted)]
    if not matches:
        print('no matching lines')
        return 1
    for line in matches[-options['tail']:]:
        print(line.rstrip())

    layout = [line for line in matches if 'layout: root=' in line]
    if layout:
        print(f'\nlast layout ({len(layout)} total):')
        print('  ' + layout[-1].split('ApplyStyle]: ')[-1])
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
