"""Cloud anchor with a connected-component mask (card 24 rev26).

The weather glyph is a bright, near-white blue on the card; the pill and the card are dimmer. The
mask is (b > 230) & (g > 200) & (r > 175) & (b - r > 40), labelled into components, and the largest
component of 300..800 px in the window's left part is the cloud. Writes an overlay so the mask can be
eyeballed before any number is trusted.

Usage:
  python tools/cloud_anchor.py <frames-dir|mp4> [--overlay tmp/mask-overlay-1.png] [--frame 200]
  python tools/cloud_anchor.py --single <frame.png> --overlay <out.png>
"""
import argparse
import glob
import os
import sys

import numpy as np
from PIL import Image

MIN_AREA, MAX_AREA = 300, 800
WINDOW_DX = 260
ROW_LO, ROW_HI = 0.35, 0.75


def pill_edges(img):
    gray = img.mean(axis=2)
    frac = (gray > 110).mean(axis=1)
    r = len(frac) - 2
    while r > 0 and frac[r] < 0.30:
        r -= 1
    if r <= 0:
        return None
    bottom = r
    while r > 0 and frac[r - 1] > 0.30 and bottom - (r - 1) < 160:
        r -= 1
    top = r
    mid = (top + bottom) // 2
    band = img[top:bottom + 1]
    bright = band.sum(axis=2) > 420
    # A column belongs to the pill only if it is bright through (almost) the whole band; a single
    # row is not enough - the wallpaper has bright patches that the row test latched onto and that
    # moved the reported left edge by 23 px on individual frames.
    cover = bright.mean(axis=0)
    pill_cols = np.nonzero(cover > 0.80)[0]
    if pill_cols.size < 200:
        return None
    pl = int(pill_cols[0])
    pr = int(pill_cols[-1])
    if pr - pl < 200:
        return None
    return pl, pr, top, bottom, mid


def cloud_mask(sub):
    r, g, b = sub[:, :, 0], sub[:, :, 1], sub[:, :, 2]
    return (b > 230) & (g > 200) & (r > 175) & ((b - r) > 40)


def label(mask):
    H, W = mask.shape
    seen = np.zeros_like(mask, dtype=bool)
    comps = []
    for y in range(H):
        for x in range(W):
            if not mask[y, x] or seen[y, x]:
                continue
            stack = [(y, x)]
            seen[y, x] = True
            pixels = []
            while stack:
                cy, cx = stack.pop()
                pixels.append((cy, cx))
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        ny, nx = cy + dy, cx + dx
                        if 0 <= ny < H and 0 <= nx < W and mask[ny, nx] and not seen[ny, nx]:
                            seen[ny, nx] = True
                            stack.append((ny, nx))
            comps.append(pixels)
    return comps


def blobs(img):
    """All qualifying cloud blobs in one frame, with the pill geometry they were found in."""
    got = pill_edges(img)
    if not got:
        return None
    pl, pr, top, bottom, mid = got
    h = bottom - top + 1
    y0 = top + int(round(h * 0.20))
    y1 = top + int(round(h * 0.85))
    x0, x1 = pl, min(pl + WINDOW_DX, img.shape[1])
    if x1 - x0 < 40 or y1 - y0 < 6:
        return None
    sub = img[y0:y1, x0:x1]
    mask = cloud_mask(sub)
    px_per_dip = h / 50.0
    scale = (px_per_dip / 2.0) ** 2
    lo, hi = MIN_AREA * scale, MAX_AREA * scale
    items = []
    for comp in label(mask):
        if not (lo <= len(comp) <= hi):
            continue
        xs = np.array([p[1] for p in comp], dtype=float) + x0
        ys = np.array([p[0] for p in comp], dtype=float) + y0
        rel = (xs.mean() - x0) / (x1 - x0)
        if rel < 0.10 or rel > 0.70:
            continue
        items.append({'cx': float(xs.mean()), 'area': len(comp), 'xs': xs, 'ys': ys})
    return {'pl': pl, 'pr': pr, 'top': top, 'bottom': bottom, 'h': h, 'items': items}


def analyse(img):
    got = blobs(img)
    if not got or not got['items']:
        return None
    best = max(got['items'], key=lambda m: m['area'])
    return {'cloud_cx': best['cx'], 'cloud_area': best['area'],
            'pill_left': got['pl'], 'pill_right': got['pr'], 'pill_h': got['h']}


