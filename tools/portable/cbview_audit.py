#!/usr/bin/env python3
"""A record handed to a callback through an erased pointer, and the view the callback lays over it (class 36, r600).

r550 (03518620): the material hook record `{u32 a0; void *material; void *args; u32 state[11]}` (avdisp_mat.c
`fn_80075908_Callback`) is handed to every hook as a `void *`. The stage modules install their hooks as integers
(`lbl_1_data_2A7E0.unk_2C = (uptr)fn_1_E87FC;`, 456 such sites in the tree) and each hook names the record by its own view
(`struct { u8 pad_0[0xC]; u32 state[10]; }` in bg_common.c / phys.c, `CasState` with `alloc // 0xc` in bg_cas_b.c): on the
host the two pointers are 8 bytes, `state` sits at 0x18 and the hooks read the halves of `material` and `args` instead of
the stage counts. It was found by hand, while checking the stage keys. viewshift_audit.py states the limit itself ("a pointer
handed over through `void *`/`uptr` to a record that the view's file does not name"), ctxview_audit.py needs a cast or a
shared table, the other view audits need the record's type at the view. The same shape: a task or thread entry point that
receives its record as `void *` and lays its own struct over it (`fn_1_3F8C(name, F, &record, priority)`); M-130 (the MPV
callbacks read their context through a 32-bit struct) is ctxview_audit.py's table link and was not re-run here.

This audit finds the pairs (view V of a callback's parameter, record R the caller hands over) through the call graph's
indirect edges and runs viewshift_audit.py's layout check (`check_pair`, `check_pads`: the member of V that the host leaves at
its retail offset while R moved it) on them. It parses every file twice with libclang (aarch64-none-elf = host,
powerpc-none-eabi = retail's layout; the port's flags) as viewshift_audit.py does, and reuses its record tables.
The pass is shared: `per_file` also extracts what cbsize_audit.py (`cs`) and viewshift_audit.py (`vs`) read, and its result is one
scan cache entry for the three audits (`job_cached(shared=True)`: no command line in the key, a file lock so that audits that
run at the same time do not parse a file twice).

  link   how the pair is known (the rank follows):
    resolved  an indirect call `cb(.., &r, ..)` (a function-pointer variable, member, table slot or a cast of an integer) that
              fnptr_audit.py's value-flow resolves to a function F (registered through a table, a registration function's
              parameter, a copy between locations); the argument at position i is a record R, F's parameter i is typed V (or
              cast to V inside F). proved
    reg       a direct call `G(.., F, .., a, ..)` that passes a function address F and a pointer to a record R (the task
              registration `fn_1_3F8C(name, F, arg, prio)`, an alarm, a thread entry): F's first pointer parameter receives
              `a`. proved
    orphan    no link: F is a function whose address is taken (stored as an integer or pointer) and which nothing calls
              directly, F's parameter i is typed V, an indirect call somewhere passes a record R at position i, and V's typed
              members all sit on leaves of R of the same size and kind in the retail layout (at least two, R's first widened
              member inside V's reach). The three hooks of r550 are found this way. likely
  K-shift  a member of V that is retail offset o of R, which the host keeps at another offset of R than V does (the member
           lands on the half of a pointer, or on a member that is not it). HIGH when the view writes it, MED when it reads it,
           LOW when only its address is taken; a member nobody accesses is a `coincidence` row (--all)
  K-pad    a literal `u8 pad[K]` of V holds a whole widened member of R whose host extent leaves the pad
  K-raw    F reads or writes `*(T *)((u8 *)p + K)` through a parameter p of a linked position (a `void *` the record arrives
           in): R keeps the retail byte K at another host offset

`triaged` = a row listed in tools/portable/cbview_triage.json ([{file, view, member?, record?, rank, why}], `view` the view
record or, for K-raw, the function; `why` and the severity `rank` the entry was written for are mandatory). Keys are stable
(`K-shift|file|view|member|record`, no line numbers).

  python3 tools/portable/cbview_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--all] [--links] [--rev REV]
        [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--regional]
        [--raw OUT.pkl | --from-raw IN.pkl]

--raw / --from-raw   save the per-file extraction, and evaluate a saved one again (the evaluation takes seconds, the scan minutes)
--only SUBSTR   report rows whose file, view, function or record contains SUBSTR (the whole tree is still scanned)
--scope SUBSTR  scan only the sources whose path contains SUBSTR (explicit FILE.c arguments do the same; the callers and
                registrations of other files are then not seen)
--rev REV       audit a git revision (`git archive` into a scratch copy, a private scan cache; a whole-tree scan is about 15 to 25
                minutes cold with `--jobs 4` on a loaded machine). Validation, run with explicit files (the callers are then the
                only ones scanned: `orphan` and the call-graph resolver are tree-wide only on HEAD):
                `--rev 03518620~1 src/dol/av/avdisp_mat.c src/rel/main_rel/bg_cas_b.c src/rel/main_rel/bg_common.c
                src/rel/main_rel/phys.c src/rel/main_rel/bg_san.c src/rel/main_rel/bg_san_b.c src/rel/main_rel/mdlload.c`
                reports `CasState.alloc`, `BgTexObj.state`, `PhysObj.unk_C..unk_18` (the three hooks fixed by r550) and
                `D523C_State.unk_C..unk_1C` (a fourth hook, still wrong on HEAD), all orphan, HIGH; `K-raw` has no witness
--links         print every (view, record, link) pair the scan found, with or without a shifted member

Not seen: a callee reached through a table the value-flow cannot resolve and whose view shares no shape with the record
(`orphan` needs the members to fit); a record handed over by value or copied into a buffer first; a pointer into the middle of a
record (the argument's base offset is paired by position and dropped when the two layouts disagree about it); a view
reached only through a union or an anonymous record; raw offsets that are not `(u8 *)p + K` or `((u8 *)p)[K]`. Known false
positives: a callback that serves two record types behind one parameter (a dispatcher that casts on a tag) and an `orphan`
whose real caller passes another record than the one the shape fits (read the registration).
Exit status 0 (rows are a report).
"""
import collections
import fnmatch
import json
import multiprocessing
import os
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
    if not rev or os.environ.get("CBVIEW_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="cbview_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port", "--raw", "--from-raw"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, CBVIEW_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "cbview_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import fnptr_audit as FP  # noqa: E402
import portflags  # noqa: E402
import viewshift_audit as V  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
sys.setrecursionlimit(20000)

RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEVORDER = {"HIGH": 0, "MED": 1, "LOW": 2}
MODESEV = {"w": "HIGH", "r": "MED", "a": "LOW"}
SEVLOW = {"HIGH": "high", "MED": "med", "LOW": "low"}
WRAP = (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR)


def plain(e):
    """The expression under parentheses, implicit and explicit casts."""
    while e is not None and e.kind in WRAP:
        ks = V.kids(e)
        if len(ks) != 1:
            break
        e = ks[0]
    return e


def erased(t):
    """A parameter type that hides the record: `void *`, a byte or char pointer, or an integer wide enough to hold an address
    (`uptr`, `s32`: the registration functions take the argument as such)."""
    t = t.get_canonical()
    if t.kind == TK.POINTER:
        pt = t.get_pointee().get_canonical()
        return pt.kind == TK.VOID or (pt.get_size() == 1 and pt.kind not in (TK.RECORD, TK.CONSTANTARRAY))
    return t.kind in V.INTS and t.get_size() >= 4


def param_types(c):
    """The parameter types of a function declaration, or of the function pointer type of an expression: [] when unknown."""
    t = c.type.get_canonical()
    if t.kind == TK.POINTER:
        t = t.get_pointee().get_canonical()
    if t.kind == TK.FUNCTIONPROTO:
        return list(t.argument_types())
    return []


def func_of(e):
    """Name of the function whose address the expression is (`F`, `&F`, `(T)F`, `(void *)(uptr)F`), else None."""
    e = plain(e)
    if e is not None and e.kind == K.UNARY_OPERATOR and V.unop(e) == V.UO_ADDR:
        ks = V.kids(e)
        e = plain(ks[0]) if ks else None
    if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == K.FUNCTION_DECL:
        return e.referenced.spelling
    return None


class CbExtractor(V.Extractor):
    """viewshift's extractor plus, per function definition of the file: the record types its parameters take (declared or
    cast to), the raw byte offsets it reaches through a parameter, the functions whose address it takes or calls, the
    indirect calls and the registrations with the record each argument points to (and its byte offset in it)."""

    def __init__(self, tu, main):
        super().__init__(tu, main)
        self.fparams = {}       # F -> {param index: set(record id)}
        self.fptr = {}          # F -> [indexes of the pointer parameters]
        self.fraw = []          # (F, param index, constant offset, mode)
        self.addr = set()       # functions whose address is used somewhere in the file
        self.direct = set()     # functions called by name
        self.inv = {}           # (line, col, arg index, record id) -> (base, fn): an indirect call
        self.reg = {}           # (line, col, F, arg index, record id) -> (base, fn, G): G(.., F, .., &r, ..)
        self.params = {}
        self.cur = ""
        self.cbmode = False     # inside the callback pass (its notes are not the viewshift walk's)
        self.vwant = {}         # rid -> record decl noted by the viewshift walk itself: the layouts viewshift_audit.per_file emits
        self.cb_err = None      # the callback pass failed (viewshift's data of the file is complete)

    def note(self, d):
        rid = super().note(d)
        if not self.cbmode:
            self.vwant.setdefault(rid, d)
        return rid

    def run(self):
        self.top_records()
        for c in self.tu.cursor.get_children():
            if c.kind == K.VAR_DECL:
                self.target(c.type)
            elif c.kind == K.FUNCTION_DECL:
                for a in c.get_arguments():
                    self.target(a.type)
                self.target(c.result_type)
            if c.kind == K.FUNCTION_DECL and c.is_definition():
                f = c.location.file
                if f is None or V.rel_of(f.name) is None:
                    continue
                self.fn = c.spelling
                self.walk(c, "r")
                if f.name == self.main and self.cb_err is None:
                    self.cbmode = True
                    try:
                        self.cb_function(c)
                    except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
                        self.cb_err = repr(e)
                    finally:
                        self.cbmode = False
        for rid, d in list(self.want.items()):
            try:
                if d.type.get_size() > 0:
                    self.recs[rid] = self.layout(d)
            except Exception:   # noqa: BLE001
                pass
        self.vrecs = {}
        for rid, d in list(self.vwant.items()):
            try:
                if d.type.get_size() > 0:
                    self.vrecs[rid] = self.recs[rid] if rid in self.recs and self.want[rid] == d else self.layout(d)
            except Exception:   # noqa: BLE001
                pass

    # --- the callback pass ---

    def cb_function(self, c):
        self.cur = c.spelling
        self.params = {}
        ptrs = []
        for j, a in enumerate(c.get_arguments()):
            self.params.setdefault(a.spelling, j)
            t = a.type.get_canonical()
            if t.kind == TK.POINTER:
                ptrs.append(j)
                d = V.rec_decl(t.get_pointee())
                if d is not None and d.get_definition() is not None and d.type.get_size() > 0:
                    self.fparams.setdefault(c.spelling, {}).setdefault(j, set()).add(self.note(d))
        self.fptr[c.spelling] = ptrs
        for k in c.get_children():
            if k.kind != K.PARM_DECL:
                self.cbw(k, "r")

    def param_of(self, e):
        e = plain(e)
        if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == K.PARM_DECL:
            return self.params.get(e.referenced.spelling)
        return None

    def cbw(self, n, mode):
        k = n.kind
        if k == K.CALL_EXPR:
            self.cb_call(n)
            return
        if k == K.DECL_REF_EXPR:
            r = n.referenced
            if r is not None and r.kind == K.FUNCTION_DECL:
                self.addr.add(r.spelling)
            return
        if k in (K.CSTYLE_CAST_EXPR, K.UNEXPOSED_EXPR):
            t = n.type.get_canonical()
            ks = V.kids(n)
            if t.kind == TK.POINTER and len(ks) == 1:
                d = V.rec_decl(t.get_pointee())
                j = self.param_of(ks[0]) if d is not None else None
                if j is not None and d.get_definition() is not None and d.type.get_size() > 0:
                    self.fparams.setdefault(self.cur, {}).setdefault(j, set()).add(self.note(d))
            for c in ks:
                self.cbw(c, mode)
            return
        if k == K.PAREN_EXPR:
            for c in V.kids(n):
                self.cbw(c, mode)
            return
        if k == K.UNARY_OPERATOR:
            u = V.unop(n)
            m = "D" + ("w" if mode == "w" else "r") if u == V.UO_DEREF else ("a" if u == V.UO_ADDR else "r")
            for c in V.kids(n):
                self.cbw(c, m)
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            ks = V.kids(n)
            if len(ks) == 2 and (k == K.COMPOUND_ASSIGNMENT_OPERATOR or V.op_of(n) == "Assign"):
                self.cbw(ks[0], "w")
                self.cbw(ks[1], "r")
                return
            if len(ks) == 2 and V.op_of(n) == "Add" and mode.startswith("D") and n.type.get_canonical().kind == TK.POINTER:
                a, b = ks
                if a.type.get_canonical().kind != TK.POINTER:
                    a, b = b, a
                c = V.const_of(b)
                j = self.param_of(a)
                if c and j is not None and c > 0:
                    self.fraw.append((self.cur, j, c, mode[1]))
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = V.kids(n)
            if len(ks) == 2:
                j = self.param_of(ks[0])
                c = V.const_of(ks[1])
                pt = ks[0].type.get_canonical()
                if j is not None and c and c > 0 and pt.kind == TK.POINTER and pt.get_pointee().get_size() == 1:
                    self.fraw.append((self.cur, j, c, "w" if mode == "w" else "r"))
        for c in n.get_children():
            self.cbw(c, "r")

    def cb_call(self, n):
        ks = list(n.get_children())
        if not ks:
            return
        core = plain(ks[0])
        callee = None
        if core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
                and core.referenced.kind == K.FUNCTION_DECL:
            callee = core.referenced.spelling
            self.direct.add(callee)
        else:
            self.cbw(ks[0], "r")
        args = list(n.get_arguments())
        for a in args:
            self.cbw(a, "r")
        loc = n.location
        if loc.file is None or loc.file.name != self.main:
            return
        funcs, recs = [], []
        pts = param_types(core.referenced) if callee is not None else param_types(ks[0])
        for q, a in enumerate(args):
            f = func_of(a)
            if f:
                funcs.append((q, f))
                continue
            try:
                o = self.origin(a, 0)
            except Exception:   # noqa: BLE001
                o = None
            if o is not None and o[0].get_definition() is not None and o[0].type.get_size() > 0:
                recs.append((q, self.note(o[0]), o[1], q < len(pts) and erased(pts[q])))
        for q, rid, base, er in recs:
            if callee is None:
                self.inv[(loc.line, loc.column, q, rid)] = (base, self.cur, er)
            elif er:
                for p, f in funcs:
                    if q == p + 1:      # `G(name, F, arg, ..)`: the argument right after the function is its argument
                        self.reg[(loc.line, loc.column, f, q, rid)] = (base, self.cur, callee)


_FILE_OF = {}      # function -> the file that defines it (filled by main; K-raw rows)


class CsExtractor(CbExtractor):
    """The callback extractor plus the objects whose address leaves a function and the locals that carry call results."""

    def __init__(self, tu, main):
        super().__init__(tu, main)
        self.fret = {}          # F -> (object name, size)   the object `return`ed by address
        self.cobj = {}          # (line, col, arg index) -> (object name, size, callee or None, erased parameter)
        self.cfun = {}          # (line, col) -> [(arg index, function)] function addresses among the arguments
        self.lres = {}          # (function, local) -> (line, col) of the call whose result it holds
        self.cflow = {}         # (line, col, arg index) -> [(line, col) of the calls whose results the argument holds]

    def obj_of(self, e):
        """(name, size) of the global or static object an expression points to: `&g`, an array `g` that decays, `(T)&g`."""
        e = plain(e)
        amp = False
        if e is not None and e.kind == K.UNARY_OPERATOR and V.unop(e) == V.UO_ADDR:
            ks = V.kids(e)
            e = plain(ks[0]) if ks else None
            amp = True
        if e is None or e.kind != K.DECL_REF_EXPR or e.referenced is None or e.referenced.kind != K.VAR_DECL:
            return None
        r = e.referenced
        t = r.type.get_canonical()
        if not (amp or t.kind in (TK.CONSTANTARRAY,)):
            return None
        par = r.semantic_parent
        if par is None or par.kind != K.TRANSLATION_UNIT:
            return None
        size = t.get_size()
        return (r.spelling, size) if size > 0 else None

    def note_res(self, var, rhs):
        e = plain(rhs)
        if e is not None and e.kind == K.CALL_EXPR:
            self.lres[(self.cur, var)] = (e.location.line, e.location.column)

    def cbw(self, n, mode):
        k = n.kind
        if k == K.VAR_DECL:
            ks = V.kids(n)
            if ks and ks[-1].kind != K.INIT_LIST_EXPR:
                self.note_res(n.spelling, ks[-1])
        elif k == K.BINARY_OPERATOR and V.op_of(n) == "Assign":
            ks = V.kids(n)
            lhs = plain(ks[0]) if len(ks) == 2 else None
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None:
                self.note_res(lhs.referenced.spelling, ks[1])
        elif k == K.RETURN_STMT:
            ks = V.kids(n)
            o = self.obj_of(ks[0]) if ks else None
            if o:
                self.fret.setdefault(self.cur, o)
        super().cbw(n, mode)

    def cb_call(self, n):
        super().cb_call(n)
        loc = n.location
        if loc.file is None or loc.file.name != self.main:
            return
        core = plain(list(n.get_children())[0]) if list(n.get_children()) else None
        callee = None
        if core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
                and core.referenced.kind == K.FUNCTION_DECL:
            callee = core.referenced.spelling
        args = list(n.get_arguments())
        fns = [(q, func_of(a)) for q, a in enumerate(args) if func_of(a)]
        pts = param_types(core.referenced) if callee is not None else param_types(list(n.get_children())[0])
        if callee is not None and fns:
            self.cfun[(loc.line, loc.column)] = fns
        for q, a in enumerate(args):
            o = self.obj_of(a)
            if o:
                self.cobj[(loc.line, loc.column, q)] = (o[0], o[1], callee, q < len(pts) and erased(pts[q]))
            e = plain(a)
            if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None:
                src = self.lres.get((self.cur, e.referenced.spelling))
                if src:
                    self.cflow.setdefault((loc.line, loc.column, q), []).append(src)


def per_file(job):
    """One pass per file for every audit that reads the walk of a file for both layouts: cbview (`cb`), cbsize (`cs`) and viewshift
    (`vs`, viewshift_audit.per_file's result). The result is cached once (`shared=True`): the entry does not depend on which of
    them asked, only on the job and the import closure of this module. An error of the callback pass or of the function-pointer
    pass (`cb_error`) leaves `vs` complete: viewshift does not run them."""
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    fp = None
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = CsExtractor(tu, path)
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e)}
        if abi == "h" and ex.cb_err is None:
            try:
                fp = FP.per_file(tu, path)
            except Exception as e:  # noqa: BLE001
                ex.cb_err = repr(e)
        res[abi] = ex
    h, r = res["h"], res["r"]
    out = dict(path=name, recs={}, flows={}, acc=[], raws={}, ptrt=[])
    for rid, hv in h.recs.items():
        rv = r.recs.get(rid)
        if rv is None:
            continue
        paths = list(dict.fromkeys(list(rv[4]) + list(hv[4])))
        lv = tuple((p, rv[4].get(p), hv[4].get(p)) for p in paths)
        out["recs"][rid] = (hv[0], hv[1], hv[2], rv[3], hv[3], lv, hv[5], hv[6])
    out["acc"] = [k + (v,) for k, v in h.acc.items()]
    out["ptrt"] = sorted(h.ptrt)
    out["cb"] = dict(
        fparams={f: {j: sorted(s) for j, s in d.items()} for f, d in h.fparams.items()},
        fptr=h.fptr, fraw=sorted(set(h.fraw)), addr=sorted(h.addr), direct=sorted(h.direct),
        inv={k: (r.inv[k][0], v[0], v[1], v[2]) for k, v in h.inv.items() if k in r.inv},
        reg={k: (r.reg[k][0], v[0], v[1], v[2]) for k, v in h.reg.items() if k in r.reg},
        sites=[s for s in (fp or {}).get("sites", [])], fnptr={k: (fp or {}).get(k) for k in ("facts", "edges")})
    out["vs"] = V.pair(name, h, r, h.vrecs, r.vrecs)
    if h.cb_err is not None or r.cb_err is not None:
        out["cb_error"] = "callback pass: %s" % (h.cb_err or r.cb_err)
    out["cs"] = dict(
        fret={f: (v[0], v[1], r.fret[f][1]) for f, v in h.fret.items() if f in r.fret},
        cobj={k: (v[0], v[1], r.cobj[k][1], v[2], v[3]) for k, v in h.cobj.items() if k in r.cobj},
        cfun=dict(h.cfun), cflow={k: sorted(set(v)) for k, v in h.cflow.items()})
    return out


