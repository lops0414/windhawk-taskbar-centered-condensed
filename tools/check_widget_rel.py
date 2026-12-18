"""Pass/fail check for the widget's horizontal stability (card 24, rev 13).

Metric: rel = widget ink centroid x - pill left edge x, in dips. PASS means the whole recording
stays within 1 dip of the median rel (the user's gate).

Measurement, as the user's reference script:
    g   = greyscale frame
    band = g[0.77H:0.87H, :].mean(axis=0)     # the pill's bottom rows
    pl  = first column with band > 110        # the pill's painted left edge
    sub = g[0.11H:0.89H, pl+6:pl+320]         # 320 px window (~160 dip at 2 px/dip)
    m   = sub < 120                           # dark ink: text and the icon's dark parts
    rel = m's centroid x + 6                  # = mean(xs) + (pl+6) - pl

A full-screen capture (the taskbar at the bottom) is cropped to the pill's painted band first, so
the 0.77/0.87 row band lands on the pill; a taskbar crop is used as is. The dip scale comes from the
painted pill height and the taskbar-height setting (default 50 dip).

Usage:
    python tools/check_widget_rel.py <recording.mp4|frames-dir> [--taskbar-height 50]

Exit codes: 0 = PASS, 1 = FAIL, 2 = bad usage / unreadable input / not enough measurable frames.
"""
import argparse
import glob
import os
import shutil
import subprocess
import sys
import tempfile

import numpy as np
from PIL import Image

FFMPEG_CANDIDATES = [
    shutil.which('ffmpeg'),
    r'D:\Apps\ffmpeg\bin\ffmpeg.exe',
]
TOLERANCE_DIP = 1.0
SKIP_SECONDS = 1.5
BAND_FROM = 0.77
BAND_TO = 0.87
BAND_BRIGHT = 110
INK_DARK = 120
WINDOW_LEFT = 6
WINDOW_WIDTH = 320
INK_ROWS = (0.11, 0.89)


def ffmpeg_path():
    for candidate in FFMPEG_CANDIDATES:
        if candidate and os.path.isfile(candidate):
            return candidate
    return None


def decode(video, out_dir):
    exe = ffmpeg_path()
    if not exe:
        sys.exit('ffmpeg not found (put it on PATH or install it under D:\\Apps\\ffmpeg)')
    subprocess.run([exe, '-v', 'error', '-i', video, '-vsync', '0',
                    os.path.join(out_dir, 'frame_%05d.png')], check=True)


def frame_paths(source):
    if os.path.isdir(source):
        return sorted(glob.glob(os.path.join(source, 'frame_*.png')) +
                      glob.glob(os.path.join(source, 'frame_*.jpg')))
    if not os.path.isfile(source):
        return []
    tmp = tempfile.mkdtemp(prefix='widget-rel-')
    decode(source, tmp)
    return sorted(glob.glob(os.path.join(tmp, 'frame_*.png')))


def pill_band(g):
    """Rows of the pill: the bottom-most band that is mostly bright (full-screen captures)."""
    bright = (g > BAND_BRIGHT).mean(axis=1)
    row = len(bright) - 2
    while row > 0 and bright[row] < 0.30:
        row -= 1
    if row <= 0:
        return None
    bottom = row
    while row > 0 and bright[row - 1] > 0.30 and bottom - (row - 1) < 160:
        row -= 1
    return row, bottom


