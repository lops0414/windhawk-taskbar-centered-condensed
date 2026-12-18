"""R28 gate: the assembled product must carry paired provenance markers around every segment.

Counts must match, every `source` must be closed by the matching `end` before the next `source`,
and the marker lines must be pure ASCII (English comments only).

Usage: python tools/check_segments.py assembled-mod.cpp [expected_segments]
Exit 0 = pass, 1 = fail.
"""
import re
import sys

EXPECTED = 11
SOURCE = re.compile(r'^//------- source: (.+?) \| upstream: (.+?) -------$')
END = re.compile(r'^//------- end: (.+?) -------$')


def main(argv):
    path = argv[1] if len(argv) > 1 else 'assembled-mod.cpp'
    expected = int(argv[2]) if len(argv) > 2 else EXPECTED
    lines = open(path, encoding='utf-8').read().splitlines()
    sources, ends = [], []
    open_path = None
    errors = []
    for number, line in enumerate(lines, 1):
        match = SOURCE.match(line)
        if match:
            if open_path is not None:
                errors.append(f'line {number}: source opened while {open_path} still open')
            sources.append(match.group(1))
            open_path = match.group(1)
            continue
        match = END.match(line)
        if match:
            ends.append(match.group(1))
            if open_path is None:
                errors.append(f'line {number}: end without source: {match.group(1)}')
            elif match.group(1) != open_path:
                errors.append(f'line {number}: end {match.group(1)} does not match {open_path}')
            open_path = None
    if open_path is not None:
        errors.append(f'segment {open_path} is never closed')
    if len(sources) != len(ends):
        errors.append(f'{len(sources)} source markers vs {len(ends)} end markers')
    if len(sources) != expected:
        errors.append(f'{len(sources)} segments, expected {expected}')
    for number, line in enumerate(lines, 1):
        if line.startswith('//------- source:') or line.startswith('//------- end:'):
            if any(ord(ch) > 127 for ch in line):
                errors.append(f'line {number}: non-ASCII character in a marker')
    if errors:
        for error in errors:
            print('FAIL:', error)
        return 1
    print(f'SEGMENTS OK ({len(sources)} segments, all paired)')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
