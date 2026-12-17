#!/usr/bin/env python3
"""Raw offsets over a base that is a member or an expression, whose record nobody names (the M-148 class, r710).

M-148 (console, story mission): `fn_1_CDC8C` computed the distance left to the goal as
`*(f32 *)(HudSource.unk_8 + 0xFC) * HudSource.unk_C[4] - *(f32 *)(HudSource.unk_8 + 0xF8)`. The base is a `u8 *` member of a
view of `lbl_1_bss_84`, a `void *[6]` that story_mode_b.c fills (`lbl_1_bss_84[2] = ((ActionCar *)car)->field49c`, another
`void *`). The pointee, a CarProgress, is named nowhere on the way, and CarProgress holds two pointers, so its floats sit at
0x100 / 0x104 on the host and the raw 0xF8 / 0xFC read `unk_E8[2]` / `unk_E8[3]`. Why nothing saw it:
  rawoff_audit   reads a base only when it is an identifier chain (`p`, `p->m`); `(*((HudSource *)&lbl_1_bss_84)).unk_8` is none,
                 and a LOW row needs a record the function itself names (it names only HudSource);
  rawgaps G-raw, lp64_audit A / I   need a base libclang types as a widening record, or one traced to a parameter or a global;
  viewshift, sibview, namedoff, stride, padview   compare declared views and names: no view of CarProgress exists on this path.
No flow analysis recovers the type (two `void *` hops), and the offsets alone do not name it either: the pair f32 at +0xF8 and
+0xFC fits 63 records of the tree that widen (measured with a layout index of every record, retail against host).

What this audit does: it lists the rest, so that a person reads the stores of the base. It takes rawoff_audit's access finder with
a base that may be ANY expression, keeps the accesses whose base is a member path (`a.b`, `a->b`, `(*(V *)&g).m`) or an
expression, not a plain local or parameter (rawoff and rawgaps follow those through the callers), at a constant offset of 0x20 or
more, with no record resolved for the base, and prints one row per (function, base) with the offsets and widths read.
A row is closed by an entry of rawbase_triage.json ({file, fn, base (optional), why}, `why` mandatory) once the object behind the
base is known: a record that has no pointer before the offset, a disc file image, a rodata pool, a register block. The fix of an
open row is to type the member (`CarProgress *`) and read it by member.

Usage (decomp root):
  python3 tools/portable/rawbase_audit.py [--only SUBSTR] [--rev REV] [--json OUT] [--no-triage] [--all]
  --only SUBSTR   report rows whose file or function contains SUBSTR
  --no-triage     print the triaged rows too (--all: with their reason)
Exit status: 0 (the rows are a report, not a failure). About 1 minute over the tree (rawoff_audit's text parse).
"""
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import padview_audit as pv  # noqa: E402
import rawoff_audit as ro  # noqa: E402

MIN_K = 0x20
TRIAGE = Path(__file__).resolve().parent / "rawbase_triage.json"


class BaseAudit(ro.RawAudit):
    def __init__(self, files, only):
        super().__init__(files, only)
        self.open = []

    # An expression that is not an identifier chain is a base too: its type is what the audit does not know.
    def addr_term(self, t, ctx):
        r = super().addr_term(t, ctx)
        if r is not None:
            return r
        t2 = t.strip()
        while t2.startswith("(") and pv.match_close(t2, 0, "(", ")") == len(t2) - 1:
            t2 = t2[1:-1].strip()
        if re.search(r"[A-Za-z_]", t2) and not re.match(r"^(?:sizeof|return)\b", t2) and "?" not in t2:
            return re.sub(r"\s+", "", t2), 0, 1
        return None

    def judge_low(self, row, f, path, ctx):
        if row["K"] >= MIN_K and re.search(r"->|\.|[(]", row["base"]):
            self.open.append(row)
        return []


def usa_twin(path):
    """r820: a PAL/JP copy (`x_palNN_regional.c`, `x_regional.c`) holds the same function, the same base text and the same object
    as the USA file `x.c`; the proofs of the triage are about the OBJECT behind the base (no pointer before the offset, a file
    image, a pointer-free record), which the two copies share, so an entry of the USA file closes the same (fn, base) here."""
    return re.sub(r"(?:_pal\w*)?_regional\.c$", ".c", path)


def load_triage(path):
    if not path.exists():
        return []
    out = json.loads(path.read_text())
    for e in out:
        if not e.get("why"):
            sys.exit(f"{path}: an entry without `why`: {e}")
    return out


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    files = pv.read_tree(opt("--rev"))
    an = BaseAudit(files, opt("--only"))
    an.scan()
    triage = [] if "--no-triage" in argv else load_triage(TRIAGE)
    groups = defaultdict(dict)
    for r in an.open:
        groups[(r["file"], r["func"], r["base"])][(r["K"], r["width"])] = r
    rows, closed = [], 0
    for (path, fn, base), accs in sorted(groups.items()):
        twin = usa_twin(path)
        why = next((e["why"] for e in triage if e["file"] in (path, twin) and e.get("fn", fn) == fn
                    and e.get("base", base) == base), None)
        if why:
            closed += 1
            if "--all" not in argv:
                continue
        first = accs[min(accs)]
        rows.append(dict(file=path, line=first["line"], func=fn, base=base, why=why,
                         offsets=[[k, w] for k, w in sorted(accs)], expr=first["expr"]))
    for r in rows:
        offs = " ".join(f"+0x{k:X}(w{w})" for k, w in r["offsets"])
        print(f"[{'TRIAGED' if r['why'] else 'OPEN'}] R-base {r['file']}:{r['line']} {r['func']}: `{r['base']}` read at {offs}")
        print(f"    {r['expr']}" + (f"\n    why: {r['why']}" if r["why"] else ""))
    n_open = sum(1 for r in rows if not r["why"])
    print(f"{n_open} open row(s), {closed} triaged")
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