per_file = C.job_cached(per_file, shared=True)


def merge(results):
    """The tree-wide tables of the callback pass and the callees of every indirect call site."""
    fparams = collections.defaultdict(lambda: collections.defaultdict(set))
    fptr, fraw, addr, direct = {}, collections.defaultdict(set), set(), set()
    inv, reg, sites = [], [], {}
    for r in results:
        cb = r.get("cb")
        if not cb:
            continue
        for f, d in cb["fparams"].items():
            for j, s in d.items():
                fparams[f][j].update(s)
        fptr.update(cb["fptr"])
        for f, j, k, md in cb["fraw"]:
            fraw[(f, j)].add((k, md))
        addr.update(cb["addr"])
        direct.update(cb["direct"])
        for (line, col, q, rid), (rb, hb, fn, er) in cb["inv"].items():
            inv.append((r["path"], line, col, q, rid, rb, hb, fn, er))
        for (line, col, f, q, rid), (rb, hb, fn, g) in cb["reg"].items():
            reg.append((r["path"], line, col, f, q, rid, rb, hb, fn, g))
        for s in cb["sites"]:
            sites[(r["path"], s["line"], s["col"])] = s
    funcs = FP.resolve_all([dict(facts=r["cb"]["fnptr"]["facts"] or [], edges=r["cb"]["fnptr"]["edges"] or [])
                            for r in results if r.get("cb")])
    callees = {}
    for key, s in sites.items():
        out = set()
        for src in s["srcs"]:
            if src[0] == "fn":
                out.add(src[1])
            else:
                out |= set(funcs(src[1], src[2], set()))
        if out:
            callees[key] = out
    return fparams, fptr, fraw, addr, direct, inv, reg, callees