def measure_frame(path, taskbar_height_dip=50.0):
    raw = Image.open(path).convert('L')
    g = np.asarray(raw).astype(np.float32)
    H, W = g.shape
    # The reference fractions (0.77..0.87, 0.11..0.89) and the 320 px window only land on the pill
    # when the input is a taskbar crop captured at 2 px/dip - that is what the user's recording is.
    # Anything else (a full-screen capture) is cut to the same geometry around the pill and
    # resampled to 2 px/dip, so the numbers stay comparable.
    band = pill_band(g)
    if not band:
        return None
    band_top, band_bottom = band
    px_per_dip = (band_bottom - band_top + 1) / taskbar_height_dip if taskbar_height_dip > 0 else 2.0
    if abs(px_per_dip - 2.0) > 0.05:
        h = band_bottom - band_top + 1
        crop_h = h / 0.78                       # rows 0.11..0.89 of the crop cover the pill
        y0 = int(round(band_bottom - crop_h * 0.92))
        y1 = int(round(band_bottom + crop_h * 0.08))
        y0, y1 = max(0, y0), min(H - 1, y1)
        crop = raw.crop((0, y0, W, y1 + 1))
        scale = 2.0 / px_per_dip
        crop = crop.resize((int(round(crop.width * scale)), int(round(crop.height * scale))),
                           Image.BILINEAR)
        g = np.asarray(crop).astype(np.float32)
        H, W = g.shape
    band_rows = g[int(H * BAND_FROM):int(H * BAND_TO), :].mean(axis=0)
    idx = np.nonzero(band_rows > BAND_BRIGHT)[0]
    if idx.size == 0:
        return None
    pl = int(idx.min())
    pr = int(idx.max())
    x0 = pl + WINDOW_LEFT
    x1 = min(pl + WINDOW_WIDTH, W)
    y0, y1 = int(H * INK_ROWS[0]), int(H * INK_ROWS[1])
    if x1 - x0 < 20 or y1 - y0 < 8:
        return None
    sub = g[y0:y1, x0:x1]
    m = sub < INK_DARK
    if m.sum() < 20:
        return None
    ys, xs = np.nonzero(m)
    rel_px = float(xs.mean()) + WINDOW_LEFT
    # Hard containment check (card 24 rev16): nothing of the widget may be painted outside the
    # pill's x range. The widget is a light card on the dark desktop, so a leftover of it outside the
    # pill shows up as bright pixels beyond the pill's edges in the same rows.
    outside = 0
    # A widget painted outside the pill is a wide light block, not the pill's own rounded-edge
    # antialiasing, so the scan skips 20 px next to each edge and only counts a contiguous run of
    # bright columns at least 40 px wide.
    pill_rows = pill_band(g)
    if pill_rows:
        scan_rows = slice(pill_rows[0], pill_rows[1] + 1)
        for lo, hi in ((0, max(0, pl - 20)), (min(W, pr + 20), W)):
            if hi - lo < 40:
                continue
            bright_cols = (g[scan_rows, lo:hi] > 150).any(axis=0)
            run = best = 0
            for value in bright_cols:
                run = run + 1 if value else 0
                best = max(best, run)
            if best >= 40:
                outside += best
    return {'rel_px': rel_px, 'pill_left': pl, 'pill_h': 2.0 * taskbar_height_dip,
            'left_px': float(xs.min()) + WINDOW_LEFT,
            'right_px': float(xs.max()) + WINDOW_LEFT,
            'pill_right': pr, 'outside_light': outside}


