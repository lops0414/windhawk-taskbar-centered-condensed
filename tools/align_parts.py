"""Rebuild the concatenated mod-parts from the reference target.

Six of the assembled sections are a plain concatenation of ``mod-parts/*.cpp``:
the assembler only strips each file, joins them with a single newline and applies
two whole-file substitutions.  Their source files had drifted away from the
reference (extra blank lines, re-indented blocks, missing declarations), and
hand-fixing hundreds of blank-line diffs is not reviewable.  So this tool slices
each section back out of the reference target and writes it to the part file.

Only the six concatenated parts are ever written; the dependency regions and the
header are produced by other steps and are left alone.

Safety:
  * the target is the *cleaned* reference, never the raw one;
  * each part is located by its first meaningful line and the following lines
    must match in order, otherwise the run aborts without writing anything;
  * dry run by default - pass ``--write`` to actually rewrite the part files.

Usage:
    python tools/align_parts.py [--write] <clean-reference.cpp>
"""

import os
import sys


# (part path, needs SetFunctionHook -> Wh_SetFunctionHookT reverse mapping)
MISSING_REFERENCE_HINT = (
    'reference file is not given, and this repository no longer keeps it in the '
    'working tree; materialise it first, e.g.\n'
    '       python tools/restore_reference.py 9589213 assembled-mod-used-clean.cpp '
    '--out tmp/reference.cpp')

PARTS = [
    ('mod-parts/ascii-art-and-imports.cpp', False),
    ('mod-parts/utils-style-xml.cpp', False),
    ('mod-parts/utils-string.cpp', False),
    ('mod-parts/utils-debouncer.cpp', False),
    ('mod-parts/utils-apply-style-helpers.cpp', False),
    ('mod-parts/win-dock-mod.cpp', True),
]

VERIFY_LOOKAHEAD = 40
VERIFY_PROBES = 3


def read_text(path):
    with open(path, 'rb') as handle:
        data = handle.read()
    return data.decode('utf-8-sig').replace('\r\n', '\n').replace('\r', '\n')


def meaningful_lines(text):
    return [line.strip() for line in text.split('\n') if line.strip()]


def locate(target_lines, probes, cursor):
    first = probes[0]
    for index in range(cursor, len(target_lines)):
        if target_lines[index].strip() != first:
            continue
        found = []
        scan = index
        while scan < min(len(target_lines), index + VERIFY_LOOKAHEAD):
            if target_lines[scan].strip():
                found.append(target_lines[scan].strip())
                if len(found) == len(probes):
                    break
            scan += 1
        if found == probes:
            return index
    return None


def reverse_map(slice_text, enabled):
    if not enabled:
        return slice_text
    # The assembler rewrites Wh_SetFunctionHookT; keep the part's own spelling so
    # the substitution stays meaningful in the source file.
    return slice_text.replace('WindhawkUtils::SetFunctionHook',
                              'WindhawkUtils::Wh_SetFunctionHookT')


def main(argv):
    write = '--write' in argv
    positional = [arg for arg in argv[1:] if not arg.startswith('-')]
    if not positional:
        print('error: ' + MISSING_REFERENCE_HINT,
              file=sys.stderr)
        return 2
    target_path = positional[0]
    if not os.path.exists(target_path):
        print(f'error: missing target: {target_path}', file=sys.stderr)
        return 2

    target = read_text(target_path).split('\n')

    starts = []
    cursor = 0
    for part_path, _reverse in PARTS:
        if not os.path.exists(part_path):
            print(f'error: missing part: {part_path}', file=sys.stderr)
            return 2
        probes = meaningful_lines(read_text(part_path))[:VERIFY_PROBES]
        if not probes:
            print(f'error: empty part: {part_path}', file=sys.stderr)
            return 2
        index = locate(target, probes, cursor)
        if index is None:
            print(f'error: could not locate {part_path} in {target_path} '
                  f'(probe {probes!r})', file=sys.stderr)
            return 1
        starts.append(index)
        cursor = index + 1

    plan = []
    for position, (part_path, reverse) in enumerate(PARTS):
        start = starts[position]
        end = starts[position + 1] if position + 1 < len(starts) else len(target)
        while end > start and target[end - 1].strip() == '':
            end -= 1
        slice_text = '\n'.join(target[start:end])
        slice_text = reverse_map(slice_text, reverse)
        current = read_text(part_path).strip('\n')
        plan.append((part_path, start + 1, end, current, slice_text))

    for part_path, start, end, current, slice_text in plan:
        old_lines = current.split('\n') if current else []
        new_lines = slice_text.split('\n')
        print(f'{part_path}')
        print(f'  target lines {start}..{end}  ({end - start + 1} lines)')
        print(f'  current {len(old_lines)} lines -> new {len(new_lines)} lines '
              f'({len(new_lines) - len(old_lines):+d})')
        removed = [line for line in old_lines if line.strip() and line not in new_lines]
        added = [line for line in new_lines if line.strip() and line not in old_lines]
        print(f'  lines only in current: {len(removed)}, only in target: {len(added)}')
        for line in removed[:6]:
            print(f'    - {line.strip()[:120]}')
        for line in added[:6]:
            print(f'    + {line.strip()[:120]}')

    if not write:
        print('\ndry run: pass --write to rewrite the part files')
        return 0

    for part_path, _start, _end, _current, slice_text in plan:
        with open(part_path, 'w', encoding='utf-8', newline='') as handle:
            handle.write(slice_text + '\n')
        print(f'wrote {part_path}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
