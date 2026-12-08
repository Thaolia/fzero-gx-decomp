#!/usr/bin/env python3
"""A callback writes a slot narrower than the one its reader reads (the M-131 class, r670).

M-131 (story movie, no frame reaches movie.c): `fn_12_2B25C(module, data)` clears `*(uptr *)data`, asks `fn_12_2F210(module, 6, 11, data, 0)`
for the next displayable frame and tests `*(uptr *)data`. `fn_12_2F210` is a dispatcher: `callbacks[arg2](arg0, arg3, arg4, 0)`, the
callback of the transport interface `arg1` receives the ADDRESS of the slot as an integer (`uptr`). On the console the callback stores the
frame address in a 4-byte word; if the host callback keeps writing a `u32` / `int` there, the upper half of the 8-byte slot keeps the
zero the caller stored and the pointer is truncated, or stays zero. Nothing flags it: the store is typed (`*(u32 *)slot = ...`), the
read is typed (`*(uptr *)data`), the two are in different functions that meet only through a function pointer, and the slot travels as an
integer argument, so lp64_audit.py / trunc_audit.py / ptrwalk_audit.py see no pointer converted to an integer and no view of one object.

One libclang pass per file (aarch64 host parse: `#ifdef __MWERKS__` branches are not seen), the scan of cbslot_scan.py:
  writers   a store `*(T *)P = v` / `((T *)P)[i] = v` through a parameter P (or a local alias of it): the width of T, and whether v is a
            pointer (a cast of a pointer, `&x`; an FZGX_MMU_HANDLE / FZGX_MMU_ADDR value is a 32-bit console address by design and does not
            count as a pointer);
  readers   the caller's own reads and writes through the same slot (`*(uptr *)data`) or the size of the object `(uptr)&obj` passes;
  flow      a parameter handed on to another call (`fn_12_2F210`'s `arg3` into `callbacks[arg2](.., arg3, ..)`), through direct calls
            (depth 3) and through an INDIRECT call, which resolves to the functions whose address is taken anywhere in the tree (a
            function named outside a call position, a table entry), that take as many parameters of the same register classes and write
            the slot narrow.

  S-direct    the callee (direct call, or reached through direct calls) writes the slot narrower than the caller reads it.
              proved when the stored value is a pointer, likely when it is not (a number zero-extends, but a handle does not).
  S-indirect  the same through an indirect call: the writers are the address-taken functions of the same shape (a candidate set, not a
              resolution: the table that selects the callee is data). likely, one row per caller, the writers listed (at most 4).
  S-wide      the caller passes `&obj` of a 4-byte object and the callee stores 8 bytes through it (stack_audit S-write sees the known
              callee; this one sees it through the dispatcher): proved.
  W-narrow    an address-taken function stores a pointer through a 4-byte lvalue of an integer or `void *` parameter: a callback that
              writes a pointer into a `u32 *` slot whatever the reader is. likely.

`triaged` = a row of tools/portable/cbslot_triage.json ([{file, fn?, check?, callee?, why}], `why` mandatory). Keys are stable
(`check|file|fn|detail`, no line numbers).

  python3 tools/portable/cbslot_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--check S-direct,S-indirect,S-wide,W-narrow]
        [--all] [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache]

The witness chain of M-131 (`fn_12_2B25C` -> `fn_12_2F210` -> a callback of interface 6, command 11) is reported as S-indirect when a
callback of the dispatcher's shape writes the slot narrow; at HEAD no such callback exists in the tree (see docs/PORTABLE_BUG_CLASSES.md class 43).
Not handled: a slot carried in a record member (`obj->slot`), a callee whose table lives in data and takes the slot through another register
position, a writer that stores through a local the parameter was copied to by a call, sizes decided at run time. Exit status 0 (rows are a report).
"""
import collections
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


import _clang as C  # noqa: E402
from _clang import scan, source_files  # noqa: E402
from cbslot_scan import per_file  # noqa: E402

RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
REGS = {"ptr", "i1", "i2", "i4", "i8"}
DEPTH = 3
MAXLIST = 4


def gen(cls):
    """Register class of a parameter for shape matching: any integer or pointer is `g`, a float is `f`."""
    return "f" if cls == "f" else "g"