def named(r, lib=False):
    """a record the report can name: not an anonymous struct (its spelling holds a path), not the generated layout of a data unit
    (`Data_*`/`Obj_*` under include/**/data/: one object, no view), not an interface table (every member a pointer), and, unless
    `lib`, not a library type (the SDK, Sofdec and ADX records are host types by construction: viewshift_audit.LIBDIRS; an explicit
    link may name one, the shape guess of an `orphan` may not)"""
    if r.name.startswith("(") or "unnamed" in r.name or "anonymous" in r.name or r.name.startswith("anon@"):
        return False
    if V.is_lib(r.file) and not lib:
        return False
    if r.file.startswith("include/") and "/data/" in r.file:
        return False
    kinds = {x[2] for x in r.rl if x[2] in V.TYPED}
    return kinds != {"p"}


def agrees(t, v, path, off):
    """T keeps, at V's member `path` (retail `off`), a leaf of the member's size and kind; an array leaf of T whose elements are
    that member counts (V names the elements of `u32 state[11]`)."""
    lf = next(((r, h) for p, r, h in v.leaves if p == path and r), None)
    x = t.rleaf(off)
    if lf is None or x is None:
        return False
    r = lf[0]
    if len(x[2]) == 2 and x[2][0] == "a":
        return x[2][1] == r[2] and off + r[1] <= x[0] + x[1] and (off - x[0]) % r[1] == 0
    return x[0] == off and x[1] == r[1] and V.compat(x[2], r[2], r[1])


