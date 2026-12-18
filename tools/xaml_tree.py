"""Turn a headless XAML tree dump into the geometry facts the layout model needs.

The mod writes the dump when `%TEMP%\\windock-dump-tree` exists (see
`DumpXamlTreeIfRequested`), so exploring the taskbar tree needs no UWP Spy and no
window:

    python -c "open(r'%TEMP%\\windock-dump-tree','w').close()"   # arm the dump
    # ... the next ApplyStyle writes `xaml:` lines to the Windhawk log ...
    python tools/xaml_tree.py <log-file>

Every line looks like

    xaml: 3|Taskbar.AugmentedEntryPointButton|AugmentedEntryPointButton|x=0.0|...
          |w=216.0|h=50.0|setw=-1.0|seth=-1.0|margin=44.0,0.0,0.0,0.0|...

`setw`/`seth` are the XAML `Width`/`Height` properties, -1 when unset, which is
what UWP Spy shows as the element's Width/Height.

Usage:
    python tools/xaml_tree.py <log> [--json] [--max-depth N] [--grep <text>]

Exit codes: 0 dump found, 1 no dump in the log, 2 usage problem.
"""

import json
import re
import sys

LINE = re.compile(r'xaml: (\d+)\|([^|]*)\|([^|]*)\|(.*)$')
FIELD = re.compile(r'(\w+)=([^|]+)')

INTERESTING = (
    'TaskbarFrameRepeater',
    'AugmentedEntryPointButton',
    'ExperienceToggleButtonRootPanel',
    'TaskListButtonPanel',
    'TaskbarFrame',
)


class Node:
    def __init__(self, depth, klass, name, fields):
        self.depth = depth
        self.klass = klass
        self.name = name
        self.fields = fields
        self.children = []

    def get(self, key, default=0.0):
        value = self.fields.get(key)
        if value is None:
            return default
        try:
            return float(value)
        except ValueError:
            return default

    def box(self, key):
        raw = self.fields.get(key)
        if not raw:
            return None
        parts = [float(part) for part in raw.split(',')]
        return parts if len(parts) == 4 else None


def parse(text):
    roots = []
    stack = []
    started = False
    for line in text.splitlines():
        if 'xaml-dump: begin' in line:
            started = True
            continue
        if 'xaml-dump: end' in line:
            started = False
            continue
        if not started:
            continue
        match = LINE.search(line)
        if not match:
            continue
        depth = int(match.group(1))
        node = Node(depth, match.group(2), match.group(3),
                    dict(FIELD.findall(match.group(4))))
        while stack and stack[-1].depth >= depth:
            stack.pop()
        if stack:
            stack[-1].children.append(node)
        else:
            roots.append(node)
        stack.append(node)
    return roots


def walk(node, depth=0, limit=40):
    yield node
    if depth >= limit:
        return
    for child in node.children:
        yield from walk(child, depth + 1, limit)


def find(nodes, predicate):
    for node in nodes:
        if predicate(node):
            return node
        found = find(node.children, predicate)
        if found:
            return found
    return None


def report(roots, max_depth):
    print('== tree ==')
    for root in roots:
        for node in walk(root, 0, max_depth):
            indent = '  ' * node.depth
            margin = node.box('margin')
            print(f'{indent}{node.klass}'
                  f'{(" - " + node.name) if node.name else ""} '
                  f'x={node.get("x"):.1f} y={node.get("y"):.1f} '
                  f'w={node.get("w"):.1f} h={node.get("h"):.1f}'
                  f' setw={node.get("setw", -1):.1f} seth={node.get("seth", -1):.1f}'
                  f' margin={margin}')

    print('\n== geometry ==')
    repeater = find(roots, lambda n: 'TaskbarFrameRepeater' in n.klass)
    button = find(roots, lambda n: 'AugmentedEntryPointButton' in n.klass)
    panel = find(roots, lambda n: n.name == 'ExperienceToggleButtonRootPanel')
    frame = find(roots, lambda n: n.klass.endswith('TaskbarFrame'))

    if repeater:
        print(f'repeater            x={repeater.get("x"):.1f} '
              f'w={repeater.get("w"):.1f}')
        first = next((c for c in repeater.children if 'Augmented' not in c.klass),
                     None)
        if first:
            print(f'first cluster child {first.klass} x={first.get("x"):.1f}')
    if button:
        margin = button.box('margin') or [0, 0, 0, 0]
        print(f'widget button       x={button.get("x"):.1f} '
              f'w={button.get("w"):.1f} margin={margin}')
        if panel:
            print(f'widget panel        x={panel.get("x"):.1f} '
                  f'w={panel.get("w"):.1f} setw={panel.get("setw", -1):.1f}')
            panel_margin = panel.box('margin') or [0, 0, 0, 0]
            # ActualOffset may or may not include the element's own Margin, and the
            # host button's offset is animated, so print every candidate instead of
            # picking one: a single dump then settles which combination the shell
            # actually uses.
            candidates = {
                'panel.x': panel.get('x'),
                'button.x + panel.x': button.get('x') + panel.get('x'),
                'button.x + button.margin.Left + panel.x':
                    button.get('x') + margin[0] + panel.get('x'),
                'button.x + button.margin.Left + panel.x + panel.margin.Left':
                    button.get('x') + margin[0] + panel.get('x') + panel_margin[0],
                'button.margin.Left + panel.margin.Left':
                    margin[0] + panel_margin[0],
            }
            print('  -> widgetDefaultStart candidates:')
            for label, value in candidates.items():
                print(f'       {value:8.1f}  {label}')
            print(f'  -> widgetWidth (panel.w) = {panel.get("w"):.1f}, '
                  f'button.w = {button.get("w"):.1f}, '
                  f'panel right margin = {panel_margin[2]:.1f}')
    if frame:
        print(f'taskbar frame       x={frame.get("x"):.1f} '
              f'w={frame.get("w"):.1f}')


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    path = argv[1]
    as_json = '--json' in argv
    max_depth = 12
    for index, arg in enumerate(argv):
        if arg == '--max-depth' and index + 1 < len(argv):
            max_depth = int(argv[index + 1])
    try:
        with open(path, encoding='utf-8', errors='replace') as handle:
            text = handle.read()
    except OSError as error:
        print(f'error: {error}', file=sys.stderr)
        return 2

    roots = parse(text)
    if not roots:
        print('error: no xaml-dump in this log; arm the marker and re-apply',
              file=sys.stderr)
        return 1

    if as_json:
        def dump(node):
            return {
                'class': node.klass,
                'name': node.name,
                'depth': node.depth,
                'fields': node.fields,
                'children': [dump(child) for child in node.children],
            }
        print(json.dumps([dump(root) for root in roots], indent=2))
        return 0

    report(roots, max_depth)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
