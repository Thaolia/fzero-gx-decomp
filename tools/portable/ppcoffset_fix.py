#!/usr/bin/env python3
"""Apply lp64_audit.py's check-I and check-C-infer fixes. I: raw PowerPC offsets from an untyped base
whose record type the audit inferred from the callers or from the global's declaration (M-051,
M-060, M-064, M-067). C-infer: an allocation sized with a PowerPC constant whose buffer a callee uses
as a layout-variant record (M-054, M-066, M-068): the constant becomes `n * sizeof(T)` or
`sizeof(T) + m * sizeof(E)`, the same value under MWCC.

Each fixable finding carries the byte range of the offset literal and the member it names in the
PowerPC layout. The literal becomes `(uptr)&((T *)0)->member`: MWCC folds it to the same constant,
so the retail build keeps its bytes, and an LP64 build gets the member's own offset. When the member
is a pointer read through a 32-bit cast (`*(u32 *)(p + C)`), the cast type becomes `uptr`/`sptr`
(the same 32-bit types under MWCC). Accesses with a stride, an offset past the record, a member
path with a remaining byte offset, or a record not visible in the file are left to a person.

Every file is checked with unitcheck.py (MWCC objects of the file's units against the baseline);
a file that differs is retried one site at a time and keeps only the sites that leave MWCC
unchanged. Files with uncommitted changes are skipped unless --allow-dirty.

  python3 tools/portable/lp64_audit.py --jobs 16 --json AUDIT.json
  python3 tools/portable/ppcoffset_fix.py --json AUDIT.json [--only SUBSTRING] [--dry-run] [--allow-dirty]
      [--local-types]
Only records declared under include/ are used by default: a file-local view may itself carry PowerPC
pads, so its LP64 offsets prove nothing (--local-types accepts them).
"""
import collections
import json
import re
import subprocess
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WIDEN = {"u32": "uptr", "s32": "sptr", "unsigned int": "uptr", "int": "sptr", "unsigned long": "uptr",
         "long": "sptr"}
INT_LIT = re.compile(rb"^(0[xX][0-9a-fA-F]+|\d+)[uUlL]*$")


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def unitcheck(paths):
    rel = [str(Path(p).resolve().relative_to(ROOT)) for p in paths]
    out = subprocess.run([sys.executable, str(ROOT / "tools/portable/unitcheck.py")] + rel,
                         cwd=ROOT, capture_output=True, text=True).stdout
    last = [l for l in out.splitlines() if "units checked" in l]
    m = re.search(r"(\d+) units checked, (\d+) differ or fail", last[-1]) if last else None
    return bool(m and int(m.group(1)) > 0 and m.group(2) == "0"), (last[-1] if last else out[-300:])


def edits_for(src, fix):
    """[(start, end, new bytes)] for one finding, or None when the source no longer matches."""
    a, b = fix["lit"]
    if not INT_LIT.match(src[a:b]):
        return None
    out = [(a, b, fix["expr"].encode())]
    ct = fix.get("ctype")
    if ct:
        s, e, _ = ct
        m = re.match(rb"\(\s*((?:unsigned\s+|signed\s+)?\w+)\s*\*\s*\)", src[s:e])
        new = WIDEN.get(" ".join(m.group(1).decode().split())) if m else None
        if not new:
            return None
        ts, te = s + m.start(1), s + m.end(1)
        if ts < b and a < te:
            return None
        out.append((ts, te, new.encode()))
    return out


def apply(src, edits):
    for a, b, new in sorted(edits, key=lambda t: -t[0]):
        src = src[:a] + new + src[b:]
    return src


def main():
    rep = json.loads(Path(opt("--json")).read_text())
    only = opt("--only")
    dirty = set()
    if "--allow-dirty" not in sys.argv:
        dirty = set(subprocess.run(["git", "diff", "--name-only", "HEAD"], cwd=ROOT, capture_output=True,
                                   text=True).stdout.split())
    by_file = collections.defaultdict(list)
    skipped = collections.Counter()
    for r in rep["findings"]:
        if r["check"] not in ("I", "C-infer"):
            continue
        if r["check"] == "C-infer" and "--no-alloc" in sys.argv:
            continue
        fx = r.get("fix")
        if not fx:
            skipped["no exact fix (stride, partial member, beyond the record)"] += 1
            continue
        if not fx.get("visible"):
            skipped["record not visible in the file"] += 1
            continue
        if not fx.get("shared") and "--local-types" not in sys.argv:
            skipped["inferred type is a file-local view (--local-types to allow)"] += 1
            continue
        p = Path(fx["path"])
        rel = str(p.relative_to(ROOT)) if p.is_absolute() else str(p)
        if only and only not in rel:
            continue
        if rel in dirty:
            skipped["file has uncommitted changes"] += 1
            continue
        by_file[rel].append(r)
    total_kept = 0
    for rel, rows in sorted(by_file.items()):
        path = ROOT / rel
        orig = path.read_bytes()
        sites = []
        seen = set()
        for r in rows:
            key = tuple(r["fix"]["lit"])
            if key in seen:
                continue
            seen.add(key)
            e = edits_for(orig, r["fix"])
            if e is None:
                skipped["source no longer matches the audit"] += 1
                continue
            sites.append((r, e))
        if not sites:
            continue
        print(f"{rel}: {len(sites)} site(s)")
        for r, e in sites:
            print(f"  :{r['line']} {r['function']}: {r.get('offset', r.get('size', 0)):#x} -> {r['fix']['expr']}"
                  + (" (+cast widened)" if len(e) > 1 else ""))
        if "--dry-run" in sys.argv:
            continue
        path.write_bytes(apply(orig, [x for _, e in sites for x in e]))
        ok, msg = unitcheck([path])
        if ok:
            total_kept += len(sites)
            print(f"  kept all: {msg}")
            continue
        print(f"  MWCC differs with all sites ({msg}); trying one at a time")
        path.write_bytes(orig)
        kept = []
        for r, e in sites:
            trial = apply(orig, [x for _, ee in kept for x in ee] + e)
            path.write_bytes(trial)
            ok, msg = unitcheck([path])
            if ok:
                kept.append((r, e))
            else:
                print(f"  dropped :{r['line']} ({msg})")
        path.write_bytes(apply(orig, [x for _, e in kept for x in e]))
        total_kept += len(kept)
        print(f"  kept {len(kept)}/{len(sites)}")
    print(f"{total_kept} site(s) rewritten in {len(by_file)} file(s)")
    for why, n in skipped.most_common():
        print(f"  not rewritten: {n} {why}")


if __name__ == "__main__":
    main()
