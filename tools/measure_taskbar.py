"""Measure where the dock's pieces actually are, from a DPI-aware screenshot.

The layout dump only proves what the model computed; the composition offsets the mod
applies are not part of the layout tree, so the only honest check of "did it land
where we asked" is the pixels. This tool finds the start button (the Windows logo is
the only strongly blue element in the cluster), the widget's light panel and the dock
background, and reports their positions in logical pixels so they can be compared with
the model's numbers directly.

Usage:
    python tools/measure_taskbar.py tmp/taskbar.png [--scale 2]

The screenshot must come from tools/screenshot.ps1 (or an equivalent DPI-aware
capture): the reported positions are divided by --scale to get logical pixels.

Exit codes: 0 measured, 1 nothing found, 2 usage problem.
"""

import sys

try:
    from PIL import Image
except ImportError:  # pragma: no cover - Pillow is part of the workspace payload
    print('error: Pillow is required (load_workspace_dependencies provides it)',
          file=sys.stderr)
    raise SystemExit(2)


def blue_columns(image, scale):
    """Columns containing the Windows logo blue, as one contiguous run."""
    width, height = image.size
    pixels = image.load()
    hits = []
    # The logo sits in the vertical middle of the button, so only scan that band.
    top = int(height * 0.25)
    bottom = int(height * 0.75)
    for x in range(width):
        count = 0
        for y in range(top, bottom):
            red, green, blue = pixels[x, y][:3]
            if blue > 150 and red < 110 and green > 80 and green < 190:
                count += 1
        if count >= 3:
            hits.append(x)
    if not hits:
        return None
    # The first contiguous run is the start button: the widget has no blue.
    start = hits[0]
    end = start
    for x in hits[1:]:
        if x - end <= 3:
            end = x
        else:
            break
    return start / scale, end / scale


def light_columns(image, scale, limit):
    """Columns of the widget's light panel, searching only the left part."""
    pixels = image.load()
    height = image.size[1]
    top = int(height * 0.2)
    bottom = int(height * 0.8)
    hits = []
    for x in range(min(limit, image.size[0])):
        count = 0
        for y in range(top, bottom):
            red, green, blue = pixels[x, y][:3]
            if red > 150 and green > 150 and blue > 150:
                count += 1
        if count >= (bottom - top) // 3:
            hits.append(x)
    if not hits:
        return None
    return hits[0] / scale, hits[-1] / scale


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    path = argv[1]
    scale = 2.0
    for index, arg in enumerate(argv):
        if arg == '--scale' and index + 1 < len(argv):
            scale = float(argv[index + 1])

    image = Image.open(path).convert('RGB')
    print(f'image: {path} ({image.size[0]}x{image.size[1]}, scale {scale})')

    start = blue_columns(image, scale)
    if start:
        print(f'start button: x={start[0]:.1f}..{start[1]:.1f} '
              f'(width {start[1] - start[0]:.1f}) logical')
    else:
        print('start button: not found (is the cluster visible?)')

    widget = light_columns(image, scale, int((start[0] * scale) if start else 1200))
    if widget:
        print(f'widget panel: x={widget[0]:.1f}..{widget[1]:.1f} '
              f'(width {widget[1] - widget[0]:.1f}) logical')
    else:
        print('widget panel: not found')

    if start and widget:
        gap = start[0] - widget[1]
        print(f'gap widget->start: {gap:.1f} logical')
    return 0 if start or widget else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv))
