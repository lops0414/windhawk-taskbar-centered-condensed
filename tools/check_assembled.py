"""Report the textual difference between the assembled mod and its reference.

Text equality is *not* the acceptance criterion any more: the generated mod is
allowed to keep the upstream formatting in regions it does not change, as long
as it compiles to equivalent code.  ``tools/check_ast.py`` decides whether the
output is acceptable; this tool only shows where the text differs, grouped per
section, which is handy when a real change is suspected.

Usage:
    python tools/check_assembled.py [generated.cpp] [target.cpp]
Exit code 0 means the report ran, 2 means a usage/IO problem.
"""

import difflib
import hashlib
import os
import sys

MISSING_REFERENCE_HINT = (
    'reference file is not given, and this repository no longer keeps it in the '
    'working tree; materialise it first, e.g.\n'
    '       python tools/restore_reference.py 9589213 assembled-mod-used-clean.cpp '
    '--out tmp/reference.cpp')

DEFAULT_GENERATED = os.path.join('assembled-mod.cpp')

# Order in which assemble-mod.py concatenates its sections.  Used only to label
# diff hunks with the source file that owns them.
PART_ORDER = [
    ('header', None),
    ('a_taskbar-icon-size', None),
    ('b_taskbar-start-button-position', None),
    ('ascii-art-and-imports', 'mod-parts/ascii-art-and-imports.cpp'),
    ('utils-style-xml', 'mod-parts/utils-style-xml.cpp'),
    ('utils-string', 'mod-parts/utils-string.cpp'),
    ('utils-debouncer', 'mod-parts/utils-debouncer.cpp'),
    ('utils-apply-style-helpers', 'mod-parts/utils-apply-style-helpers.cpp'),
    ('win-dock-mod', 'mod-parts/win-dock-mod.cpp'),
]

MAX_DIFF_LINES = 200


def read_lines(path):
    with open(path, 'rb') as handle:
        data = handle.read()
    text = data.decode('utf-8-sig').replace('\r\n', '\n').replace('\r', '\n')
    return text.split('\n')


def sha256_of_lines(lines):
    return hashlib.sha256('\n'.join(lines).encode('utf-8')).hexdigest()


def part_anchor_lines():
    """First meaningful line of each generated mod-part, for region labelling."""
    anchors = []
    for name, path in PART_ORDER:
        if path is None:
            anchors.append((name, None))
            continue
        if not os.path.exists(path):
            anchors.append((name, None))
            continue
        with open(path, 'r', encoding='utf-8') as handle:
            for line in handle.read().splitlines():
                if line.strip():
                    anchors.append((name, line.strip()))
                    break
            else:
                anchors.append((name, None))
    return anchors


def region_of(index, bounds):
    label = bounds[0][0] if bounds else 'unknown'
    for start, name in bounds:
        if start <= index:
            label = name
        else:
            break
    return label


def locate_regions(generated, anchors):
    bounds = []
    cursor = 0
    for name, anchor in anchors:
        if anchor is None:
            bounds.append((cursor, name))
            continue
        for index in range(cursor, len(generated)):
            if generated[index].strip() == anchor:
                bounds.append((index, name))
                cursor = index
                break
        else:
            bounds.append((cursor, name))
    bounds.sort()
    return bounds


def classify(hunks, target, generated, bounds):
    whitespace = 0
    real = []
    per_region = {}
    for tag, i1, i2, j1, j2 in hunks:
        old = [line.strip() for line in target[i1:i2] if line.strip()]
        new = [line.strip() for line in generated[j1:j2] if line.strip()]
        region = region_of(j1, bounds)
        per_region[region] = per_region.get(region, 0) + 1
        if old == new:
            whitespace += 1
        else:
            real.append((region, tag, j1 + 1, old[:3], new[:3]))
    return whitespace, real, per_region


def main(argv):
    args = [arg for arg in argv[1:] if not arg.startswith('-')]
    generated_path = args[0] if args else DEFAULT_GENERATED
    target_path = args[1] if len(args) > 1 else None
    if target_path is None:
        print('error: ' + MISSING_REFERENCE_HINT,
              file=sys.stderr)
        return 2
    for path in (generated_path, target_path):
        if not os.path.exists(path):
            print(f'error: missing file: {path}', file=sys.stderr)
            return 2

    generated = read_lines(generated_path)
    target = read_lines(target_path)
    generated_hash = sha256_of_lines(generated)
    target_hash = sha256_of_lines(target)

    print(f'generated : {generated_path}  lines={len(generated)}  sha256={generated_hash}')
    print(f'target    : {target_path}  lines={len(target)}  sha256={target_hash}')

    marker = 'Wh_Log(L".");'
    leftovers = sum(1 for line in generated if marker in line)
    if leftovers:
        print(f'warning   : {leftovers} placeholder log line(s) still in {generated_path}')

    if generated == target:
        print('MATCH')
        return 0

    print('TEXT-DIFFERS')
    print('  note: this is expected once the patch stops carrying formatting; '
          'run tools/check_ast.py for the authoritative check')
    matcher = difflib.SequenceMatcher(None, target, generated, autojunk=False)
    hunks = [op for op in matcher.get_opcodes() if op[0] != 'equal']
    equal_lines = sum(i2 - i1 for tag, i1, i2, _j1, _j2 in matcher.get_opcodes()
                      if tag == 'equal')
    bounds = locate_regions(generated, part_anchor_lines())
    whitespace, real, per_region = classify(hunks, target, generated, bounds)

    print(f'  equal lines: {equal_lines}')
    print(f'  hunks      : {len(hunks)} (indent-only {whitespace}, '
          f'content {len(real)} - comments count as content here)')
    for name in [entry[0] for entry in bounds]:
        if name in per_region:
            print(f'    {name:32} {per_region[name]}')

    if real:
        print('  real hunks:')
        for region, tag, line, old, new in real[:40]:
            print(f'    [{region}] {tag} at generated line {line}')
            for text in old:
                print(f'       - {text[:140]}')
            for text in new:
                print(f'       + {text[:140]}')

    print(f'--- unified diff (first {MAX_DIFF_LINES} lines) ---')
    diff = list(difflib.unified_diff(target, generated, fromfile=target_path,
                                     tofile=generated_path, lineterm='', n=1))
    for line in diff[:MAX_DIFF_LINES]:
        print(line)
    if len(diff) > MAX_DIFF_LINES:
        print(f'... {len(diff) - MAX_DIFF_LINES} more diff lines ...')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
