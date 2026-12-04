#!/usr/bin/env python3
"""Arrays of pointers walked, sized or viewed with the PowerPC pointer width of 4 bytes (the M-135 class).

M-135 (customize/emb_paste_editor.c): `fn_3_12B14` released the emblem pool with
`off = k * 4; if (*(void **)((u8 *)pool->items + off) != NULL) free(*(void **)((u8 *)pool->items + off))`: `items` is
an array of pointers, 4 bytes per entry on the console and 8 on the LP64 host, so every second step read half of two
neighbouring entries and `free` received a forged pointer. Its sibling `fn_3_11FF0` allocated the rows of the same
storage with `0x200` bytes (128 pointers on the console, 64 on the host) through a second view of the same global that
declared the row as `u32 *`: a heap overrun. No existing audit saw either: stride_audit (R-alloc / R-elem) looks at
allocation sizes and element variables, rawgaps_audit / rawoff_audit at constant offsets over record members,
extsize_audit at array extents, ptralloc_audit at allocations whose destination is pointer-typed; here the walk is an
offset EXPRESSION over a pointer array and the allocation's destination is a `u32 *`.

One libclang pass per translation unit (aarch64 host: `#ifdef __MWERKS__` branches are not parsed, so a host fix that
keeps the original text for MWCC makes the finding disappear), three checks:

  A  An element of a pointer array reached with 4 bytes per entry:
       off    `*(T *)((u8 *)base + off)` (also `(char *)`, `(void *)`, an integer address) where `off` carries a stride-4
              term (`k * 4`, `4 * k`, `k << 2`, a sum containing one, a local bound only to such forms or stepped by
              4: `off = k * 4;`), the base is a pointer / array whose ELEMENTS are pointers, function pointers or
              `uptr`/`sptr` (`void **items`, `T *tab[N]`, `uptr *`), and the access is a pointer (or a 4-byte word that
              reaches a pointer). Terms with `sizeof` are host-sized: no evidence.
       const  the same with a constant byte offset that is a multiple of 4 (`*(void **)((u8 *)items + 8)`): entry 2 on
              the console, entry 1 on the host (rawoff_audit does this for record members only).
       step   a cursor `p` of any type moved by `p += 4` / `p = p + 4` and read as `*(void **)p`, bound to a pointer
              array or not.
       view32 `((u32 *)ptrs)[k]`, `*((u32 *)ptrs + k)`, `*(u32 *)ptrs`: a pointer array read or written as 32-bit words.
       viewpp `((void **)words)[k]`: a 32-bit word array read as pointers (entries 8 bytes wide).
  B  A pointer array allocated, zeroed or copied in hard-coded 4-byte entries: `lhs = alloc(heap, 0x200, ..)` with
     `lhs` a `void **` (the allocators of ptralloc_audit), `memset` / `memcpy` / `fn_80008BEC` / `fn_80008BA8` /
     `DCFlushRange`... over a pointer array with a literal size that is a multiple of 4 (a constant array whose size is
     exactly N * 4 is proved) or `n * 4` / `n << 2`. `sizeof` in the size: host-sized, skipped.
  C  Two views of one global that disagree about a pointer array: `(V *)&G` / `(V *)G` where G's declared type has a
     pointer-to-pointer member and V a pointer-to-4-byte-integer member at the same RETAIL offset (or an array of pointers
     against an array of words), or the reverse. This is fn_3_11FF0: `fn_3_11FF0_Bank.unk_8` (`u32 *`) over
     `PasteBank.items` (`void **`) at +8. Evidence: uses of the narrow field (assigned from an allocation, indexed).

Ranks (as imgaddr_audit / rawgaps_audit): proved (strong type evidence on both sides and a sink: the loaded or stored
element is freed, passed, dereferenced, stored or compared as a pointer), likely, triaged (tools/portable/ptrwalk_triage.json:
[{file, fn?, check?, form?, base?, why}], `why` mandatory), coincidence (`--all`: spelled with an FZGX_* accessor, or a weak view).
Keys are stable (`check|form|file|fn|base|access|stride`, no line numbers).

  python3 tools/portable/ptrwalk_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--check A,B,C] [--all] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache]

--rev REV audits the tree of a git revision (`git archive` into a scratch directory, `build/GFZE01/include` linked from
the live tree, a private scan cache), as rawgaps_audit does (this wrapper is copied from it).
The number of parse errors is printed: a high count means the includes were not found, not that the tree is clean.

Not handled: strides spelled through a function (`idx(k)`), a pointer array reached through a macro accessor, a
word array that holds disc data (FZGX_BE*_LOAD), loops that count by `i += 4` over an index used as an element number
(the element of the array is then `ptrs[i / 4]`).
"""
import collections
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("PTRWALK_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="ptrwalk_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, PTRWALK_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "ptrwalk_triage.json")]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import scan, source_files  # noqa: E402
from ptrwalk_scan import per_file  # noqa: E402

ROOT = C.ROOT
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}


