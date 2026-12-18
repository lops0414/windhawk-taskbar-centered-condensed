"""Measure the dock pill's horizontal extent in a screenshot.

The mod's model says where the dock background should be (`applied: dock=... dockLeft=...`, logical
pixels); this reads the same numbers off the rendered screen (physical pixels) so the two can be
compared instead of eyeballed.

    python tools/measure_pill.py tmp/pill-now.png --scale 2 --dock 893 --left 321.5

The pill is a translucent light bar over a photo wallpaper, so the detector looks for the widest run
of pixels on the taskbar rows that are clearly brighter than that row's dark-side median. It reports
the run it found and the model's expected span, and exits 1 when they disagree by more than 8 px.
"""

import argparse
import sys

from PIL import Image


def measure(path, scale, row_band):
    image = Image.open(path).convert('RGB')
    width, height = image.size
    best = None
    step = 4
    for y in range(height - row_band, height - 6, 6):
        pixels = [image.getpixel((x, y)) for x in range(0, width, step)]
        brightness = [sum(p) / 3.0 for p in pixels]
        dark = sorted(brightness[: max(1, len(brightness) // 6)])
        threshold = dark[len(dark) // 2] + 25
        xs = [i * step for i, value in enumerate(brightness) if value > threshold]
        if len(xs) < 40:
            continue
        span = (xs[0], xs[-1])
        if best is None or (span[1] - span[0]) > (best[1][1] - best[1][0]):
            best = (y, span)
    return best


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('screenshot')
    parser.add_argument('--scale', type=float, default=2.0, help='DPI scale (physical = logical * scale)')
    parser.add_argument('--dock', type=float, default=None, help='model dock width, logical')
    parser.add_argument('--left', type=float, default=None, help='model dockLeft, logical')
    parser.add_argument('--band', type=int, default=140, help='how many rows above the bottom to scan')
    args = parser.parse_args(argv[1:])

    best = measure(args.screenshot, args.scale, args.band)
    if not best:
        print('could not detect the pill')
        return 1
    y, (x0, x1) = best
    print(f'pill: row y={y} x={x0}..{x1} width={x1 - x0} physical')

    if args.dock is None or args.left is None:
        return 0

    expected_x0 = int(round(args.left * args.scale))
    expected_x1 = int(round((args.left + args.dock) * args.scale))
    print(f'model: x={expected_x0}..{expected_x1} width={expected_x1 - expected_x0} physical')
    dx0 = x0 - expected_x0
    dx1 = x1 - expected_x1
    print(f'delta: left {dx0:+d}  right {dx1:+d}')
    return 0 if abs(dx0) <= 8 and abs(dx1) <= 8 else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv))