def check_pair(v, t, br, bh):
    """The members of V that the host puts on another byte of T than retail does ({top member: [(leaf path, V's retail offset,
    expected host offset, actual host offset, True, T's leaf)]}). viewshift_audit.check_pair only keeps a member that V holds at
    its retail address (a retail-literal view over a record that moved); here V and T are both host-true types of one object
    and disagree (CasState `alloc // 0xc` is at 0x14, the hook record's `state` at 0x18), so a member that V moved by its own
    widening counts too, when T keeps the same-sized member at that retail offset."""
    bad = collections.defaultdict(list)
    for p, r, h in v.leaves:
        if not r or not h or r[2] not in V.TYPED:
            continue
        e = t.to_host(br + r[0])
        if e is None or not agrees(t, v, p, br + r[0]):
            continue
        if e != bh + h[0]:
            bad[V.top(p)].append((p, r[0], e, bh + h[0], True, t.rleaf(br + r[0])[3]))
    return bad


def fits(v, t):
    """The typed members of V all sit on leaves of T of the same size and kind (retail layout), at least two, and T moves
    something inside V's reach: the shape of a view of T that arrives with no link."""
    tl = V.typed_leaves(v)
    if not (named(v) and named(t)):
        return False
    if len(tl) < 2 or t.z is None or v.rid == t.rid or v.cls == t.cls or v.rsize > t.rsize:
        return False
    for p, r, h in tl:
        x = t.rleaf(r[0])
        if x is None:
            return False
        if x[2].startswith("a") and len(x[2]) == 2:      # an array leaf of T (`u32 state[11]`): V names its elements
            if x[2][1] != r[2] or r[0] + r[1] > x[0] + x[1] or (r[0] - x[0]) % r[1]:
                return False
        elif x[0] != r[0] or x[1] != r[1] or not V.compat(x[2], r[2], r[1]):
            return False
    return max(r[0] + r[1] for p, r, h in tl) > t.z