def view_rows(views, uses):
    """C: dedupe one row per (file, global, view type, retail offset)."""
    by_field = collections.defaultdict(set)
    for u in uses:
        by_field[tuple(u["field"])].add(u["kind"])
    rows = {}
    for v in views:
        narrow = v["vfield"] if v["vcls"] in ("p32", "a32") else v["dfield"]
        wide = v["dfield"] if v["vcls"] in ("p32", "a32") else v["vfield"]
        ngen = v["vgen"] if v["vcls"] in ("p32", "a32") else v["ggen"]
        kinds = by_field.get(tuple(narrow), set())
        if kinds & {"alloc", "index"}:
            rank = "proved"
            ev = "the narrow member is %s" % "/".join(sorted(kinds & {"alloc", "index"}))
        elif ngen:
            rank = "coincidence"
            ev = "the narrow member sits in a generated header and is never indexed or allocated"
        else:
            rank = "likely"
            ev = "no allocation or index of the narrow member seen"
        nname = v["vname"] if v["vcls"] in ("p32", "a32") else v["dname"]
        key = "C|view|%s|%s|%s|%s" % (v["file"], v["glob"], v["vtype"], nname)
        if key in rows:
            rows[key]["ros"].add(v["ro"])
            continue
        rows[key] = dict(check="C", form="view", rank=rank, file=v["file"], line=v["line"], fn=v["fn"],
                         base="%s as %s" % (v["glob"], v["vtype"]), key=key, access=v["vcls"], stride=nname, ros={v["ro"]},
                         msg="`%s` (declared %s) is viewed as %s; the declaration has %s `%s`, the view has %s `%s` at the "
                             "same retail offset (%s)" % (v["glob"], v["gtype"], v["vtype"], v["dcls"], v["dname"],
                                                          v["vcls"], v["vname"], ev))
    for r in rows.values():
        r["msg"] += " [retail +%s]" % ",+".join("0x%X" % o for o in sorted(r.pop("ros")))
    return list(rows.values())


def site_rows(sites):
    rows = {}
    for s in sites:
        key = "%s|%s|%s|%s|%s|%s|%s" % (s["check"], s["form"], s["file"], s["fn"], s["base"], s["access"], s["stride"])
        r = rows.get(key)
        if r is None:
            rows[key] = dict(s, key=key, msg=s["why"], count=1)
        else:
            r["count"] += 1
            if RANKORDER[s["rank"]] < RANKORDER[r["rank"]]:
                r["rank"], r["msg"] = s["rank"], s["why"]
    return list(rows.values())


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("ptrwalk_triage: every entry needs a `why`: %r" % (r,))
    return out


def main():
    checks = set((opt("--check") or "A,B,C").split(","))
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--check", "--scope"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = source_files([], data=True)         # the view evidence is tree-wide: --only narrows the report, not the scan
    if opt("--scope"):
        files = [f for f in files if opt("--scope") in f]
    files += [f for f in explicit if f not in files and Path(f).exists()]
    results = list(scan(files, per_file, label="files", cache=True))
    sites = [s for r in results for s in r["sites"]]
    views = [v for r in results for v in r["views"]]
    uses = [u for r in results for u in r["uses"]]
    errors = sum(r["errors"] for r in results)
    rows = [r for r in site_rows(sites) if r["check"] in checks]
    if "C" in checks:
        rows += view_rows(views, uses)
    only = opt("--only")
    if explicit:
        rows = [r for r in rows if r["file"] in explicit]
    elif only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "ptrwalk_triage.json"))
    for r in rows:
        r["msg"] = re.sub(r"\((?:unnamed|anonymous) [a-z]+ at [^)]*\)", "(anonymous)", r["msg"])
        for t in triage:
            if t["file"] == r["file"] and t.get("fn", r["fn"]) == r["fn"] and t.get("check", r["check"]) == r["check"] \
                    and t.get("form", r["form"]) == r["form"] and (not t.get("base") or t["base"] == r["base"]) \
                    and r["rank"] in ("proved", "likely"):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %s %-9s %s:%d %s: %s%s" % (r["rank"], r["check"], r["form"], r["file"], r["line"], r["fn"],
                                                    r["msg"], " (x%d)" % r["count"] if r.get("count", 1) > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")))
    bycheck = collections.Counter((r["check"], r["form"], r["rank"]) for r in rows)
    print("; ".join("%s/%s: %s" % (c, f, " ".join("%s %d" % (k, n) for k in ("proved", "likely", "triaged", "coincidence")
                                                  for n in [bycheck.get((c, f, k), 0)]))
                    for (c, f) in sorted({(c, f) for (c, f, _) in bycheck})))
    print("files %d, libclang error diagnostics %d, access sites %d, views %d" % (len(files), errors, len(sites), len(views)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows},
                                                  indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# ptrwalk_audit (tools/portable/ptrwalk_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | check | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s/%s | %s |" % (r["file"], r["line"], r["fn"], r["check"], r["form"], r["msg"])
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