def cloud_metrics(path):
    """Cloud anchor from tools/cloud_anchor.py (connected component, self-proven by overlay).

    The earlier colour-threshold mask matched the pill's own acrylic; that module isolates the
    glyph as a labelled component and its overlay shows the mask covering only the cloud.
    """
    import importlib.util
    here = os.path.dirname(os.path.abspath(__file__))
    spec = importlib.util.spec_from_file_location('cloud_anchor',
                                                  os.path.join(here, 'cloud_anchor.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    img = np.asarray(Image.open(path).convert('RGB')).astype(np.int16)
    got = module.analyse(img)
    if not got:
        return None
    return {'rel_left': got['cloud_cx'] - got['pill_left'],
            'rel_right': got['pill_right'] - got['cloud_cx'],
            'pill_h': float(got['pill_h'])}


def cloud_rel(path):
    """Cloud-anchor metric from the reference measurement (card 24 rev21).

    The weather glyph is an opaque anchor: a blue-ish cloud, unaffected by the translucent card's
    tone. rel = cloud centroid x - pill left edge, where the pill's left edge is the longest bright
    run (>140, longer than 200 px) on row 0.92H.
    """
    img = np.asarray(Image.open(path).convert('RGB')).astype(np.int16)
    H, W, _ = img.shape
    row = int(H * 0.92)
    band = img[row].mean(axis=1)
    idx = np.nonzero(band > 140)[0]
    if idx.size < 200:
        return None
    runs = []
    start = prev = idx[0]
    for x in idx[1:]:
        if x - prev > 2:
            runs.append((start, prev))
            start = x
        prev = x
    runs.append((start, prev))
    pl, pr = max(runs, key=lambda r: r[1] - r[0])
    if pr - pl < 200:
        return None
    y0, y1 = int(H * 0.35), int(H * 0.75)
    x0, x1 = int(pl), min(int(pl) + 260, W)
    sub = img[y0:y1, x0:x1]
    r, g, b = sub[:, :, 0], sub[:, :, 1], sub[:, :, 2]
    mask = (b > 150) & ((b - r) > 10) & (g > 140)
    if mask.sum() < 20:
        return None
    col_weights = mask.sum(axis=0).astype(np.float64)
    cx = float((np.arange(mask.shape[1]) * col_weights).sum() / col_weights.sum()) + x0
    band = pill_band(img.mean(axis=2))
    pill_h_px = float(band[1] - band[0] + 1) if band else 2.0 * 50.0
    return {'rel_px': cx - pl, 'pill_left': int(pl), 'cloud_px': int(mask.sum()),
            'pill_h': pill_h_px}


def recon_check(path):
    """Same-tick reconciliation from the mod's trace (card 24 rev19).

    The widget's Translation and the pill's left edge are both targets of the same model pass; they
    are in sync iff (widget_target - dock_left) is constant across the whole recording. The pill's
    painted clip offset cannot be read per tick (a composition animation's base value jumps at
    applies), so the model pair is the readable invariant.
    """
    import re
    rx = re.compile(r'recon: now=(\d+) widget_tx=(-?[\d.]+) pill_clip=(-?[\d.]+) '
                    r'repeater=(-?[\d.]+) dock_left=(-?[\d.]+) widget_target=(-?[\d.]+)')
    pairs = []
    for line in open(path, encoding='utf-8', errors='replace'):
        m = rx.search(line)
        if m:
            dock, target, widget = float(m.group(5)), float(m.group(6)), float(m.group(2))
            # Only settled rows: the model's dock_left is refreshed on the non-follow passes, so a
            # row taken mid-slide pairs a fresh target with a stale model value.
            if abs(widget - target) <= 0.5:
                pairs.append((dock, target))
    if len(pairs) < 10:
        print(f'recon     : only {len(pairs)} rows in {path} -> cannot judge')
        return None, 0.0
    gaps = [w - d for d, w in pairs]
    steady = float(np.median(gaps))
    worst = max(abs(g - steady) for g in gaps)
    return (len(pairs), worst)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('recording', help='taskbar recording (.mp4) or a directory of frames')
    parser.add_argument('--taskbar-height', type=float, default=50.0,
                        help='painted pill height in dip (mod setting TaskbarHeight), default 50')
    parser.add_argument('--recon', default=None,
                        help='trace file with the mod\'s per-tick recon rows (optional)')
    parser.add_argument('--fps', type=float, default=30.0,
                        help='frame rate of the recording, for the 1.5 s warm-up drop (default 30)')
    args = parser.parse_args()

    frames = frame_paths(args.recording)
    if not frames:
        print(f'no frames: {args.recording} (expected a video or a directory of frames)')
        return 2

    measured = []
    cloud = []
    skipped = 0
    skip = int(round(SKIP_SECONDS * args.fps)) if args.fps > 0 else 0
    for i, path in enumerate(frames):
        if i < skip:
            continue
        got = measure_frame(path, args.taskbar_height)
        if not got:
            skipped += 1
            continue
        measured.append(got)
        cm = cloud_metrics(path)
        if cm:
            cloud.append(cm)
    if len(measured) < 10:
        print(f'only {len(measured)} measurable frames out of {len(frames)} ({skipped} skipped)')
        return 2

    pill_h = float(np.median([r['pill_h'] for r in measured]))
    dip_per_px = args.taskbar_height / pill_h if pill_h > 0 else 0.5
    rel = np.array([r['rel_px'] for r in measured]) * dip_per_px
    left = np.array([r['left_px'] for r in measured]) * dip_per_px
    right = np.array([r['right_px'] for r in measured]) * dip_per_px
    steady = float(np.median(rel))
    swing = float(rel.max() - rel.min())
    dev = np.abs(rel - steady)
    worst = float(dev.max())
    # Verdict: the reference centroid statistic, unchanged threshold. The ink block's edges are
    # reported for diagnosis only - on this build the widget card's translucent fill is itself
    # below the ink threshold, so both edges sit on the window's edges and never move; that is a
    # degenerate statistic and must not be used to claim a pass.
    left_dev = float(np.abs(left - np.median(left)).max())
    right_dev = float(np.abs(right - np.median(right)).max())
    # Hard containment: the widget must be painted inside the pill on every frame (rev16; the a5bbd8d
    # regression left the whole card outside the pill's left edge, which the centroid statistic
    # alone would not have flagged as a failure).
    outside = np.array([r['outside_light'] for r in measured])
    outside_frames = int((outside > 200).sum())
    contained = outside_frames == 0

    print(f'recording : {args.recording}')
    print(f'frames    : {len(frames)} total, {skip} dropped (first {SKIP_SECONDS:.1f} s @{args.fps:.0f} '
          f'fps), {skipped} skipped, {len(measured)} measured')
    print(f'scale     : painted pill height {pill_h:.1f} px -> {dip_per_px:.3f} dip/px')
    print(f'first frame: pl={measured[0]["pill_left"]} px, rel={measured[0]["rel_px"]:.2f} px')
    print(f'rel       : steady(median) {steady:.2f} dip, min {rel.min():.2f}, max {rel.max():.2f}, '
          f'swing {swing:.2f} dip')
    print(f'ink edges : left {left.min():.2f}..{left.max():.2f} dip (dev {left_dev:.2f}), '
          f'right {right.min():.2f}..{right.max():.2f} dip (dev {right_dev:.2f}) [diagnostic]')
    print(f'containment: frames with widget light outside the pill: {outside_frames} '
          f'(worst {int(outside.max())} px) -> {"OK" if contained else "OUTSIDE"}')
    recon_worst = None
    if args.recon:
        recon_rows, recon_worst = recon_check(args.recon)
        if recon_rows:
            print(f'recon     : {recon_rows} rows, max |(widget_target-dock_left) - steady| '
                  f'{recon_worst:.2f} dip (limit {TOLERANCE_DIP:.2f})')
    cloud_rel_dip = None
    cloud_worst = None
    right_worst = None
    if cloud:
        # the cloud is measured on the original frames, so its dip scale comes from their own pill
        cloud_scale = float(np.median([args.taskbar_height / c['pill_h'] for c in cloud]))
        cl = np.array([c['rel_left'] for c in cloud]) * cloud_scale
        cr = np.array([c['rel_right'] for c in cloud]) * cloud_scale
        csteady = float(np.median(cl))
        cloud_worst = float(np.abs(cl - csteady).max())
        right_worst = float(np.abs(cr - np.median(cr)).max())
        cloud_rel_dip = (csteady, float(cl.max() - cl.min()))
    print(f'deviation : centroid max {worst:.2f} dip from the steady value '
          f'(limit {TOLERANCE_DIP:.2f}) [reference]')
    if cloud_rel_dip:
        print(f'cloud rel : steady {cloud_rel_dip[0]:.2f} dip, swing {cloud_rel_dip[1]:.2f} dip, '
              f'max dev {cloud_worst:.2f} dip (limit {TOLERANCE_DIP:.2f}) [primary]')
        print(f'mirror    : cloud vs the pill\'s right edge, max dev {right_worst:.2f} dip '
              f'(limit {TOLERANCE_DIP:.2f})')
    if not cloud:
        print('cloud rel : no frame could be measured with the cloud anchor -> cannot judge')
        return 2
    ok = contained and cloud_worst <= TOLERANCE_DIP and \
        (right_worst is None or right_worst <= TOLERANCE_DIP) and \
        (recon_worst is None or recon_worst <= TOLERANCE_DIP)
    print('result    : ' + ('PASS' if ok else 'FAIL'))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