def links_of(recs, fparams, fptr, addr, direct, inv, reg, callees):
    """[(view rid, record rid, base retail, base host, kind, F, param index, file, fn)]"""
    out = []
    for (path, line, col, q, rid, rb, hb, fn, er) in inv:
        for f in sorted(callees.get((path, line, col), ())):
            for vrid in sorted(fparams.get(f, {}).get(q, ())):
                out.append((vrid, rid, rb, hb, "resolved", f, q, path, fn))
    for (path, line, col, f, q, rid, rb, hb, fn, g) in reg:
        ps = fptr.get(f)
        if not ps:
            continue
        j = ps[0]
        for vrid in sorted(fparams.get(f, {}).get(j, ())):
            out.append((vrid, rid, rb, hb, "reg", f, j, path, fn))
    known = {f for x in out for f in (x[5],)} | {f for fs in callees.values() for f in fs}
    orphans = {f for f in addr if f not in direct and f in fparams and f not in known}      # a function with a link is not guessed
    byq = collections.defaultdict(dict)
    for (path, line, col, q, rid, rb, hb, fn, er) in inv:
        if er and rid in recs and rb == 0 and hb == 0:
            byq[q].setdefault(rid, (path, fn))
    seen = set()
    for f in sorted(orphans):
        for j, vs in fparams[f].items():
            for vrid in sorted(vs):
                v = recs.get(vrid)
                if v is None:
                    continue
                for rid, (path, fn) in sorted(byq.get(j, {}).items()):
                    t = recs.get(rid)
                    if t is not None and (vrid, rid) not in seen and fits(v, t):
                        seen.add((vrid, rid))
                        out.append((vrid, rid, 0, 0, "orphan", f, j, path, fn))
    return out


