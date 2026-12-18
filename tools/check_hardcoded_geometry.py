"""Fail when a width or a height is written as a literal instead of being measured.

The dock's three sections are laid out from what the shell actually reports, not
from numbers copied off a screenshot: the widget's panel width comes from
ActualWidth, the cluster width is the sum of the repeater's children, the tray
content width is the sum of the tray grid's children. A literal like

    double widgetWidth = 152;

is a bug even when 152 happens to be right on the current machine - it is wrong on
the next DPI, theme or Windows build, and it hides the fact that nobody measured
anything.

Usage:
    python tools/check_hardcoded_geometry.py [files...]

Exit codes: 0 clean, 1 literal geometry found, 2 usage problem.

Allowed on purpose:

* thresholds that are not geometry (``<= 0``, ``<= 10`` readiness guards);
* the named layout constants in ``mod-parts/win-dock-mod.cpp``
  (``kWidgetOverlapCorrection``, ``kWidgetPanelNudge``): those are shell overlap
  corrections, not widths or heights, and they are named for that reason.
"""

import os
import re
import sys

DEFAULT_FILES = ['mod-parts/win-dock-mod.cpp']

# `nameWidth = 216` / `x.height = 74` / `fooWidth = 152.0f`
ASSIGNMENT = re.compile(
    r'^\s*(?:[\w:.<>]+\s+)*[\w:.]*(?:width|height|extent)\w*\s*=\s*'
    r'(-?\d+(?:\.\d+)?f?)\s*;',
    re.IGNORECASE)

# `= kSomething` and anything that calls something are fine; a bare number is not.
CALL_OR_NAME = re.compile(r'^\s*(?:[A-Za-z_]\w*)?\s*[(.]')

ALLOWED_SUFFIX = ('kWidgetOverlapCorrection', 'kWidgetPanelNudge')


def scan(path):
    problems = []
    with open(path, encoding='utf-8') as handle:
        for number, line in enumerate(handle, 1):
            stripped = line.strip()
            if not stripped or stripped.startswith('//'):
                continue
            match = ASSIGNMENT.match(line)
            if not match:
                continue
            literal = match.group(1)
            value = float(literal.rstrip('f'))
            # `= 0` is an initialiser, not a measurement.
            if value == 0.0:
                continue
            # `state.lastFooWidth = 1` invalidates a cache; it is a sentinel, not a
            # width. Same for the other `last*` bookkeeping fields.
            if value == 1.0 and re.search(r'\blast[A-Z]\w*\s*=', line):
                continue
            if any(name in line for name in ALLOWED_SUFFIX):
                continue
            problems.append((number, literal, stripped))
    return problems


def main(argv):
    files = argv[1:] or DEFAULT_FILES
    missing = [path for path in files if not os.path.exists(path)]
    if missing:
        print(f'error: missing file: {", ".join(missing)}', file=sys.stderr)
        return 2

    total = 0
    for path in files:
        problems = scan(path)
        for number, literal, text in problems:
            print(f'{path}:{number}: literal geometry {literal}: {text[:120]}')
        total += len(problems)

    if total:
        print(f'\nHARDCODED GEOMETRY: {total} site(s). Measure the element instead '
              f'(ActualWidth / ActualHeight / ActualOffset).')
        return 1

    print(f'NO HARDCODED GEOMETRY ({len(files)} file(s) checked)')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