def track(source):
    """Track the cloud blob across a recording (card 24 rev28).

    Blob detection is the same code as analyse() (blobs()); tracking only picks the blob nearest to
    the previous centroid and drops a frame when its area jumps.
    """
    if not os.path.isdir(source):
        sys.exit('tracking needs a frames directory')
    frames = sorted(glob.glob(os.path.join(source, 'frame_*.jpg')) +
                    glob.glob(os.path.join(source, 'frame_*.png')))
    prev = None
    used = []
    dropped = 0
    samples = []
    step = max(1, len(frames) // 3)
    # same warm-up drop as the gate: the widget has not been created for the first 1.5 s of a capture
    warmup = min(len(frames) - 1, int(round(30 * 1.5)))
    for index, path in enumerate(frames):
        if index < warmup:
            dropped += 1
            continue
        img = np.asarray(Image.open(path).convert('RGB')).astype(np.int16)
        got = blobs(img)
        if not got or not got['items']:
            dropped += 1
            continue
        if prev is None:
            best = max(got['items'], key=lambda m: m['area'])
        else:
            best = min(got['items'], key=lambda m: abs(m['cx'] - prev['cloud_cx']))
            if abs(best['area'] - prev['cloud_area']) / max(1.0, prev['cloud_area']) > 0.60:
                dropped += 1
                continue
        prev = {'cloud_cx': best['cx'], 'cloud_area': best['area'], 'pill_left': got['pl'],
                'pill_right': got['pr'], 'pill_h': got['h'], 'top': got['top'],
                'bottom': got['bottom']}
        used.append(prev)
        if len(used) % step == 0 and len(samples) < 3:
            samples.append((index, {**prev, 'xs': best['xs'], 'ys': best['ys']}))
    return {'frames': len(frames), 'used': used, 'dropped': dropped, 'samples': samples}



def trajectory_image(source, samples, out):
    """Three tracked frames, cropped to the pill band, with the tracked blob outlined and numbered."""
    paths = sorted(glob.glob(os.path.join(source, 'frame_*.jpg')) +
                   glob.glob(os.path.join(source, 'frame_*.png')))
    crops = []
    for order, (index, got) in enumerate(samples[:3], start=1):
        img = np.asarray(Image.open(paths[index]).convert('RGB')).astype(np.uint8).copy()
        xs = got.get('xs')
        ys = got.get('ys')
        if xs is not None:
            img[ys.astype(int), xs.astype(int)] = (255, 0, 0)
            cy = int(round(float(np.median(ys))))
            cx = int(round(float(np.median(xs))))
            img[max(0, cy - 2):cy + 3, max(0, cx - 2):cx + 3] = (0, 255, 0)
        # crop by the pill band, not by the blob's own rows: the band is what the frame shows
        top = max(0, int(got['top']) - 6)
        bottom = min(img.shape[0], int(got['bottom']) + 7)
        left = max(0, int(got['pill_left']) - 6)
        right = min(img.shape[1], int(got['pill_left']) + 300)
        crop = img[top:bottom, left:right].copy()
        # the number marks which sample this is, drawn as a filled square in the corner
        for dy in range(3):
            for dx in range(3):
                crop[2 + dy, 2 + dx] = (255 * (order == 1), 255 * (order == 2), 255 * (order == 3))
        crops.append(Image.fromarray(crop))
    if not crops:
        return None
    width = max(c.width for c in crops)
    total = sum(c.height for c in crops)
    canvas = Image.new('RGB', (width, total), (0, 0, 0))
    y = 0
    for c in crops:
        canvas.paste(c, (0, y))
        y += c.height
    canvas = canvas.resize((width * 3, total * 3), Image.NEAREST)
    canvas.save(out)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('source')
    ap.add_argument('--single', default=None)
    ap.add_argument('--overlay', default=None)
    ap.add_argument('--frame', type=int, default=200)
    ap.add_argument('--track', action='store_true')
    ap.add_argument('--trajectory', default=None)
    args = ap.parse_args()

    if args.track:
        got = track(args.source)
        used = got['used']
        frames = got['frames']
        dropped = got['dropped']
        rate = dropped / max(1, frames)
        print(f'frames={frames} used={len(used)} dropped={dropped} drop_rate={rate:.1%}')
        if used:
            rel = np.array([u['cloud_cx'] - u['pill_left'] for u in used]) * \
                (50.0 / float(np.median([u['pill_h'] for u in used])))
            print(f'rel_left: steady {np.median(rel):.2f} min {rel.min():.2f} '
                  f'max {rel.max():.2f} swing {rel.max() - rel.min():.2f} dip')
        if got['samples'] and args.trajectory:
            print(f'trajectory -> {trajectory_image(args.source, got["samples"], args.trajectory)}')
        return 0 if used and rate <= 0.10 else 2

    if args.single:
        path = args.single
    elif os.path.isdir(args.source):
        frames = sorted(glob.glob(os.path.join(args.source, 'frame_*.jpg')) +
                        glob.glob(os.path.join(args.source, 'frame_*.png')))
        if not frames:
            sys.exit('no frames')
        path = frames[min(args.frame, len(frames) - 1)]
    else:
        sys.exit('pass a frames directory or --single <frame>')

    img = np.asarray(Image.open(path).convert('RGB')).astype(np.int16)
    got = analyse(img)
    if not got:
        print(f'{path}: no cloud component found')
        return 2
    print(f'{path}: cloud_cx={got["cloud_cx"]:.1f} area={got["cloud_area"]} '
          f'pill_left={got["pill_left"]} pill_right={got["pill_right"]} pill_h={got["pill_h"]}')
    x0, x1, y0, y1 = got['window']
    cx, cy = got['cloud_px']
    out = np.asarray(Image.open(path).convert('RGB')).astype(np.uint8).copy()
    out[cy, cx] = (255, 0, 0)
    for px in cx[::3]:
        out[int(np.median(cy)), px] = (0, 255, 0)
    Image.fromarray(out).save(args.overlay or 'tmp/mask-overlay.png')
    print(f'overlay -> {args.overlay or "tmp/mask-overlay.png"} '
          f'(red = cloud pixels, green = their median row)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
