#!/usr/bin/env python3
"""A host pointer stored into a retail slot, with narrower members behind it (the M-152 class, r740).

M-152 (console, garage shop view): `lbl_1_bss_8FD60` is `u32[2]` on retail, a 4-byte pointer then a u16 at +4 and a u16 at +6.
bg_win.c's host arm aliased it through FZGX_OWNER macros: `(*(uptr *)owner)` at +0 and `(*(u16 *)(owner + 4))` / `(owner + 6)`.
The host pointer takes 8 bytes, so storing it and then the two u16 overwrote its upper half: the next dereference faulted at
0x0000fffff93bcf70. The member views of the per-function copies hide it: each macro is correct alone.

What this audit does: it reads every `#define NAME (*(T *)(OWNER__fzgx_owner + OFF))` of `src/` (the host arm of the TU's
per-function object copies) and reports, per owner, every wide slot (`uptr`, `sptr`, any `T *`) whose 8 bytes
[OFF, OFF + 8) hold the start of another member of the same owner. Rows are `O-wide`, severity high: a wide slot that is
overlapped is a bug unless the other member is a view of the same bytes (then say so in ownerwide_triage.json, `why` mandatory).
The fix: keep the pointer in the owner's 8 bytes (or widen the host object) and give the narrow members objects of their own.
Not seen: a view written as a struct member, or an owner reached through an array index (the sibview / shadowpad audits).

Usage (decomp root):  python3 tools/portable/ownerwide_audit.py [--json OUT] [--no-triage] [--root DIR]
Exit status: 0 (the rows are a report).
"""
import glob
import json
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TRIAGE = Path(__file__).resolve().parent / "ownerwide_triage.json"
PAT = re.compile(r'#define\s+(\w+)\s+\(\*\(([^()]*?)\s*\*\)\(?(\w+)__fzgx_owner(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)?\)')


def wide(t):
    return t in ("uptr", "sptr") or t.endswith("*")


def scan(root):
    owners = defaultdict(list)
    for f in sorted(glob.glob(str(root / "src/**/*.c"), recursive=True)):
        rel = str(Path(f).relative_to(root))
        for ln, line in enumerate(open(f, errors="ignore"), 1):
            m = PAT.match(line.strip())
            if m:
                owners[(rel, m.group(3))].append((int(m.group(4), 0) if m.group(4) else 0, m.group(2).strip(), m.group(1), ln))
    rows = []
    for (rel, owner), v in sorted(owners.items()):
        seen = set()
        for off, t, name, ln in v:
            if not wide(t):
                continue
            for off2, t2, name2, ln2 in v:
                if off < off2 < off + 8 and (off, off2) not in seen:
                    seen.add((off, off2))
                    rows.append({"file": rel, "owner": owner, "wide": t, "off": off, "other": t2, "off2": off2,
                                 "line": ln, "line2": ln2, "names": [name, name2]})
    return rows


def main(argv):
    root = Path(argv[argv.index("--root") + 1]).resolve() if "--root" in argv else ROOT
    rows = scan(root)
    triage = [] if "--no-triage" in argv else (json.loads(TRIAGE.read_text()) if TRIAGE.exists() else [])
    for r in rows:
        t = [e for e in triage if e["file"] == r["file"] and e.get("owner") in (None, r["owner"])]
        r["triaged"] = t[0]["why"] if t else ""
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1))
    for r in rows:
        print("%s%s:%d %s: wide %s at +0x%X overlaps %s at +0x%X (line %d)" % (
            "[triaged] " if r["triaged"] else "", r["file"], r["line"], r["owner"], r["wide"], r["off"], r["other"], r["off2"], r["line2"]))
    print("ownerwide: %d row(s), %d open" % (len(rows), sum(1 for r in rows if not r["triaged"])))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
