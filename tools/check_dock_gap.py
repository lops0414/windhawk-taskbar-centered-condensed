"""R30 dock-gap acceptance gate.

Checks a real maximized window's visible bottom against the dock pill and screen bottom:
  gapTop = pillTop - maxBottom
  gapBottom = screenBottom - pillBottom
  delta = abs(gapTop - gapBottom)
  expectedGap = 2 * abs(TaskbarOffsetY)  (effective non-flattened offset; dip)

PASS requires measured finite values, gapTop > 0, delta <= 1 dip, and both gaps within 1 dip of
expectedGap. Missing, touching, unequal, or offset-mismatched measurements are FAIL (exit 1).

Inputs (all values dip):
  python tools/check_dock_gap.py --offset-y 6 --max-bottom 886 --pill-top 898 \
      --pill-bottom 948 --screen-bottom 960
  python tools/check_dock_gap.py --json measurement.json
  python tools/check_dock_gap.py --trace path/to/mod-trace.txt   # last dock-gap: line
  python tools/check_dock_gap.py --selftest

JSON keys: offsetY, maxBottom, pillTop, pillBottom, screenBottom. The gate computes expectedGap
itself from offsetY; a supplied expectedGap is ignored. Exit codes: 0 PASS, 1 FAIL, 2 usage/input.
"""

import argparse
import json
import math
import re
import sys

KEYS = ("offsetY", "maxBottom", "pillTop", "pillBottom", "screenBottom")
EPS = 1e-9


def expected_gap(offset_y):
    return 2.0 * abs(offset_y)


def evaluate(m):
    """Return (fields dict, reasons list, passed bool). Never rounds before comparison."""
    missing = [k for k in KEYS if m.get(k) is None]
    reasons = []
    vals = {}
    for k in KEYS:
        v = m.get(k)
        if v is None:
            vals[k] = float("nan")
            continue
        try:
            x = float(v)
        except (TypeError, ValueError):
            x = float("nan")
        vals[k] = x
        if not math.isfinite(x):
            missing.append(k)
    if missing:
        reasons.append("missing/non-finite: " + ",".join(sorted(set(missing))))
    off = vals["offsetY"]
    mb, pt, pb, sb = (vals[k] for k in ("maxBottom", "pillTop", "pillBottom", "screenBottom"))
    eg = expected_gap(off) if math.isfinite(off) else float("nan")
    gt = pt - mb
    gb = sb - pb
    delta = abs(gt - gb)
    if math.isfinite(gt) and (gt <= 0.0 or abs(gt) <= EPS):
        reasons.append("gapTop<=0 (maximized window touches/overlaps dock)")
    if math.isfinite(delta) and delta > 1.0 + EPS:
        reasons.append("|gapTop-gapBottom|>1 dip")
    if math.isfinite(gt) and math.isfinite(eg) and abs(gt - eg) > 1.0 + EPS:
        reasons.append("|gapTop-expectedGap|>1 dip")
    if math.isfinite(gb) and math.isfinite(eg) and abs(gb - eg) > 1.0 + EPS:
        reasons.append("|gapBottom-expectedGap|>1 dip")
    passed = not reasons
    fields = {"maxBottom": mb, "pillTop": pt, "pillBottom": pb, "screenBottom": sb,
              "gapTop": gt, "gapBottom": gb, "delta": delta, "offsetY": off,
              "expectedGap": eg}
    return fields, reasons, passed


def fmt(v):
    return "nan" if not math.isfinite(v) else f"{v:.2f}"


def emit(m, prefix=""):
    fields, reasons, passed = evaluate(m)
    print(prefix + "dock-gap: " + " ".join(f"{k}={fmt(fields[k])}" for k in
          ("maxBottom", "pillTop", "pillBottom", "screenBottom", "gapTop", "gapBottom", "delta"))
          + f" offsetY={fmt(fields['offsetY'])} expectedGap={fmt(fields['expectedGap'])}"
          + f" result={'OK' if passed else 'FAIL'}")
    for reason in reasons:
        print("  reason: " + reason)
    return 0 if passed else 1


def parse_trace(path):
    line = None
    with open(path, encoding="utf-8", errors="replace") as handle:
        for raw in handle:
            if "dock-gap:" in raw and "phase=" in raw:
                line = raw
    if line is None:
        return {}
    return {k: float(v) for k, v in re.findall(r"\b(offsetY|maxBottom|pillTop|pillBottom|screenBottom)=([-+0-9.eE]+)", line)}


def selftest():
    cases = [
        ("equal-separated offset6", dict(offsetY=6, maxBottom=886, pillTop=898, pillBottom=948, screenBottom=960), True),
        ("touch gapTop=0", dict(offsetY=6, maxBottom=898, pillTop=898, pillBottom=948, screenBottom=960), False),
        ("unequal gaps >1", dict(offsetY=6, maxBottom=880, pillTop=898, pillBottom=948, screenBottom=960), False),
        ("hardcoded6 wrong for offset6", dict(offsetY=6, maxBottom=892, pillTop=898, pillBottom=948, screenBottom=960), False),
        ("offset4 dynamic expected8", dict(offsetY=4, maxBottom=890, pillTop=898, pillBottom=952, screenBottom=960), True),
        ("offset8 dynamic expected16", dict(offsetY=8, maxBottom=882, pillTop=898, pillBottom=944, screenBottom=960), True),
        ("offset0 expected0 cannot separate equally", dict(offsetY=0, maxBottom=886, pillTop=898, pillBottom=948, screenBottom=960), False),
        ("missing maxBottom", dict(offsetY=6, pillTop=898, pillBottom=948, screenBottom=960), False),
        ("missing offsetY", dict(maxBottom=886, pillTop=898, pillBottom=948, screenBottom=960), False),
    ]
    failed = 0
    for name, measure, want in cases:
        fields, reasons, passed = evaluate(measure)
        ok = passed == want
        print(("PASS " if ok else "SELFTEST-BAD ") + name + ": " + ("OK" if passed else "FAIL") + (f" ({'; '.join(reasons)})" if reasons else ""))
        if not ok:
            failed += 1
    print(f"SELFTEST {'OK' if failed == 0 else 'FAILED'} ({len(cases) - failed}/{len(cases)} expected outcomes)")
    return 0 if failed == 0 else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--json", help="JSON measurement file")
    ap.add_argument("--trace", help="mod trace containing a dock-gap: line")
    for k, flag in (("offsetY", "--offset-y"), ("maxBottom", "--max-bottom"), ("pillTop", "--pill-top"), ("pillBottom", "--pill-bottom"), ("screenBottom", "--screen-bottom")):
        ap.add_argument(flag, dest=k, type=float, default=None)
    args = ap.parse_args(argv)
    if args.selftest:
        return selftest()
    m = {}
    if args.json:
        try:
            with open(args.json, encoding="utf-8-sig") as handle:
                m = json.load(handle)
        except Exception as exc:
            print(f"dock-gap: input error: {exc} result=FAIL")
            return 2
    if args.trace:
        m = parse_trace(args.trace)
    for k in KEYS:
        v = getattr(args, k, None)
        if v is not None:
            m[k] = v
    return emit(m)


if __name__ == "__main__":
    sys.exit(main())
