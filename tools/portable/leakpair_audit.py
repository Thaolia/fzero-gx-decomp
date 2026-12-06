#!/usr/bin/env python3
"""Acquire/release pairs of the module lifecycles: what `_prolog` takes, `_epilog` must give back (r500; M-105, M-124, M-127).

Every menu/mode/screen is a REL module that the game loads, runs and drops: `_prolog` builds its task pools and buffers on heap 1,
`_epilog` is supposed to give them back. Retail leaks some of them (the heap is re-created between big modes: fn_1_451C), and the port
makes each leak bigger (a pointer is 8 bytes, a task pool 0x2968 bytes instead of 0x173C) or adds leaks of its own (a free that sits on
the retail side of an `#if`, a host copy nobody releases). `heapbudget_audit.py` sums one function's constant allocations against one
heap and lists the blocks nobody frees (R-nofree, tree-wide, by member name); this audit follows the LIFECYCLE and every kind of
resource, so that the growth per module entry is known before the port logs it (`mem:` lines of the port: compare with `--list`).

How it works. Every C unit of GFZE01 is parsed twice with libclang (aarch64 = host, powerpc-none-eabi = retail layout, the flags of
heapbudget_audit.py; `#if FZGX_RETAIL_LAYOUT` follows pointer width) and each parse is analysed on its own; a row that exists on the
host parse only is a port defect, a row on both is retail's own leak with the host's sizes next to retail's.
  resources   acquire / release pairs of a table (FAMILIES): heap blocks (`fn_1_45D0`/`fn_1_4630`/`fn_80009830`/`fn_80008E34` and the
              wrappers `heapbudget_audit.discover` finds, released by `fn_1_46B4`/`fn_1_4730`/...), task pools (`fn_1_3CF0(pool, n)` torn down
              by `fn_1_435C(pool); fn_1_41A8()`), bitmap banks (`fn_1_47F74`/`fn_1_48004`, `fn_1_48140`/`fn_1_481E8`/`fn_1_4811C`, by constant
              index), message models (`fn_1_411A4`/`fn_1_412A0`), file queue entries (`fn_1_465D0`/`fn_1_46DC4`: counted, the keys are paths),
              created heaps (`fn_80008F88`...`fn_80009064`), DVD/CARD handles, OS threads. Wrappers are derived: a function that releases
              its parameter is a release, a function that returns an acquired block is an acquire (three rounds).
  keys        the object an acquire stores into and a release names: a global (`g:lbl_3_bss_2084C`, the per-function copies
              `_prolog__fzgx_obj_...`, `...__fzgx_offset_4` and `...__fzgx_owner` of the same retail object normalised to `lbl_3_bss_C+4`), a
              member chain (`g:lbl_3_bss_A23EC.unk_4`, `m:Record.field` through a pointer), `[]` for an element; a local or a parameter is
              followed through the assignments of its function (`G = l`, `l = G`) and reaches the same keys.
  lifecycle   per module (src/rel/<module>/) with `_prolog` and `_epilog`: init closure = `_prolog` and what it calls in the module (direct
              calls); exit closure = `_epilog` likewise; callback closure = the exit closure plus every function whose address is taken in the
              init or exit closure (`fn_1_3F8C(name, fn_x, ...)` task bodies run with mode 1 by `fn_1_41A8`, table slots).

Rows (HIGH / MED / LOW, `triaged` = listed in tools/portable/leakpair_triage.json with a `why` and the `rank` it was written for, `INFO` =
shown with --all):
  L-leak     (a) an acquire of the init closure no release of the exit closure names. Detail `family:key`.
               HIGH   the release exists in the retail parse and not on the host (a free under `#if FZGX_RETAIL_LAYOUT`) or the acquire is
                      host-only (a port copy) and nothing releases it: a leak retail does not have
               MED    both parses leak and the host block is bigger than the retail one (size from a `sizeof`/`TASK_POOL_SIZE` of a record that
                      holds pointers: the host leak per entry is bigger than retail's), or the resource is a handle (DVD, CARD, thread,
                      created heap) never released
               LOW    both parses leak the same size / an unknown size / an index resource; or released only outside the exit closure
                      (the function is named: a mode switch, a callback table: a person checks)
  L-free     (c) a release of the exit closure whose object no acquire of the module reaches: LOW (acquired elsewhere in the tree: named),
               MED when nothing in the tree acquires it (a block that came from a loader/another module, or a free of memory never taken)
  L-orphan   an acquire outside every init closure (a game mode of main_rel, a screen's callback) whose object nothing in the tree releases
               (the tree-wide R-nofree of heapbudget with the sizes of both parses and the families above): LOW, MED like L-leak when host > retail
  L-size     INFO: a block the module gives back whose host size is bigger than retail's (the full list of widened allocations is
               `heapbudget_audit.py --list`)
  L-budget   per module: the constant bytes the init closure leaks (retail / host, number of blocks, blocks of unknown size): MED when the
               host leaks 0x4000 bytes or more and at least 25 % more than retail, LOW otherwise (INFO when nothing leaks)
  (b) The sizes of both parses are in every L-leak/L-orphan message (`size retail 0x173C host 0x2968 (TASK_POOL_SIZE(0x80))`); a block
      whose host size is bigger is what ranks an unpaired row MED instead of LOW.
Triage entries: {file (a glob), fn (a glob or a list, default any), cls?, detail? (a substring or a list of them), rank, why}.
Keys are stable (`class|file|fn|detail`; no line numbers).

  python3 tools/portable/leakpair_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--list] [--regional] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--port DIR] [--no-scan-cache]

A FILE restricts the REPORT, not the parse: the whole module directory of the file is read. `--list` prints the per-module table
(init acquires, leaked blocks and bytes retail/host, releases of the exit closure) and the derived wrappers. --rev REV audits the tree of
a git revision (a scratch copy), `--regional` adds the PAL/JP fragment units.

Not handled (the limits, measured on the tree: see docs/PORTABLE_BUG_CLASSES.md): a pointer stored in a table of blocks (`entries[i]` of a
record walked in a loop: the key is the table, `[]`), a block handed to another module's function that stores it in a place the key names
differently (the keys of a local follow the assignments of ITS function only), release through a function-pointer table or a queued
callback (the registered functions are followed one level: `fn_1_3F8C`, a table slot assigned in the closure; a callback table filled in
data is not), a view struct with names that are not the offsets (`m:Type.field` pairs by record name, the global chain by field name), the
number of blocks acquired in a loop (counted once: `loop` in the message), heap choice (a block allocated on heap A and freed on heap B is
paired), the main_rel API (`fn_1_8CED0`/`fn_1_8D168`-style create/destroy pairs of objects are not families: their internals are
followed only when the closure reaches them inside the module), sizes the port decides at run time, and whether the module is entered
more than once between two re-creations of heap 1 (the number of entries is the port's `mem:` log).
"""
import collections
import fnmatch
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
    if not rev or os.environ.get("LEAKPAIR_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="leakpair_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, LEAKPAIR_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "leakpair_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import multiprocessing  # noqa: E402

import _clang as C  # noqa: E402
import heapbudget_audit as HB  # noqa: E402
from _clang import K, ci  # noqa: E402

ROOT = C.ROOT
ROOT_S = str(ROOT) + "/"
sys.setrecursionlimit(20000)

RANK = {"HIGH": 0, "MED": 1, "LOW": 2, "triaged": 3, "INFO": 4}
SEV = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info", "INFO": "info"}

# role -> callee -> spec. A heap block is stored by the call that takes it (key = the lvalue it flows into) and named by the call that
# gives it back (key = argument `idx`); index families are named by their constant argument (`const`); `count` families by the number of
# calls (their keys are strings the audit cannot compare).
FAMILIES = {
    "heap":   dict(what="heap block"),
    "pool":   dict(what="task pool"),
    "bitmap": dict(what="bitmap bank"),
    "model":  dict(what="message model"),
    "file":   dict(what="file queue entry"),
    "heapobj": dict(what="created heap"),
    "dvd":    dict(what="DVD handle"),
    "card":   dict(what="CARD handle"),
    "thread": dict(what="OS thread"),
}
SEED_ACQ = {
    "fn_1_3CF0": dict(fam="pool", key=("arg", 0)),
    "fn_1_47F74": dict(fam="bitmap", key=("const", 0)),
    "fn_1_48004": dict(fam="bitmap", key=("const", 0)),
    "fn_1_411A4": dict(fam="model", key=("const", 0)),
    "fn_1_465D0": dict(fam="file", key=("count",)),
    "fn_80008F60": dict(fam="heapobj", key=("lhs",)),
    "fn_80008F88": dict(fam="heapobj", key=("lhs",)),
    "fn_80008FB0": dict(fam="heapobj", key=("lhs",)),
    "DVDOpen": dict(fam="dvd", key=("arg", 1)),
    "CARDOpen": dict(fam="card", key=("arg", 2)),
    "OSCreateThread": dict(fam="thread", key=("arg", 0)),
}
SEED_REL = {
    "fn_1_41A8": dict(fam="pool", key=("select",)),
    "fn_1_48140": dict(fam="bitmap", key=("const", 0)),
    "fn_1_481E8": dict(fam="bitmap", key=("const", 0)),
    "fn_1_4811C": dict(fam="bitmap", key=("const", 0)),
    "fn_1_412A0": dict(fam="model", key=("const", 0)),
    "fn_1_46DC4": dict(fam="file", key=("count",)),
    "fn_80009064": dict(fam="heapobj", key=("arg", 0)),
    "DVDClose": dict(fam="dvd", key=("arg", 0)),
    "CARDClose": dict(fam="card", key=("arg", 0)),
    "OSCancelThread": dict(fam="thread", key=("arg", 0)),
    "OSJoinThread": dict(fam="thread", key=("arg", 0)),
}
SET_CURRENT = HB.SET_CURRENT        # OSSetCurrentHeap: what follows allocates on another heap until the saved one is set back
SELECT_POOL = "fn_1_435C"           # fn_1_435C(pool) makes `pool` the current task pool of the next fn_1_41A8()
MAXARGS = 6
MAXCALLS = 600


def canon_key(k):
    """`g:lbl_8_bss_0.unk_234` is the object `g:lbl_8_bss_234` (a view of the TU's first object at a retail offset); `g:X.unk_0` is `g:X`"""
    m = re.match(r"^g:(lbl_\w+?_)([0-9A-F]+)\.unk_([0-9A-F]+)(.*)$", k)
    if m:
        return "g:%s%X%s" % (m.group(1), int(m.group(2), 16) + int(m.group(3), 16), m.group(4))
    m = re.match(r"^(g:\w+)\.unk_0(.*)$", k)
    return m.group(1) + m.group(2) if m else k


def norm_g(name):
    """the retail object of a per-function copy, an offset alias or an owner alias of a global"""
    m = re.match(r"^(?:.+?__)?(?:fzgx_obj_|fzgx_pool_)?(lbl_\w+?)(?:__fzgx_offset_([0-9A-Fa-f]+))?(?:__fzgx_owner)?$", name)
    if m and (m.group(2) or "__" in name or name.endswith("__fzgx_owner")):
        return m.group(1) + ("+" + m.group(2) if m.group(2) and m.group(2) != "0" else "")
    return name


# --------------------------------------------------------------------------- extraction


class Ex:
    def __init__(self, tu, path, name, alloc):
        self.tu, self.path, self.name, self.alloc = tu, path, name, alloc
        self.funcs = {}
        self.f = None

    def run(self):
        for c in self.tu.cursor.get_children():
            if c.kind == K.FUNCTION_DECL and c.is_definition() and c.location.file is not None and c.location.file.name == self.path:
                self.func(c)

    def func(self, c):
        s, e = c.extent.start, c.extent.end
        self.f = dict(params=[a.spelling for a in c.get_arguments()], first=s.line, last=e.line, calls=[], fnrefs=[], al=[], rets=[],
                      ncalls=0)
        self.callee_at = set()
        self.funcs[c.spelling] = self.f
        self.walk(c, False, ())

    # --- keys
    def is_local(self, d):
        return d.kind == K.PARM_DECL or (d.semantic_parent is not None and d.semantic_parent.kind == K.FUNCTION_DECL)

    def rectype(self, base):
        try:
            t = base.type.get_canonical()
            if t.kind == ci.TypeKind.POINTER:
                t = t.get_pointee().get_canonical()
            return t.get_declaration().spelling or None
        except Exception:   # noqa: BLE001
            return None

    def keys(self, e, depth=0):
        e = HB.unwrap(e)
        if e is None or depth > 12:
            return []
        k = e.kind
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None or d.kind not in (K.PARM_DECL, K.VAR_DECL):
                return []
            return ["l:" + e.spelling] if self.is_local(d) else ["g:" + norm_g(e.spelling)]
        if k == K.MEMBER_REF_EXPR:
            ks = HB.kids(e)
            if not ks:
                return []
            bk = self.keys(ks[0], depth + 1)
            out = [b + "." + e.spelling for b in bk[:3]]
            tn = self.rectype(ks[0])
            if tn:
                out.append("m:%s.%s" % (tn, e.spelling))
            return out
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = HB.kids(e)
            return [b + "[]" for b in self.keys(ks[0], depth + 1)] if ks else []
        if k == K.UNARY_OPERATOR:
            ks = HB.kids(e)
            if not ks:
                return []
            try:
                tok = next(iter(e.get_tokens())).spelling
            except StopIteration:
                tok = ""
            inner = self.keys(ks[0], depth + 1)
            if tok == "*":
                sub = HB.unwrap(ks[0])
                if sub is not None and sub.kind == K.UNARY_OPERATOR:
                    try:
                        if next(iter(sub.get_tokens())).spelling == "&":
                            return inner
                    except StopIteration:
                        pass
                if sub is not None and sub.kind == K.BINARY_OPERATOR:   # `*(T *)(owner + 0x8)`: the field, not an element
                    return inner
                return [b + "[]" for b in inner]
            return inner
        if k == K.BINARY_OPERATOR and HB.op_of(e) in ("Add", "Sub"):
            ks = HB.kids(e)
            return (self.keys(ks[0], depth + 1) or self.keys(ks[-1], depth + 1)) if ks else []
        return []

    # --- walk
    def walk(self, n, loop, lhs):
        k = n.kind
        if k == K.CALL_EXPR:
            self.call(n, loop, lhs)
            for c in n.get_children():
                self.walk(c, loop, ())
            return
        if k == K.DECL_REF_EXPR:
            d = n.referenced
            if d is not None and d.kind == K.FUNCTION_DECL and (n.location.line, n.location.column) not in self.callee_at:
                self.f["fnrefs"].append(n.spelling)
            return
        if k in (K.WHILE_STMT, K.FOR_STMT, K.DO_STMT):
            loop = True
        if k == K.RETURN_STMT:
            ks = HB.kids(n)
            if ks:
                self.f["rets"].extend(self.keys(ks[0]))
                for c in n.get_children():
                    self.walk(c, loop, ("ret:",))
                return
        if k == K.BINARY_OPERATOR and HB.op_of(n) == "Assign":
            ks = HB.kids(n)
            if len(ks) == 2:
                lk = self.keys(ks[0])
                rk = self.keys(ks[1])
                if lk and rk:
                    self.f["al"].append((lk, rk))
                self.walk(ks[0], loop, ())
                self.walk(ks[1], loop, tuple(lk))
                return
        elif k == K.VAR_DECL:
            lk = ["l:" + n.spelling]
            for c in n.get_children():
                if c.kind not in (K.TYPE_REF, K.PARM_DECL):
                    rk = self.keys(c)
                    if rk and c.kind not in (K.INIT_LIST_EXPR,):
                        self.f["al"].append((lk, rk))
                self.walk(c, loop, tuple(lk))
            return
        keep = lhs if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) else ()
        for c in n.get_children():
            self.walk(c, loop, keep)

    def call(self, n, loop, lhs):
        callee = n.spelling
        if not callee:
            return
        ch = list(n.get_children())
        if ch:
            self.callee_at.add((ch[0].location.line, ch[0].location.column))
            for d in ch[0].walk_preorder():
                if d.kind == K.DECL_REF_EXPR:
                    self.callee_at.add((d.location.line, d.location.column))
        args = list(n.get_arguments())
        f = self.f
        f["ncalls"] += 1
        if len(f["calls"]) >= MAXCALLS:
            return
        stext = ""
        if callee in self.alloc and args:
            hi, sidx = self.alloc[callee]
            if len(args) > max((hi or 0,) + sidx):
                stext = HB.text(args[sidx[0]], 70)
        f["calls"].append(dict(callee=callee, line=n.location.line, col=n.location.column, loop=loop, lhs=list(lhs),
                               ak=[self.keys(a) for a in args[:MAXARGS]], ac=[HB.const_of(HB.unwrap(a)) for a in args[:MAXARGS]],
                               stext=stext))