def evaluate(results):
    recs, _flows, acc, _raws, _ptrt = V.load(results)
    fparams, fptr, fraw, addr, direct, inv, reg, callees = merge(results)
    links = links_of(recs, fparams, fptr, addr, direct, inv, reg, callees)
    rows = {}
    byrec = collections.defaultdict(list)
    emb_acc = collections.defaultdict(list)     # accesses of the members of a record, for the record that embeds it
    for (rid, _m), lst in acc.items():
        emb_acc[rid].extend(lst)
    for (vrid, trid, rb, hb, kind, f, j, path, fn) in links:
        byrec[(f, j)].append((trid, rb, hb, kind))
        v, t = recs.get(vrid), recs.get(trid)
        if v is None or t is None or not (v.widens or t.widens) or not (named(v, True) and named(t, True)):
            continue
        rank0 = "likely" if kind == "orphan" else "proved"
        bad = check_pair(v, t, rb, hb)
        padrows = V.check_pads(v, t, rb, hb) if bad else []
        for mem, lst in bad.items():
            a = list(acc.get((vrid, mem), []))
            if any(p.startswith(mem + ".") for p, *_ in lst):       # a member that is a record: its own members are what is accessed
                for e in v.emb:
                    a += emb_acc.get(e, [])
            lf = lst[0]
            ok = all(agrees(t, v, x[0], rb + x[1]) for x in lst)
            rk = rank0 if (a and ok) else "coincidence"
            sev = min((MODESEV[md] for md, *_ in a), key=SEVORDER.get) if a else "LOW"
            hl = t.hleaf(lf[3])
            key = "K-shift|%s|%s|%s|%s" % (v.file, v.name, mem, t.name)
            row = dict(check="K-shift", file=v.file, line=v.line, view=v.name, member=mem, record=t.name, record_file=t.file,
                       fn=sorted(a)[0][2] if a else "", rank=rk, sev=sev, key=key, link=kind, callee=f, param=j,
                       retail=rb + lf[1], expected=lf[2], actual=lf[3], lands_on=hl[3] if hl else None, should=lf[5],
                       used=bool(a), site="%s:%s" % (path, fn),
                       sites=sorted({(fl, ln, fnn, md) for md, fl, fnn, ln in a})[:8])
            row["msg"] = ("`%s.%s` is retail 0x%X of `%s` (`%s`), the host puts it at 0x%X where `%s` keeps %s, not 0x%X "
                          "[%s: `%s` receives it as parameter %d]"
                          % (v.name, lf[0], rb + lf[1], t.name, lf[5], lf[3], t.name, "`%s`" % hl[3] if hl else "padding",
                             lf[2], kind, f, j))
            old = rows.get(key)
            if old is None or (RANKORDER[rk], kind == "orphan") < (RANKORDER[old["rank"]], old["link"] == "orphan"):
                rows[key] = row
        for (p, path2, ro, ho, hs) in padrows:
            key = "K-pad|%s|%s|%s|%s" % (v.file, v.name, p, t.name)
            if key not in rows:
                rows[key] = dict(check="K-pad", file=v.file, line=v.line, view=v.name, member=p, record=t.name,
                                 record_file=t.file, fn="", rank="likely" if rank0 != "coincidence" else "coincidence",
                                 sev="LOW", key=key, link=kind, callee=f, param=j, used=False, sites=[],
                                 site="%s:%s" % (path, fn),
                                 msg="pad `%s` holds `%s.%s` (retail 0x%X) whose host extent 0x%X..0x%X leaves the pad "
                                     "[%s: `%s` receives it as parameter %d]" % (p, t.name, path2, ro, ho, ho + hs, kind, f, j))
    for (f, j), ks in sorted(fraw.items()):
        for (trid, rb, hb, kind) in sorted(set(byrec.get((f, j), ()))):
            if kind == "orphan":
                continue
            t = recs.get(trid)
            if t is None:
                continue
            for (k, md) in sorted(ks):
                e = t.to_host(rb + k)
                x = t.rleaf(rb + k)
                if e is None or e == hb + k or x is None:
                    continue
                hl = t.hleaf(hb + k)
                key = "K-raw|%s|%s|%s|0x%X" % (_FILE_OF.get(f, ""), f, t.name, k)
                rows.setdefault(key, dict(
                    check="K-raw", file=_FILE_OF.get(f, ""), line=0, view=f, member="+0x%X" % k, record=t.name,
                    record_file=t.file, fn=f, rank="proved" if x[0] == rb + k else "likely", sev=MODESEV.get(md, "LOW"),
                    key=key, link=kind, callee=f, param=j, used=True, sites=[], site=f,
                    msg="`(u8 *)param%d + 0x%X` in `%s` is `%s` (retail 0x%X) of `%s`, the host adds 0x%X where it keeps %s, "
                        "not 0x%X [%s]" % (j, k, f, x[3], rb + k, t.name, hb + k, "`%s`" % hl[3] if hl else "padding", e, kind)))
    return list(rows.values()), links, recs


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in SEVORDER or not r.get("file") or not r.get("view"):
            raise SystemExit("cbview_triage: every entry needs file, view, `why` and the `rank` (HIGH/MED/LOW) it was written "
                             "for (a row that comes back at a higher severity is a regression the entry must not hide): %r" % (r,))
    return out