class Index:
    def __init__(self, results):
        self.funcs = collections.defaultdict(list)   # name -> [info]
        self.addr = set()
        for r in results:
            for f in r["funcs"]:
                self.funcs[f["name"]].append(f)
            self.addr.update(r["addr"])
        self.by_shape = collections.defaultdict(list)
        for name, infos in self.funcs.items():
            for f in infos:
                if name in self.addr:
                    self.by_shape[tuple(gen(p["cls"]) for p in f["params"])].append(f)

    def get(self, name, near=None):
        """The definition of `name`: the one in the caller's own file when there is one (a static helper of the same name in another TU, or a
        regional fragment that redefines it, must not stand for it), else the first of the tree."""
        infos = self.funcs.get(name)
        if not infos:
            return None
        return next((f for f in infos if f["file"] == near), infos[0])

    def writers(self, f, j, depth=DEPTH, seen=None):
        """[(info, width, ptrval, handle, via)]: the stores through parameter j of `f`, followed through the calls that hand j on."""
        seen = seen or set()
        key = (f["file"], f["name"], j)
        if key in seen:
            return []
        seen = seen | {key}
        out = [(f, s["w"], s["ptrval"], s["handle"], "") for s in f["stores"] if s.get("p") == j]
        if depth <= 0:
            return out
        for c in f["calls"]:
            for a in c["args"]:
                if a["kind"] != "p" or a["p"] != j:
                    continue
                if c["callee"]:
                    g = self.get(c["callee"], f["file"])
                    if g is not None and a["k"] < len(g["params"]):
                        out += [(w[0], w[1], w[2], w[3], (w[4] + " > " if w[4] else "") + c["callee"]) for w in self.writers(g, a["k"], depth - 1, seen)]
                else:
                    shape = tuple(gen(x) for x in c["shape"])
                    for g in self.by_shape.get(shape, []):
                        if a["k"] < len(g["params"]) and g["name"] != f["name"]:
                            out += [(w[0], w[1], w[2], w[3], (w[4] + " > " if w[4] else "") + "indirect") for w in self.writers(g, a["k"], depth - 1, seen)]
        return out


def readers_of(f, a):
    """Widths the function reads or writes through the slot of argument `a`, and the slot object's own width for `&obj`."""
    if a["kind"] == "a":
        # `&obj`: its own width, as a slot only when the object holds an address (`uptr x; f((uptr)&x)`) or is the 4-byte object an 8-byte
        # store overruns (S-wide)
        return {a["w"]} if a["w"] and (a.get("pk") or a["w"] == 4) else set()
    # only pointer-typed accesses (`*(uptr *)data`, `*(void **)data`) make a slot: a u64 or f64 buffer is another class
    if a["kind"] == "p":
        ws = {x["w"] for x in f["loads"] + f["stores"] if x.get("p") == a["p"] and x.get("pk")}
    else:
        ws = {x["w"] for x in f["loads"] + f["stores"] if x.get("v") == a["v"] and x.get("pk")}
        if not ws and a.get("w"):
            ws = {a["w"]}
    return ws