def per_file(job):
    path, name, argsa, argsp, alloc = job
    idx = ci.Index.create()
    res = {"path": name}
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = Ex(tu, path, name, alloc)
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e)}
        res[abi] = ex.funcs
    return res


per_file = C.job_cached(per_file)


# --------------------------------------------------------------------------- evaluation


def region_note(o):
    return "; on the heap `%s` set by fn_80008E84 (not heap 1: the heap's owner decides when it is dropped)" % o["region"] if o.get("region") else ""


def fmt(n):
    return "-" if n is None else "0x%X" % n


_MOD = {}


def module_of(file):
    if file not in _MOD:
        m = re.match(r"^src/rel/([^/]+)/", file)
        _MOD[file] = m.group(1) if m else None
    return _MOD[file]


def key_roots(ks):
    return [k for k in ks if k[0] in "gm"]


class Analysis:
    """One parse (host or retail): functions, derived wrappers, operations, closures."""

    def __init__(self, results, abi, alloc, free):
        self.abi = abi
        self.fun = {}                           # fid (file, fn) -> finfo
        self.byname = collections.defaultdict(list)
        for r in results:
            for fn, fi in r.get(abi, {}).items():
                fid = (r["path"], fn)
                self.fun[fid] = fi
                self.byname[fn].append(fid)
        self.alloc = {k: dict(fam="heap", key=("lhs",), heap=v[0], size=v[1]) for k, v in alloc.items()}
        self.acq = dict(SEED_ACQ, **self.alloc)
        self.rel = dict(SEED_REL, **{k: dict(fam="heap", key=("arg", v)) for k, v in free.items()})
        self.derived = {}                       # name -> ("acq"|"rel", spec)
        self.aliases = {fid: self.alias_map(fi) for fid, fi in self.fun.items()}
        self.derive()
        self.ops = self.collect()

    # --- aliases: local -> the global-ish keys it was assigned from / stored into (flow-insensitive, three rounds)
    def alias_map(self, fi):
        al = collections.defaultdict(set)
        for lk, rk in fi["al"]:
            for a in lk:
                if a.startswith("l:") and "." not in a and "[]" not in a:
                    al[a].update(rk)
            for b in rk:
                if b.startswith("l:") and "." not in b and "[]" not in b:
                    al[b].update(lk)
        for _ in range(3):
            for a, s in list(al.items()):
                for b in list(s):
                    if b in al and b != a:
                        s |= al[b]
        return al

    def expand(self, fid, ks):
        al = self.aliases.get(fid, {})
        out = set(ks)
        for k in ks:
            m = re.match(r"^(l:[^.\[\]]+)(.*)$", k)
            if m and m.group(1) in al:
                for g in al[m.group(1)]:
                    if g != m.group(1) and not g.startswith("l:"):
                        out.add(g + m.group(2))
        return {canon_key(k) for k in out}

    # --- derived wrappers
    def derive(self):
        for _ in range(3):
            new = {}
            for fid, fi in self.fun.items():
                fn = fid[1]
                if fn in self.acq or fn in self.rel or fn in new or fn.startswith("_") or fid[1] in ("_prolog", "_epilog"):
                    continue
                rets = set(fi["rets"])
                for c in fi["calls"]:
                    sp = self.rel.get(c["callee"])
                    if sp and sp["key"][0] == "arg" and len(c["ak"]) > sp["key"][1]:
                        for k in c["ak"][sp["key"][1]]:
                            if k.startswith("l:") and "." not in k and "[]" not in k and k[2:] in fi["params"]:
                                new[fn] = ("rel", dict(fam=sp["fam"], key=("arg", fi["params"].index(k[2:])), via=c["callee"]))
                    sa = self.acq.get(c["callee"])
                    if sa and sa["key"][0] == "lhs" and sa["fam"] == "heap":
                        if "ret:" in c["lhs"] or any(x in rets for x in c["lhs"] if x.startswith("l:")):
                            new.setdefault(fn, ("acq", dict(fam=sa["fam"], key=("lhs",), via=c["callee"], size=None, heap=None)))
            if not new:
                break
            for fn, (role, sp) in new.items():
                (self.acq if role == "acq" else self.rel)[fn] = sp
                self.derived[fn] = (role, sp)

    # --- operations
    def collect(self):
        ops = []
        for fid, fi in self.fun.items():
            sel, cur, saved = [], [], set()
            for c in fi["calls"]:
                if c["callee"] == SELECT_POOL and c["ak"]:
                    sel.append(((c["line"], c["col"]), c["ak"][0]))
                if c["callee"] == SET_CURRENT and c["ak"]:
                    saved.update(c["lhs"])
                    cur.append(((c["line"], c["col"]), None if set(c["ak"][0]) & saved else (c["ak"][0] or ["?"])[0]))
            cur.sort()
            for c in fi["calls"]:
                for role, tab in (("acq", self.acq), ("rel", self.rel)):
                    sp = tab.get(c["callee"])
                    if not sp:
                        continue
                    kind = sp["key"][0]
                    keys, token = set(), None
                    if kind == "lhs":
                        keys = self.expand(fid, c["lhs"])
                    elif kind == "arg":
                        if len(c["ak"]) > sp["key"][1]:
                            keys = self.expand(fid, c["ak"][sp["key"][1]])
                    elif kind == "const":
                        v = c["ac"][sp["key"][1]] if len(c["ac"]) > sp["key"][1] else None
                        token = "#%s" % (v if v is not None else "?")
                        keys = {token}
                    elif kind == "select":
                        prev = [s for p, s in sel if p < (c["line"], c["col"])]
                        keys = self.expand(fid, prev[-1]) if prev else set()
                    size = None
                    if role == "acq" and sp["fam"] == "heap":
                        sidx = sp.get("size")
                        if sidx:
                            vals = [c["ac"][i] if len(c["ac"]) > i else None for i in sidx]
                            if all(v is not None for v in vals):
                                size = vals[0] if len(vals) == 1 else vals[0] * vals[1]
                    keys = {("l@%s#%s:%s" % (fid[0], fid[1], k[2:])) if k.startswith("l:") else k for k in keys}   # a local names one function only
                    reg = [r for p, r in cur if p < (c["line"], c["col"])]
                    ops.append(dict(fid=fid, fn=fid[1], file=fid[0], line=c["line"], col=c["col"], callee=c["callee"], role=role,
                                    fam=sp["fam"], keys=sorted(keys), size=size, stext=c["stext"], loop=c["loop"], via=sp.get("via"),
                                    ret="ret:" in c["lhs"], region=reg[-1] if reg else None, count=kind == "count"))
        return ops

    # --- graph
    def resolve(self, name, mod):
        c = self.byname.get(name)
        if not c:
            return None
        for fid in c:
            if module_of(fid[0]) == mod:
                return fid
        return None

    def closure(self, roots, callbacks):
        seen, stack = set(), list(roots)
        while stack:
            fid = stack.pop()
            if fid in seen:
                continue
            seen.add(fid)
            fi = self.fun[fid]
            mod = module_of(fid[0])
            names = [c["callee"] for c in fi["calls"]] + (fi["fnrefs"] if callbacks else [])
            for nm in names:
                t = self.resolve(nm, mod)
                if t and t not in seen:
                    stack.append(t)
        return seen


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in ("HIGH", "MED", "LOW"):
            raise SystemExit("leakpair_triage: every entry needs a `why` and the `rank` it was written for: %r" % (r,))
    return out