def as_list(x):
    return x if isinstance(x, list) else [x]


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    valued = {"--only", "--scope", "--jobs", "--json", "--md", "--rev", "--triage", "--port", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    common = portflags.clang_front(port) + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"),
                                            "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"),
                                            "-ferror-limit=0", "-w"]
    files = explicit or C.source_files([], data=True)
    if opt("--scope") and not explicit:
        files = [f for f in files if opt("--scope") in f]
    jobs = []
    for f in files:
        p = ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc))
    results = []
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
        jobs = []
        it, pool = iter(()), None
    elif njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error") or r.get("cb_error"):
                print(f"extract error {r['path']}: {r.get('error') or r['cb_error']}", file=sys.stderr)
                continue
            results.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    if opt("--raw"):
        import pickle
        Path(opt("--raw")).write_bytes(pickle.dumps(results))
    for r in results:       # the file of a function (K-raw rows)
        for f in r.get("cb", {}).get("fptr", {}):
            _FILE_OF.setdefault(f, C.rel(str(ROOT / r["path"])) or r["path"])
    rows, links, recs = evaluate(results)
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["view"] or only in r["record"] or only in r["fn"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "cbview_triage.json"))
    for r in rows:
        r["sev_name"] = r["sev"]
        if r["rank"] != "triaged":
            for t in triage:
                if fnmatch.fnmatch(r["file"], t["file"]) and r["view"] in as_list(t["view"]) \
                        and r["member"] in as_list(t.get("member", r["member"])) \
                        and r["record"] in as_list(t.get("record", r["record"])) \
                        and SEVORDER[r["sev"]] >= SEVORDER[t["rank"]]:
                    r["was"] = r["rank"]
                    r["rank"] = "triaged"
                    r["msg"] += " | triaged: " + t["why"]
                    break
        r["sev"] = SEVLOW[r["sev_name"]] if r["rank"] in ("proved", "likely") else ("info" if r["rank"] == "triaged" else "low")
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], SEVORDER[r["sev_name"]], r["check"], r["file"], r["view"], r["member"]))
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown and (r["rank"] in ("proved", "likely") and r["sev_name"] in ("HIGH", "MED") or "--all" in sys.argv
                                   or only):
            print("%-4s %-9s %-7s %s %s: %s" % (r["sev_name"], r["rank"], r["check"], r["file"], r["fn"] or "-", r["msg"]))
    counts = collections.Counter(r["rank"] for r in rows)
    cs = collections.Counter(r["sev_name"] for r in rows if r["rank"] in ("proved", "likely"))
    print("HIGH %d, MED %d, LOW %d (proved %d, likely %d); triaged %d, coincidence %d"
          % (cs["HIGH"], cs["MED"], cs["LOW"], counts["proved"], counts["likely"], counts["triaged"], counts["coincidence"]))
    bykind = collections.Counter(x[4] for x in links)
    print("files %d, records %d, links %s" % (len(files), len(recs), dict(bykind)))
    if "--links" in sys.argv:
        for (vrid, trid, rb, hb, kind, f, j, path, fn) in sorted(set(links), key=lambda x: (x[4], x[5], x[0], x[1])):
            print("%-8s %s(param %d): %s <- %s [%s %s]" % (kind, f, j, vrid, trid, path, fn))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# cbview_audit (tools/portable/cbview_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| sev | file | view.member | record | what |", "|---|---|---|---|---|"]
            md += ["| %s | %s | %s.%s | %s | %s |" % (r["sev_name"], r["file"], r["view"], r["member"], r["record"],
                                                     r["msg"].replace("|", "\\|")) for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