def rows_of(idx, checks):
    rows = {}

    def add(check, rank, f, line, detail, msg):
        key = "%s|%s|%s|%s" % (check, f["file"], f["name"], detail)
        if key not in rows or RANKORDER[rank] < RANKORDER[rows[key]["rank"]]:
            rows[key] = dict(check=check, rank=rank, file=f["file"], line=line, fn=f["name"], key=key, msg=msg, detail=detail)

    for infos in idx.funcs.values():
        for f in infos:
            if "W-narrow" in checks and f["name"] in idx.addr:
                for s in f["stores"]:
                    if s.get("p") is not None and s["w"] == 4 and s["ptrval"] and not s["handle"]:
                        p = f["params"][s["p"]]
                        if p["cls"] in ("ptr", "i4", "i8"):
                            add("W-narrow", "likely", f, s["line"], "arg%d %s" % (s["p"], p["name"]),
                                "address-taken `%s` stores a pointer through a 4-byte lvalue of its parameter `%s` (slot width 4 on LP64, a pointer is 8)"
                                % (f["name"], p["name"]))
            for c in f["calls"]:
                for a in c["args"]:
                    rd = readers_of(f, a)
                    if not rd:
                        continue
                    wide = max(rd)
                    if wide != 8 and not (a["kind"] == "a" and a["w"] == 4):
                        continue    # a slot is a pointer-width word (8 on LP64); byte or word buffers filled by a callee are another class
                    if c["callee"]:
                        g = idx.get(c["callee"], f["file"])
                        if g is None or a["k"] >= len(g["params"]):
                            continue
                        ws = idx.writers(g, a["k"])
                        direct = True
                    else:
                        ws = []
                        for g in idx.by_shape.get(tuple(gen(x) for x in c["shape"]), []):
                            if a["k"] < len(g["params"]) and g["name"] != f["name"]:
                                ws += idx.writers(g, a["k"])
                        direct = False
                    ws = [w for w in ws if w[0]["name"] != f["name"]]
                    target = c["callee"] or "indirect/%d" % c["nargs"]
                    # a callee that sits behind a dispatcher: the chain is the one the direct callee's own indirect call adds
                    via_ind = [w for w in ws if "indirect" in w[4]]
                    narrower = [w for w in ws if w[1] == 4 and wide == 8]
                    if "S-direct" in checks and narrower and not via_ind and direct:
                        rank = "proved" if any(w[2] and not w[3] for w in narrower) else "likely"
                        wn = sorted({w[0]["name"] for w in narrower})
                        add("S-direct", rank, f, c["line"], "%s#%d %s" % (target, a["k"], a.get("v") or "arg%s" % a.get("p", "")),
                            "`%s` reads the slot `%s` it passes to `%s` argument %d with width %d; %s write(s) it with width %d%s"
                            % (f["name"], a.get("v") or "arg%s" % a.get("p", ""), target, a["k"], wide, ", ".join(wn[:MAXLIST]),
                               min(w[1] for w in narrower), " (a pointer value)" if rank == "proved" else ""))
                    if "S-indirect" in checks and narrower and (via_ind or not direct):
                        cand = sorted({w[0]["name"] for w in (narrower if not direct else via_ind) if w[1] < wide and w[2] and not w[3]})
                        if cand:
                            add("S-indirect", "likely", f, c["line"], "%s#%d %s" % (target, a["k"], a.get("v") or "arg%s" % a.get("p", "")),
                                "`%s` reads the slot `%s` it passes to `%s` argument %d with width %d; the callbacks of that shape that write it "
                                "narrower: %s%s" % (f["name"], a.get("v") or "arg%s" % a.get("p", ""), target, a["k"], wide,
                                                    ", ".join(cand[:MAXLIST]), " ..." if len(cand) > MAXLIST else ""))
                    if "S-wide" in checks and a["kind"] == "a" and a["w"] and not via_ind:
                        wider = [w for w in ws if w[1] > a["w"]]
                        if wider:
                            add("S-wide", "proved", f, c["line"], "%s#%d &%s" % (target, a["k"], a["v"]),
                                "`%s` passes `&%s` (%d bytes) to `%s` argument %d, which stores %d bytes through it (%s)"
                                % (f["name"], a["v"], a["w"], target, a["k"], max(w[1] for w in wider), wider[0][0]["name"]))
    return sorted(rows.values(), key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["line"]))


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("cbslot_triage: every entry needs a `why`: %r" % (r,))
    return out


def main():
    checks = set((opt("--check") or "S-direct,S-indirect,S-wide,W-narrow").split(","))
    valued = {"--only", "--jobs", "--json", "--md", "--triage", "--check", "--scope"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = source_files([], data=True)         # the flow evidence is tree-wide: --only narrows the report, not the scan
    if opt("--scope"):
        files = [f for f in files if opt("--scope") in f]
    files += [f for f in explicit if f not in files and Path(f).exists()]
    results = list(scan(files, per_file, label="files", cache=True))
    errors = sum(r["errors"] for r in results)
    idx = Index(results)
    rows = rows_of(idx, checks)
    only = opt("--only")
    if explicit:
        rows = [r for r in rows if r["file"] in explicit]
    elif only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "cbslot_triage.json"))
    for r in rows:
        r["msg"] = re.sub(r"\((?:unnamed|anonymous) [a-z]+ at [^)]*\)", "(anonymous)", r["msg"])
        for t in triage:
            if t["file"] == r["file"] and t.get("fn", r["fn"]) == r["fn"] and t.get("check", r["check"]) == r["check"] \
                    and t.get("callee", "") in r["detail"] and r["rank"] in ("proved", "likely"):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    counts = collections.Counter(r["rank"] for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-10s %s:%d %s: %s" % (r["rank"], r["check"], r["file"], r["line"], r["fn"], r["msg"]))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")))
    bycheck = collections.Counter((r["check"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, n) for k in ("proved", "likely", "triaged") for n in [bycheck.get((c, k), 0)]))
                    for c in sorted({c for c, _ in bycheck})))
    print("files %d, libclang error diagnostics %d, functions %d, address-taken %d" % (len(files), errors, sum(len(v) for v in idx.funcs.values()), len(idx.addr)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# cbslot_audit (tools/portable/cbslot_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | check | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["check"], r["msg"].replace("|", "\\|")) for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