def evaluate(results, alloc, free):
    A = {abi: Analysis(results, abi, alloc, free) for abi in ("h", "r")}
    H, R = A["h"], A["r"]
    rows, table = [], {}

    def key_index(ops):
        idx = collections.defaultdict(list)
        for o in ops:
            for k in o["keys"]:
                idx[k].append(o)
        return idx

    def released(acq, rel_idx, rel_ops, an):
        """the release ops that name the acquire's object (same family)"""
        hit = []
        if acq["count"]:
            return [o for o in rel_ops if o["fam"] == acq["fam"]]
        for k in acq["keys"]:
            for o in rel_idx.get(k, ()):
                if o["fam"] == acq["fam"] and o not in hit and True:
                    hit.append(o)
        return hit

    def mods():
        out = set()
        for fid in H.fun:
            m = module_of(fid[0])
            if m:
                out.add(m)
        return sorted(out)

    tree_rel = {abi: key_index([o for o in A[abi].ops if o["role"] == "rel"]) for abi in A}
    tree_acq = {abi: key_index([o for o in A[abi].ops if o["role"] == "acq"]) for abi in A}
    tree_ops = {abi: [o for o in A[abi].ops if o["role"] == "rel"] for abi in A}
    # an acquire whose result only lives in a local and leaves by `return` / a call argument is not a leak of its function
    reported = {}

    def acq_status(an, o, scopes):
        """('paired' | 'cb' | 'other' | 'tree' | 'none' | 'transfer' | 'local', releases); scopes = [(name, index, ops)] widest last"""
        if o["ret"] or o["via"] and o["fn"] in an.derived:
            return "transfer", []
        if not o["count"] and not any(k[0] in "gm#" for k in o["keys"]):
            # lives in a local only (or nowhere the audit can name)
            lk = [k for k in o["keys"] if k.startswith("l@")]
            loc_rel = [r for r in scopes[2][2] if r["fid"] == o["fid"] and set(r["keys"]) & set(lk)]
            return ("paired" if loc_rel else "local"), loc_rel
        for name, idx, ops in scopes:
            h = released(o, idx, ops, an)
            if h:
                return name, h
        return "none", []

    modrows = {}
    for mod in mods():
        fids = {fid for fid in H.fun if module_of(fid[0]) == mod}
        pro = [fid for fid in fids if fid[1] == "_prolog"]
        epi = [fid for fid in fids if fid[1] == "_epilog"]
        modrows[mod] = dict(pro=pro, epi=epi)
    leak = {}       # (abi, mod) -> list of (op, status, rels)
    infos = {}
    for mod, mr in modrows.items():
        if not mr["pro"] or not mr["epi"] or mod == "main_rel":
            continue
        for abi, an in A.items():
            pro = [f for f in mr["pro"] if f in an.fun]
            epi = [f for f in mr["epi"] if f in an.fun]
            init = an.closure(pro, False)
            ex = an.closure(epi, False)
            cbf = an.closure(pro + epi, True)
            cb = an.closure(epi + [f for f in cbf if f not in ex], True) | ex
            mod_fids = {fid for fid in an.fun if module_of(fid[0]) == mod}
            rel_exit = [o for o in an.ops if o["role"] == "rel" and o["fid"] in ex]
            rel_cb = [o for o in an.ops if o["role"] == "rel" and o["fid"] in cb]
            rel_mod = [o for o in an.ops if o["role"] == "rel" and o["fid"] in mod_fids]
            acq_ops = [o for o in an.ops if o["role"] == "acq" and o["fid"] in init]
            res = []
            scopes = [("paired", key_index(rel_exit), rel_exit), ("cb", key_index(rel_cb), rel_cb), ("other", key_index(rel_mod), rel_mod),
                      ("tree", tree_rel[abi], tree_ops[abi])]
            for o in acq_ops:
                st, rels = acq_status(an, o, scopes)
                res.append((o, st, rels))
            leak[(abi, mod)] = res
            # releases of the exit closure no acquire reaches
            acq_mod = key_index([o for o in an.ops if o["role"] == "acq" and o["fid"] in mod_fids])
            acq_tree = tree_acq[abi]
            frees = []
            for r in rel_exit:
                if r["count"] or r["via"] and r["fn"] in an.derived:
                    continue
                gk = key_roots(r["keys"]) or [k for k in r["keys"] if k.startswith("#")]
                if not gk:
                    continue
                inm = [o for k in r["keys"] for o in acq_mod.get(k, ()) if o["fam"] == r["fam"]]
                if inm:
                    continue
                intree = [o for k in r["keys"] for o in acq_tree.get(k, ()) if o["fam"] == r["fam"]]
                frees.append((r, intree))
            infos[(abi, mod)] = dict(frees=frees, init=init, ex=ex, cb=cb, nrel=len(rel_exit), rel_exit=rel_exit)

    def add(cls, rank, o, detail, msg, **kw):
        key = "%s|%s|%s|%s" % (cls, o["file"], o["fn"], detail)
        if key in reported:
            reported[key]["count"] += 1
            return
        reported[key] = row = dict(cls=cls, rank=rank, sev=SEV[rank], file=o["file"], line=o["line"], fn=o["fn"], detail=detail, key=key, msg=msg,
                         count=1, **kw)
        rows.append(row)

    def dkey(o):
        g = sorted(k for k in o["keys"] if k[0] in "g#")
        m = sorted(k for k in o["keys"] if k[0] == "m")
        k = (g or m or sorted(o["keys"]) or ["?"])[0]
        return "%s:%s" % (o["fam"], re.sub(r"^[glm]:", "", k))

    # ---- L-leak / L-budget per module
    summary = {}
    for mod in sorted({m for (_a, m) in leak}):
        host, ret = leak[("h", mod)], leak[("r", mod)]
        if opt("--trace") == mod:
            for o, st, rels in host:
                print("trace %-8s %-10s %s:%d %s %s keys=%s size=%s -> %s" % (st, o["fam"], o["file"], o["line"], o["fn"], o["callee"],
                                                                           o["keys"], fmt(o["size"]), [(x["fn"], x["line"]) for x in rels]),
                      file=sys.stderr)
            for r in infos[("h", mod)]["rel_exit"]:
                print("trace release %-8s %s:%d %s %s keys=%s" % (r["fam"], r["file"], r["line"], r["fn"], r["callee"], r["keys"]),
                      file=sys.stderr)
        # pair the parses by call position (file, line, col, callee)
        rpos = {(o["file"], o["line"], o["col"], o["callee"]): (o, st, rels) for o, st, rels in ret}
        hpos = {(o["file"], o["line"], o["col"], o["callee"]): (o, st, rels) for o, st, rels in host}
        pools = {k for o, _s, _r in host if o["fam"] == "pool" for k in o["keys"]}
        leaked = []
        alt = collections.defaultdict(list)        # an `#if FZGX_RETAIL_LAYOUT ... #else ...` pair of one acquire is one acquire with two sizes
        for pos, v in rpos.items():
            if pos not in hpos:
                alt[(pos[0], v[0]["fn"], pos[3])].append(v)
        for pos, (o, st, rels) in hpos.items():
            r = rpos.get(pos) or (alt[(pos[0], o["fn"], pos[3])].pop(0) if alt.get((pos[0], o["fn"], pos[3])) else None)
            rs, rst = (r[0]["size"], r[1]) if r else (None, None)
            if st in ("paired", "cb") and rs is not None and o["size"] is not None and o["size"] > rs:
                add("L-size", "INFO", o, dkey(o), "%s `%s` of `%s` is given back, but its size differs: retail %s host %s%s (a block taken per module entry: "
                    "the free list of its heap sees the host size)" % (FAMILIES[o["fam"]]["what"], dkey(o).split(":", 1)[1], o["fn"], fmt(rs),
                                                                     fmt(o["size"]), " (%s)" % o["stext"] if o["stext"] else ""), mod=mod)
            if st in ("paired", "transfer"):
                continue
            if st == "local":
                continue
            if st == "cb":
                add("L-leak", "INFO", o, dkey(o), "%s released by a callback of the module (%s): not followed to a certain call" % (
                    dkey(o), ", ".join(sorted({x["fn"] for x in rels})[:3])))
                continue
            istask = o["fam"] == "heap" and bool(set(o["keys"]) & pools)
            what = FAMILIES[o["fam"]]["what"] + (" (the task pool block)" if istask else "")
            hs = o["size"]
            sz = "size retail %s host %s%s" % (fmt(rs), fmt(hs), " (%s)" % o["stext"] if o["stext"] else "")
            loop = ", in a loop" if o["loop"] else ""
            base = "%s `%s` of `%s`" % (what, dkey(o).split(":", 1)[1], o["fn"])
            host_only = r is None and o["fam"] == "heap"
            retail_gives = r is not None and rst in ("paired", "cb", "transfer") and st in ("none", "other", "tree")
            if (host_only and st == "none") or retail_gives:
                if host_only:
                    rk = "a host-only acquire (no retail counterpart)"
                else:
                    rk = "the retail parse releases it in the exit closure (%s)" % ", ".join(sorted({x["fn"] for x in r[2]})[:3])
                if st == "none":
                    gone = "is never given back on the host"
                else:
                    gone = "is released on the host only outside its exit closure (%s)" % ", ".join(sorted({x["fn"] for x in rels})[:3])
                add("L-leak", "HIGH", o, dkey(o), "%s taken by the init closure of `%s` %s: %s; %s%s" % (base, mod, gone, rk, sz, loop),
                    mod=mod, hbytes=hs, rbytes=rs)
                if o["fam"] == "heap":
                    leaked.append((o, rs, hs, "HIGH"))
                continue
            if st in ("other", "tree"):
                where = ", ".join(sorted({"%s (%s)" % (x["fn"], x["file"].split("/")[-1]) for x in rels})[:3])
                add("L-leak", "LOW", o, dkey(o), "%s taken by the init closure of `%s` is released only outside its exit closure: %s; %s%s%s" % (
                    base, mod, where, sz, loop, "; host-only acquire" if r is None else ""), mod=mod, hbytes=hs, rbytes=rs)
                continue
            # st == none: both parses leak
            grows = hs is not None and rs is not None and hs > rs
            handle = o["fam"] in ("dvd", "card", "thread", "heapobj")
            rank = "MED" if (grows or handle) and not o["region"] else "LOW"
            add("L-leak", rank, o, dkey(o), "%s taken by the init closure of `%s` is never given back (retail leaks it too); %s%s%s" % (
                base, mod, sz, loop, region_note(o)), mod=mod, hbytes=hs, rbytes=rs)
            if o["fam"] == "heap" and not o["region"]:
                leaked.append((o, rs, hs, rank))
        hb = sum(h or 0 for _o, _r, h, _k in leaked)
        rb = sum(r or 0 for _o, r, _h, _k in leaked)
        unk = sum(1 for _o, r, h, _k in leaked if h is None)
        facq = sum(1 for o, _s, _r in host)
        summary[mod] = dict(acquires=facq, leaked=len(leaked), rbytes=rb, hbytes=hb, unknown=unk, released=infos[("h", mod)]["nrel"])
        if leaked:
            rank = "MED" if hb >= 0x4000 and hb * 4 >= rb * 5 else "LOW"
            pf = sorted(modrows[mod]["pro"])[0][0]
            fake = dict(file=pf, line=leaked[0][0]["line"], fn="(module)")
            add("L-budget", rank, fake, mod, "module `%s` leaks %d block(s) per entry: %s bytes on retail, %s on the host (%d of unknown size); "
                "heap 1 is re-created at the next big mode (fn_1_451C), the port's `mem:` log should show this growth per entry" % (
                    mod, len(leaked), fmt(rb), fmt(hb), unk), mod=mod, hbytes=hb, rbytes=rb)

    # ---- L-free: a release of the exit closure nothing in the module acquires
    for mod in sorted({m for (_a, m) in infos}):
        hf = infos[("h", mod)]["frees"]
        rf = {(r["file"], r["line"], r["col"], r["callee"]) for r, _ in infos[("r", mod)]["frees"]}
        for r, intree in hf:
            host_only = (r["file"], r["line"], r["col"], r["callee"]) not in rf
            if intree:
                add("L-free", "LOW", r, dkey(r), "`%s` is released by the exit closure of `%s` but taken elsewhere: %s" % (
                    dkey(r).split(":", 1)[1], mod, ", ".join(sorted({"%s (%s)" % (x["fn"], x["file"].split("/")[-1]) for x in intree})[:3])))
            else:
                add("L-free", "MED" if host_only or r["fam"] == "heap" else "LOW", r, dkey(r),
                    "`%s` is released by the exit closure of `%s` and nothing in the tree takes it (a block that came from a loader or from "
                    "another module, a free of memory never taken, or a key the audit cannot follow)%s" % (
                        dkey(r).split(":", 1)[1], mod, "; host parse only" if host_only else ""))

    # ---- L-orphan: acquires outside every init closure whose object nothing releases
    initall = set()
    for (abi, mod), v in infos.items():
        if abi == "h":
            initall |= v["init"]
    rpos_all = {(o["file"], o["line"], o["col"], o["callee"]): o for o in R.ops if o["role"] == "acq"}
    hpos_all = {(o["file"], o["line"], o["col"], o["callee"]) for o in H.ops if o["role"] == "acq"}
    ralt = collections.defaultdict(list)
    for pos, o in rpos_all.items():
        if pos not in hpos_all:
            ralt[(pos[0], o["fn"], pos[3])].append(o)
    for o in H.ops:
        if o["role"] != "acq" or o["fid"] in initall or o["ret"] or (o["via"] and o["fn"] in H.derived):
            continue
        if o["count"] or not key_roots(o["keys"]) and not [k for k in o["keys"] if k.startswith("#")]:
            continue
        rel = [x for k in o["keys"] for x in tree_rel["h"].get(k, ()) if x["fam"] == o["fam"]]
        if rel:
            continue
        r = rpos_all.get((o["file"], o["line"], o["col"], o["callee"])) or (
            ralt[(o["file"], o["fn"], o["callee"])].pop(0) if ralt.get((o["file"], o["fn"], o["callee"])) else None)
        rs = r["size"] if r else None
        hostonly = ", host parse only" if r is None else ""
        hs = o["size"]
        sz = "size retail %s host %s%s" % (fmt(rs), fmt(hs), " (%s)" % o["stext"] if o["stext"] else "")
        rrel = [x for k in (r["keys"] if r else ()) for x in tree_rel["r"].get(k, ()) if x["fam"] == o["fam"]] if r else []
        if rrel:
            add("L-orphan", "HIGH", o, dkey(o), "%s of `%s` is released on the retail parse (%s) and never on the host; %s" % (
                FAMILIES[o["fam"]]["what"], dkey(o).split(":", 1)[1], rrel[0]["fn"], sz))
            continue
        grows = hs is not None and rs is not None and hs > rs
        handle = o["fam"] in ("dvd", "card", "thread", "heapobj")
        add("L-orphan", "MED" if (grows or handle) and not o["region"] else "LOW", o, dkey(o),
            "%s `%s` taken in `%s` (outside every module init closure) is released nowhere in the tree; %s%s%s%s" % (
                FAMILIES[o["fam"]]["what"], dkey(o).split(":", 1)[1], o["fn"], sz, ", in a loop" if o["loop"] else "", hostonly, region_note(o)),
            host_only=r is None)
    return rows, summary, H, infos


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--port", "--trace", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    common = ["-std=gnu11", "-ffreestanding", "-nostdinc", "-fno-builtin", "-fsigned-char", "-D__SWITCH__",
              "-include", str(port / "src/compat/mwcc_intrinsics.h"), "-I", str(port / "src/compat"),
              "-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"), "-I", str(port / "build/probe/include"),
              "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=", "-ferror-limit=0", "-w"]
    allf = [f for f in C.source_files([], data=False) if f.startswith("src/rel/")]
    if explicit:
        mods = {module_of(f) for f in explicit}
        files = [f for f in allf if module_of(f) in mods or f in explicit]
    else:
        files = allf
    alloc, free = HB.discover(ROOT)
    jobs = []
    for f in files:
        p = ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), C.rel(str(p)) or f, ["--target=aarch64-none-elf"] + common + inc,
                         ["--target=powerpc-none-eabi"] + common + inc, alloc))
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if opt("--from-raw"):
        it, pool = iter(()), None
    elif njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    results = []
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
                continue
            results.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    if opt("--raw"):
        import pickle
        Path(opt("--raw")).write_bytes(pickle.dumps(results))
    rows, summary, H, infos = evaluate(results, alloc, free)
    only = opt("--only")
    if explicit:
        rows = [r for r in rows if r["file"] in explicit or "(module)" == r["fn"]]
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r.get("mod", "")]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "leakpair_triage.json"))
    for r in rows:
        for t in triage:
            if r["rank"] == "INFO":
                break
            fns = t.get("fn", "*")
            dets = t.get("detail") or [""]
            if fnmatch.fnmatch(r["file"], t["file"]) and any(fnmatch.fnmatch(r["fn"], f) for f in (fns if isinstance(fns, list) else [fns])) \
                    and t.get("cls", r["cls"]) == r["cls"] and r["rank"] == t["rank"] \
                    and any(d in r["detail"] for d in (dets if isinstance(dets, list) else [dets])):
                r["rank"], r["sev"] = "triaged", SEV["triaged"]
                r["msg"] += " | triaged: " + t["why"]
                break
    rows.sort(key=lambda r: (RANK[r["rank"]], r["cls"], r["file"], r["fn"], r["detail"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = tuple(RANK) if "--all" in sys.argv else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-9s %s:%d %s: %s%s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["msg"],
                                               " (x%d)" % r["count"] if r["count"] > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANK))
    bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANK))
                    for c in ("L-leak", "L-free", "L-orphan", "L-budget", "L-size")))
    print("files %d, modules with a lifecycle %d, derived wrappers %d (%d acquire, %d release)" % (
        len(files), len(summary), len(H.derived), sum(1 for v in H.derived.values() if v[0] == "acq"),
        sum(1 for v in H.derived.values() if v[0] == "rel")))
    if "--list" in sys.argv or "--all" in sys.argv:
        print("\nmodule lifecycles (init-closure acquires, blocks left, bytes retail / host, releases of the exit closure):")
        for mod, s in sorted(summary.items()):
            print("  %-12s acquires %3d  leaked %3d  retail %-9s host %-9s unknown-size %d  releases %d" % (
                mod, s["acquires"], s["leaked"], fmt(s["rbytes"]), fmt(s["hbytes"]), s["unknown"], s["released"]))
        print("\nderived wrappers:")
        for fn, (role, sp) in sorted(H.derived.items()):
            print("  %-22s %s %s via %s" % (fn, role, sp["fam"], sp.get("via")))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "modules": summary, "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# leakpair_audit (tools/portable/leakpair_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANK]
        for rk in ("HIGH", "MED", "LOW", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | class | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["cls"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        md += ["", "## modules", "", "| module | acquires | leaked | retail bytes | host bytes | releases |", "|---|---|---|---|---|---|"]
        md += ["| %s | %d | %d | %s | %s | %d |" % (m, s["acquires"], s["leaked"], fmt(s["rbytes"]), fmt(s["hbytes"]), s["released"])
               for m, s in sorted(summary.items())]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
