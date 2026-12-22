#!/usr/bin/env python3
"""A retail-size object handed to a function that copies a larger host record (M-173: `fn_1_13A460` passed a 0x58-byte stack packet to `fn_1_8D3F8` -> `fn_1_4FC50`).

`fn_1_13A460` (sel_static_disp.c) filled a local `struct fn_1_13A460_Loc` (0x58 bytes: retail's FontDrawPacket) from the default packet and handed `&loc` to
`fn_1_8D3F8`, which passes it on to `fn_1_4FC50`, which copies `sizeof(FontDrawPacket)` into the sprite buffer. FontDrawPacket's three pointers widen on LP64, so the
copy is 0x68 bytes on the host: the last 16 bytes came from the stack after the local and landed in sprite.c's buffer (the per-tick sum of the console and Ryujinx runs
differed, slice 646 at tick 1950). Nothing flagged it: the local is a smaller object than the callee's record, behind a `void *` parameter and a wrapper in another
file, so no padding, narrowing or view audit looks at it. The cure is a host-only tail member (`FONT_PACKET_HOST_TAIL`, include/font_packet_tail.h, empty under MWCC)
on every retail-size struct that is handed on as a packet.

What this audit does (libclang, the same aarch64 host parse as the other audits; `__MWERKS__` branches are not parsed):
  1. the SINKS: (function, parameter) pairs that are copied whole. A parameter `P` is a sink of N bytes when the body copies from it with `memcpy` / `memmove` /
     `fn_80008BA8` and a size that is `sizeof(T)` or a literal, or by a record assignment (`*dst = *P`, `T x = *P`); N is the size of `T` on the host (and on retail:
     the same record parsed for powerpc, when it is a record). A function that passes `P` on unchanged (through casts) to a sink is a sink of the same N (a wrapper:
     the fixpoint finds fn_1_4F734, fn_1_4FC50 and, through car.c, fn_1_8D3F8);
  2. a CALL SITE of a sink whose argument designates an object of known host size smaller than N is a row:
       `high` the object is a local, a local array or a static (`&loc`, `loc`, `&g`, `&g.m`, `&a[1]`); its size is what is left of the root variable from the
              designated address (`&g.m` is the rest of g; a variable index hides the extent: no row);
       `med`  the object is reached through a pointer (`&p->m`, `*p`, a pointer of a record type smaller than N);
     the object is read through the casts: `(FontDrawPacket *)(void *)&loc` designates `loc`. A pointee of unknown size (`void *`, `u8 *`, an incomplete array) is not
     a row (counted in the summary line). A call of a copier itself (`memcpy(&d, &loc, sizeof(T))`) is a call site of a sink with N = the size; it counts only when
     the source is a whole variable (a member or an element has an unknown extent behind it);
  3. a STATIC or a record behind a pointer that is smaller than the copy on retail too (`retail object a < retail copy b`) is `low`: the console over-reads the same
     neighbour objects, nothing the pointer widening made. A LOCAL keeps its rank in every case (the bytes behind a local are stack garbage that differs per run, as in
     M-173: retail over-reading too does not make two host runs agree). The others (the object is as big as retail's copy, or its retail size is unknown) keep their
     rank: the host record grew by pointers. A local pointer that only holds a parameter (`obj = arg;`) is that parameter (a wrapper), and a pointer
     derived from a `void *` / `u8 *` parameter designates no object: the callers' arguments are the rows.
  A row is keyed `file|function|callee#arg|argument-expression`; a triage entry is {file, fn, key, verdict, why} with `key` = `callee#arg|argument-expression` (the full
  row key is accepted too) and verdict `harmless` (the evidence in `why`: the bytes the copy reads past the object and why nothing reads them), `fixed` or `held`;
  `why` is mandatory.

  python3 tools/portable/fontpacket_audit.py [FILE.c ...] [--only SUBSTR] [--regional | --version GFZE01|GFZP01|GFZJ01] [--jobs N] [--all] [--json OUT]
        [--triage F | --no-triage] [--rev REV] [--text FILE --as REL.c] [--no-scan-cache] [--selftest]
  --version V parse as V's host build (its defines and build/V/include, over the files V's manifest compiles; see padcopy_audit.py): the PAL host arms are seen only so
  --all       also the `low` rows (a static or a record behind a pointer that is smaller than the copy on retail too) and the triaged ones
  exit status 1 when an untriaged high or med row is shown, 0 otherwise (`low` rows never count)
  --rev REV   audits the tree of a git revision (a scratch copy and a private scan cache)
  --text FILE --as REL.c   scans FILE's text as if it were src/REL.c (a pre-fix text from `git show REV:path`); the rest of the tree is the live one
  --selftest  inline cases, plus the pre-fix text of sel_static_disp.c (git show 21e979d5:src/rel/main_rel/sel_static_disp.c): a high row at the call of fn_1_8D3F8 in
              fn_1_13A460 and one in each of five more functions of the unit, none in the current file. Exit 1 when a case fails.
Not seen: a packet handed through a function pointer or a callback argument, an object reached through a cast of an integer, a copy made by a loop over words, a
size that is a variable or an expression other than `sizeof(...)` / a literal, a record copied through `va_arg`.
"""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__":
    sys.path.insert(0, str(HERE))
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__, "_clang.py"])


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv and sys.argv.index(name) + 1 < len(sys.argv) else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("FONTPACKET_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="fontpacket_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    for v in ("GFZE01", "GFZP01", "GFZJ01"):
        if (live / "build" / v / "include").exists():
            (tmp / "build" / v).mkdir(parents=True)
            (tmp / "build" / v / "include").symlink_to(live / "build" / v / "include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--triage", "--text"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, FONTPACKET_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "fontpacket_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import _only  # noqa: E402
import padcopy_audit as PC  # noqa: E402  (the layouts, the lvalue walk and the version switch are shared)
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "fontpacket_triage.json"
ARRAYS = PC.ARRAYS
STATIC, LOCAL, OTHER = PC.STATIC, PC.LOCAL, PC.OTHER
# (destination, source, size) argument indexes of the copy primitives (the decomp's fn_80008BA8 is its 32-byte-aware memcpy)
COPIERS = {"memcpy": (0, 1, 2), "memmove": (0, 1, 2), "__memcpy": (0, 1, 2), "__builtin_memcpy": (0, 1, 2), "__builtin_memmove": (0, 1, 2),
           "fn_80008BA8": (0, 1, 2)}
SIZE_CAP = 0x4000          # an object this big is a buffer, not a packet: its call sites are not recorded
SELFTEST_REV = "21e979d5"  # the tree before M-173: sel_static_disp.c with the 0x58-byte struct


def canon(t):
    return t.get_canonical()


class Retail(PC.Layouts):
    """PC.Layouts, plus the retail (powerpc) size of any record type."""

    def retail_size(self, t):
        t = canon(t)
        while t.kind in ARRAYS and t.kind == TK.CONSTANTARRAY:
            n = t.element_count
            e = self.retail_size(t.element_type)
            return None if e is None else n * e
        if t.kind != TK.RECORD:
            return t.get_size() if t.get_size() > 0 else None      # a scalar has no pointer-widening of its own unless it is one
        usr = t.get_declaration().get_usr()
        rt = self._retail_index().get(usr) if usr else None
        return rt.get_size() if rt is not None else None


# ------------------------------------------------------------------------------------------------------------ extraction

def size_arg(e, lay):
    """(host, retail) bytes a copy size argument names: `sizeof(T)` / `sizeof expr` of a complete type, or a literal; None otherwise."""
    toks = [t.spelling for t in e.get_tokens()]
    if not toks:
        return None
    if toks[0] == "(" and toks[-1] == ")":
        inner = PC.strip(e)
        if inner is not None and inner is not e:
            return size_arg(inner, lay)
    if len(toks) == 1 and re.fullmatch(r"0[xX][0-9A-Fa-f]+|\d+", toks[0]):
        v = int(toks[0], 0)
        return v, v
    if toks[0] == "sizeof":
        node = e
        while node is not None and node.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            node = next(iter(node.get_children()), None)
        if node is None or node.kind != K.CXX_UNARY_EXPR or any(t in ("+", "-", "*", "/") for t in toks[1:]):
            return None
        kids = list(node.get_children())
        t = kids[-1].type if kids else None      # `sizeof(T)`: a type reference; `sizeof x`: the operand
        if t is None or t.kind == TK.INVALID or canon(t).get_size() <= 0:
            return None
        return canon(t).get_size(), lay.retail_size(t)
    return None


def param_root(e, env):
    """The parameter index when `e` is a pointer parameter itself (through casts), or a local pointer that only ever holds that parameter
    (`obj = arg;`), else None."""
    e = PC.strip(e)
    if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None:
        r = e.referenced
        if r.kind == K.PARM_DECL:
            return env.params.get(r.spelling)
        if r.kind == K.VAR_DECL and canon(r.type).kind == TK.POINTER:
            cls = env.derived.get(r.spelling, set())
            if len(cls) == 1 and isinstance(next(iter(cls)), tuple):
                return next(iter(cls))[1]
    return None


def deref_param(e, env):
    """The parameter index when `e` is `*P` / `P[0]` (a whole record read through the parameter), else None."""
    e = PC.strip(e)
    if e is None:
        return None
    kids = list(e.get_children())
    if e.kind == K.UNARY_OPERATOR and PC.unary_op(e) == "*" and kids:
        return param_root(kids[0], env)
    if e.kind == K.ARRAY_SUBSCRIPT_EXPR and len(kids) == 2 and PC.text_of(kids[1]) == "0":
        return param_root(kids[0], env)
    return None


def extent(lv, env):
    """(root, offset): the object an lvalue lives in and the byte offset of the lvalue in it, or None when a variable index or a cast hides the object.
    root is a variable cursor (a local or a static: the bytes behind the lvalue are its own) or a record type behind a pointer (`p->m`, `*p`)."""
    lv = PC.strip(lv)
    if lv is None:
        return None
    kids = list(lv.get_children())
    if lv.kind == K.DECL_REF_EXPR:
        r = lv.referenced
        return (r, 0) if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL) else None
    if lv.kind == K.MEMBER_REF_EXPR and kids and lv.referenced is not None and lv.referenced.kind == K.FIELD_DECL:
        off = lv.referenced.get_field_offsetof()
        if off < 0 or lv.referenced.is_bitfield():
            return None
        base = PC.strip(kids[0])
        if base is None:
            return None
        if canon(base.type).kind == TK.POINTER:
            pt = canon(canon(base.type).get_pointee())
            return (pt, off // 8) if pt.kind == TK.RECORD and pt.get_size() > 0 else None
        b = extent(base, env)
        return None if b is None else (b[0], b[1] + off // 8)
    if lv.kind == K.ARRAY_SUBSCRIPT_EXPR and len(kids) == 2:
        base = PC.strip(kids[0])
        idx = re.fullmatch(r"0[xX][0-9A-Fa-f]+|\d+", PC.text_of(kids[1]))
        if base is None or not idx or canon(base.type).kind not in ARRAYS:
            return None
        b = extent(base, env)
        return None if b is None else (b[0], b[1] + int(idx.group(0), 0) * canon(canon(base.type).element_type).get_size())
    if lv.kind == K.UNARY_OPERATOR and PC.unary_op(lv) == "*" and kids:
        pt = canon(canon(PC.strip(kids[0]).type).get_pointee()) if canon(PC.strip(kids[0]).type).kind == TK.POINTER else None
        return (pt, 0) if pt is not None and pt.kind == TK.RECORD and pt.get_size() > 0 else None
    return None


def designate(e, env, lay):
    """What object a pointer argument designates, or None when unknown: dict(cls, host, retail, whole, T, roots).
    host is the number of bytes from the designated address to the end of the object it lives in (a member of a local struct: the rest of the struct);
    an object behind a pointer is the pointee record (the pointer's own extent is not known)."""
    e = PC.strip(e)
    if e is None:
        return None
    t = canon(e.type)
    if e.kind == K.UNARY_OPERATOR and PC.unary_op(e) == "&":
        kids = list(e.get_children())
        lv = PC.strip(kids[0]) if kids else None
        if lv is None:
            return None
    elif t.kind in ARRAYS and e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        lv = e
    elif t.kind == TK.POINTER and e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        pt = canon(t.get_pointee())
        if pt.kind != TK.RECORD or pt.get_size() <= 0:
            return None
        cls = PC.addr_class(e, env)
        for x in cls:
            if isinstance(x, tuple) and x[0] == "p":       # a view of what a `void *` / `u8 *` parameter points at: the callers' objects are checked through the wrapper edge
                pt0 = canon(canon(env.ptypes[x[1]]).get_pointee()) if canon(env.ptypes[x[1]]).kind == TK.POINTER else None
                if pt0 is None or pt0.kind != TK.RECORD:
                    return None
        return dict(cls="ptr", host=pt.get_size(), retail=lay.retail_size(pt), whole=False, T=pt.spelling.replace("struct ", ""), roots=PC._cls(cls))
    else:
        return None
    lt = canon(lv.type)
    if lt.kind in (TK.INCOMPLETEARRAY, TK.VARIABLEARRAY, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO) or lt.get_size() <= 0:
        return None
    ex = extent(lv, env)
    if ex is None:
        return None
    root, off = ex
    if isinstance(root, ci.Cursor):
        rt = canon(root.type)
        cls = "static" if PC.is_static_var(root) else "local"
        if rt.kind in (TK.INCOMPLETEARRAY, TK.VARIABLEARRAY) or rt.get_size() <= 0:
            return None
        if rt.kind == TK.POINTER:                 # `*p` would have been a deref; a pointer variable itself is not an object of its target's size
            return None
    else:
        rt, cls = root, "ptr"
    total = rt.get_size()
    if total > SIZE_CAP:
        return None
    retail = lay.retail_size(rt) if off == 0 else None
    return dict(cls=cls, host=total - off, retail=retail, whole=(off == 0 and rt.get_size() == lt.get_size()), T=rt.spelling.replace("struct ", ""),
                roots=PC._cls(PC.lval_root(lv, env)[0]))


def analyse_function(fd, rel, lay, facts):
    name = fd.spelling
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if body is None:
        return
    env = PC.Env(fd)
    env.ptypes = {i: a.type for i, a in enumerate(fd.get_arguments())}
    for p, i in env.params.items():
        env.derived[p] = {("p", i)}
    nodes, stack = [], [body]
    while stack:
        c = stack.pop()
        nodes.append(c)
        stack.extend(reversed(list(c.get_children())))
    # local pointer variables take the classes of what they are assigned (as padcopy_audit does), so `p = &loc; f(p)` designates loc
    assigns = []
    for c in nodes:
        if c.kind == K.VAR_DECL and canon(c.type).kind == TK.POINTER:
            init = [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
            if init:
                assigns.append((c.spelling, init[-1]))
        elif c.kind == K.BINARY_OPERATOR and PC.binop(c) == "=":
            kids = list(c.get_children())
            lhs = PC.strip(kids[0]) if kids else None
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and canon(lhs.type).kind == TK.POINTER:
                assigns.append((lhs.spelling, kids[1]))
    for _ in range(6):
        changed = False
        for lhs, rhs in assigns:
            cls = PC.addr_class(rhs, env)
            cur = env.derived.setdefault(lhs, set())
            if not cls <= cur:
                cur |= cls
                changed = True
        if not changed:
            break

    def sink(i, size, how, line):
        facts["sinks"].append(dict(fn=name, i=i, host=size[0], retail=size[1], how=how, file=rel, line=line))

    for c in nodes:
        k = c.kind
        if k == K.BINARY_OPERATOR and PC.binop(c) == "=":
            kids = list(c.get_children())
            if len(kids) == 2 and canon(kids[0].type).kind == TK.RECORD and canon(kids[0].type).get_size() > 0:
                i = deref_param(kids[1], env)
                if i is not None:
                    t = canon(kids[0].type)
                    sink(i, (t.get_size(), lay.retail_size(t)), "record assignment", c.location.line)
        elif k == K.VAR_DECL and canon(c.type).kind == TK.RECORD and canon(c.type).get_size() > 0:
            init = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
            i = deref_param(init[-1], env) if init else None
            if i is not None:
                t = canon(c.type)
                sink(i, (t.get_size(), lay.retail_size(t)), "record initialiser", c.location.line)
        elif k == K.CALL_EXPR:
            kids = list(c.get_children())
            ce = PC.strip(kids[0]) if kids else None
            if ce is None or ce.kind != K.DECL_REF_EXPR or ce.referenced is None or ce.referenced.kind != K.FUNCTION_DECL:
                continue
            callee, args = ce.spelling, kids[1:]
            if callee in COPIERS:
                d_i, s_i, n_i = COPIERS[callee]
                if len(args) <= n_i:
                    continue
                size = size_arg(args[n_i], lay)
                if size is None:
                    continue
                i = param_root(args[s_i], env)
                if i is not None:
                    sink(i, size, "%s of %s" % (callee, PC.text_of(args[n_i])), c.location.line)
                    continue
                dd = designate(args[s_i], env, lay)
                if dd is not None and dd["whole"] and dd["cls"] in ("local", "static") and dd["host"] < size[0]:
                    facts["calls"].append(dict(fn=name, file=rel, line=c.location.line, callee=callee, j=s_i, arg=PC.text_of(args[s_i]), obj=dd,
                                               need=size, direct=True))
                continue
            for j, a in enumerate(args):
                i = param_root(a, env)
                if i is not None:
                    facts["wraps"].append((name, i, callee, j))      # a wrapper; the parameter's own record type is also an object of known size
                dd = designate(a, env, lay)
                if dd is not None:
                    facts["calls"].append(dict(fn=name, file=rel, line=c.location.line, callee=callee, j=j, arg=PC.text_of(a), obj=dd, need=None, direct=False))


def extract(tu, path, text=None):
    facts = {"sinks": [], "wraps": [], "calls": [], "errors": 0, "first_error": "", "unit": C.rel(path) or path}
    errs = [d for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error]
    facts["errors"] = len(errs)
    facts["first_error"] = "%s:%d: %s" % (C.rel(errs[0].location.file.name) or errs[0].location.file.name, errs[0].location.line, errs[0].spelling) if errs and errs[0].location.file else (
        errs[0].spelling if errs else "")
    if C.rel(path) is None:
        return facts
    lay = Retail(path, text)
    for k in tu.cursor.get_children():
        loc = k.location
        if loc.file is None or C.rel(loc.file.name) is None:
            continue
        r = C.rel(loc.file.name)
        if k.kind == K.FUNCTION_DECL and k.is_definition() and not r.startswith("build/"):
            analyse_function(k, r, lay, facts)
    return facts


def file_scan(tu, path):
    return extract(tu, path)


def scan_text(path, text):
    """The facts of `text` standing for the file `path` (an absolute path under the tree): libclang reads the text, the includes are the tree's."""
    tu = ci.Index.create().parse(path, args=C.ARGS, unsaved_files=[(path, text)])
    return extract(tu, path, text)


# ------------------------------------------------------------------------------------------------------------ the join

def join(results):
    sinks = {}                          # (function, parameter) -> (host, retail, how)
    wraps, calls, broken = [], [], []
    for r in results:
        if r.get("errors"):
            broken.append((r.get("unit", "?"), r["errors"], r["first_error"]))
        for s in r["sinks"]:
            cur = sinks.get((s["fn"], s["i"]))
            if cur is None or s["host"] > cur[0]:
                sinks[(s["fn"], s["i"])] = (s["host"], s["retail"], s["how"], s["file"], s["line"])
        wraps.extend(r["wraps"])
        calls.extend(r["calls"])
    for _ in range(12):                 # a wrapper copies what the function it passes the parameter to copies
        n0 = len(sinks)
        grew = False
        for fn, i, callee, j in wraps:
            s = sinks.get((callee, j))
            if s is not None:
                cur = sinks.get((fn, i))
                if cur is None or s[0] > cur[0]:
                    sinks[(fn, i)] = (s[0], s[1], "via %s" % callee, s[3], s[4])
                    grew = True
        if len(sinks) == n0 and not grew:
            break
    rows, dedup, unknown, checked = [], {}, 0, 0
    for c in calls:
        if c["direct"]:
            need = c["need"]
            via = c["callee"]
        else:
            s = sinks.get((c["callee"], c["j"]))
            if s is None:
                continue
            need, via = (s[0], s[1]), "%s (%s)" % (c["callee"], s[2])
        checked += 1
        o = c["obj"]
        if o["host"] >= need[0]:
            continue
        rank = "high" if o["cls"] in ("local", "static") else "med"
        retail_short = o["retail"] is not None and need[1] is not None and o["retail"] < need[1]
        if retail_short and o["cls"] != "local":      # a static or a record behind a pointer: the neighbours are the same objects on the console; a local's are stack garbage, which differs per run
            rank = "low"
        retail_note = ("retail has the shortfall too (object %#x < copy %#x): the console over-reads the same way%s" % (
            o["retail"], need[1], "" if o["cls"] != "local" else ", but behind a local that is stack garbage, different per run: the row stays")) if retail_short else (
            "widening only: the object is retail's size or its retail size is unknown (object %s, retail copy %s)" % (
                ("%#x" % o["retail"]) if o["retail"] is not None else "?", ("%#x" % need[1]) if need[1] is not None else "?"))
        key = "%s#%d|%s" % (c["callee"], c["j"], c["arg"])
        row = dict(rank=rank, file=c["file"], line=c["line"], fn=c["fn"], callee=c["callee"], arg=c["arg"], T=o["T"], objcls=o["cls"], key=key,
                   host_size=o["host"], retail_size=o["retail"], need_host=need[0], need_retail=need[1], why=None, verdict=None,
                   msg="`%s` is %s `%s` of %#x host bytes (retail %s); %s copies %#x (retail %s): %s" % (
                       c["arg"], {"local": "a local", "static": "a static", "ptr": "memory behind a pointer"}[o["cls"]], o["T"], o["host"],
                       ("%#x" % o["retail"]) if o["retail"] is not None else "?", via, need[0], ("%#x" % need[1]) if need[1] is not None else "?", retail_note))
        full = "%s|%s|%s" % (row["file"], row["fn"], key)
        if full in dedup:
            dedup[full]["lines"].append(row["line"])
            continue
        row["lines"] = [row["line"]]
        dedup[full] = row
        rows.append(row)
    return rows, dict(broken=broken, sinks=len(sinks), sink_set=sorted(sinks), calls=len(calls), checked=checked)


def apply_triage(rows, entries):
    used = set()
    for r in rows:
        for i, e in enumerate(entries):
            if e["file"] == r["file"] and e["fn"] == r["fn"] and e["key"] in (r["key"], "%s|%s|%s" % (r["file"], r["fn"], r["key"])):
                r["verdict"], r["why"], r["rank_open"] = e["verdict"], e["why"], r["rank"]
                r["rank"] = "triaged"
                used.add(i)
    return [e for i, e in enumerate(entries) if i not in used]


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        for f in ("file", "fn", "key", "verdict", "why"):
            if not e.get(f):
                sys.exit("%s: an entry without `%s`: %s" % (path, f, e))
        if e["verdict"] not in ("harmless", "fixed", "held"):
            sys.exit("%s: verdict must be harmless / fixed / held: %s" % (path, e))
    return out


def show(rows, stale, stats, all_=False):
    order = {"high": 0, "med": 1, "low": 2, "triaged": 3}
    for r in sorted(rows, key=lambda r: (order[r["rank"]], r["file"], r["line"])):
        if r["rank"] in ("triaged", "low") and not all_:
            continue
        print("[%s] P-font %s:%d %s: %s" % (r["rank"].upper(), r["file"], r["line"], r["fn"], r["msg"]))
        if r["why"]:
            print("    %s: %s" % (r["verdict"], r["why"]))
    for e in stale:
        print("stale triage entry (no row): %s %s %s" % (e["file"], e["fn"], e["key"]))
    for unit, count, first in stats.get("broken", []):
        print("PARSE ERRORS %s: %d error diagnostic(s), first %s (a function libclang dropped is a call site nobody saw)" % (unit, count, first))
    n = lambda k: sum(1 for r in rows if r["rank"] == k)
    print("%d row(s): %d high, %d med, %d low, %d triaged; %d sink parameter(s) (copied whole), %d call site(s) with a designated object, %d of them reach a sink" % (
        len(rows), n("high"), n("med"), n("low"), n("triaged"), stats["sinks"], stats["calls"], stats["checked"]))


# -------------------------------------------------------------------------------------------------------------- selftest

PRE = """
typedef unsigned long size_t; void *memcpy(void *, const void *, size_t); void *fn_80008BA8(void *, const void *, unsigned);
typedef struct Big { int a[20]; void *p[2]; } Big;           /* 0x58 + 16 on LP64 */
typedef struct Small { int a[22]; } Small;                    /* 0x58 */
typedef struct SmallTail { int a[22]; void *host_tail_[2]; } SmallTail;
static Big g_big, g_dst;
static Small g_small;
void sink_memcpy(const Big *p) { memcpy(&g_dst, p, sizeof(Big)); }
void sink_w80(const Big *p) { fn_80008BA8(&g_dst, p, sizeof(Big)); }
void sink_assign(const Big *p) { g_dst = *p; }
void sink_init(const Big *p) { Big l = *p; g_dst = l; }
void wrap(void *x) { sink_memcpy(x); }
void wrap2(void *x, int n) { wrap(x); }
void sink_lit(const void *p) { memcpy(&g_dst, p, 0x68); }
void sink_part(const Big *p) { memcpy(&g_dst, p, 4); }
void use_local(void) { Small l; wrap(&l); }
void use_local_cast(void) { Small l; wrap2((Big *)(void *)&l, 1); }
void use_local_ok(void) { SmallTail l; wrap(&l); }
void use_big_ok(void) { Big l; wrap(&l); }
void use_static(void) { sink_memcpy((const Big *)&g_small); }
void use_array(void) { Small a[1]; sink_assign((Big *)a); }
void use_array_big(void) { Small a[3]; sink_assign((Big *)a); }
void use_array_elem(void) { Small a[2]; sink_assign((Big *)&a[1]); }
void use_array_elem_room(void) { Small a[3]; sink_assign((Big *)&a[1]); }
void use_ptr(Small *p) { sink_init((Big *)p); }
void use_voidp(void *p) { sink_init(p); }
void use_lit(void) { Small l; sink_lit(&l); }
void use_part(void) { Small l; sink_part((Big *)&l); }
void use_w80(void) { Small l; sink_w80((Big *)&l); }
void use_direct(void) { Small l; memcpy(&g_dst, &l, sizeof(Big)); }
void use_direct_ok(void) { Small l; memcpy(&g_dst, &l, sizeof(Small)); }
void use_direct_member(Big *b) { memcpy(&g_dst, &b->a[2], sizeof(Big)); }
void use_ptrvar(void) { Small l; Small *q = &l; wrap(q); }
typedef struct Holder { int pre[4]; Small s; int post[8]; } Holder;
typedef struct Tiny { int a[3]; } Tiny;
void use_member_room(void) { Holder h; wrap(&h.s); }
void use_member_short(void) { Holder h; sink_init((Big *)&h.s.a[10]); }
void use_member_idx(Holder *hh, int i) { Holder h; sink_assign((Big *)&h.pre[i]); }
void use_ptr_member(Tiny *t) { sink_assign((Big *)&t->a[1]); }
void use_retail_short(void) { Tiny l; wrap(&l); }
static Tiny g_tiny;
void use_retail_short_static(void) { wrap(&g_tiny); }
void viewer(void *arg) { Small *o = arg; sink_init((Big *)o); }
void use_alias_caller(void) { Small l; viewer(&l); }
"""


def selftest():
    ok_all, results = True, []

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    fake = str(C.ROOT / "src" / "_fontpacket_selftest.c")
    rows, stats = join([scan_text(fake, PRE)])
    by = {}
    for r in rows:
        by.setdefault(r["fn"], []).append(r)
    rk = lambda f: by.get(f, [{}])[0].get("rank")
    case("a local passed to a memcpy sink through two wrappers (void * parameters): high", rk("use_local") == "high" and rk("use_local_cast") == "high", sorted(by))
    case("a local that ends with the host tail, a local as big as the copy: no row", "use_local_ok" not in by and "use_big_ok" not in by, sorted(by))
    case("a static smaller than the copy, a local array and its last element: high; an element with room behind it: no row", rk("use_static") == "high" and rk("use_array") == "high" and rk("use_array_elem") == "high" and "use_array_big" not in by and "use_array_elem_room" not in by, sorted(by))
    case("a pointer to a smaller record: med; a void pointer: no row (unknown size)", rk("use_ptr") == "med" and "use_voidp" not in by, sorted(by))
    case("the record assignment, the record initialiser, the literal size and fn_80008BA8 are sinks",
         {"sink_assign", "sink_init", "sink_lit", "sink_w80"} <= {fn for fn, _ in stats["sink_set"]} and rk("use_lit") == "high" and rk("use_w80") == "high", stats["sink_set"])
    case("a copy of 4 bytes is not a whole-record sink", "use_part" not in by, sorted(by))
    case("memcpy(&d, &local, sizeof(Big)) with a smaller local: high; with its own size: no row; from a member (extent unknown): no row",
         rk("use_direct") == "high" and "use_direct_ok" not in by and "use_direct_member" not in by, sorted(by))
    case("a local pointer variable of a smaller record: med (the pointee may be an element of something bigger)", rk("use_ptrvar") == "med", sorted(by))
    case("a member with room behind it in its struct (the rest of the struct is 0x68 or more): no row; one close to the end: high",
         "use_member_room" not in by and rk("use_member_short") == "high", sorted(by))
    case("a variable index hides the extent: no row; a member through a pointer is read as the pointee record: med", "use_member_idx" not in by and rk("use_ptr_member") == "med", sorted(by))
    case("a static smaller than the copy on retail too is `low` (not counted); a local like it stays high (stack garbage differs per run)",
         rk("use_retail_short_static") == "low" and rk("use_retail_short") == "high", sorted(by))
    case("a local view `o = arg` of a void * parameter is no object (no row in viewer), the parameter is a sink, so the caller's local is a high row",
         "viewer" not in by and rk("use_alias_caller") == "high", sorted(by))
    r0 = [dict(by["use_local"][0])]
    stale = apply_triage(r0, [dict(file=r0[0]["file"], fn="use_local", key=r0[0]["key"], verdict="harmless", why="selftest")])
    case("a triage entry closes its row and is not stale", r0[0]["rank"] == "triaged" and not stale, r0)
    bad = scan_text(fake, PRE + "void f_syntax(void) { Small l; wrap(&l; }\n")
    _, bstats = join([bad])
    case("a file with a parse error is listed with its first error", bstats["broken"] and bstats["broken"][0][2], bstats["broken"])
    # the pre-fix text of M-173: git show 21e979d5:src/rel/main_rel/sel_static_disp.c, with the live sprite.c and car.c for the sinks
    sd = C.ROOT / "src/rel/main_rel/sel_static_disp.c"
    try:
        pre = subprocess.run(["git", "show", "%s:src/rel/main_rel/sel_static_disp.c" % SELFTEST_REV], capture_output=True, text=True, cwd=C.ROOT, check=True).stdout
    except (subprocess.CalledProcessError, OSError) as e:
        results.append(("pre-fix sel_static_disp.c cases skipped: git show failed (%s)" % e, True, ""))
    else:
        others = [str(C.ROOT / "src/rel/main_rel" / f) for f in ("sprite.c", "car.c")]
        base = list(C.scan(others, file_scan, label="files", cache=False))
        old, _ = join(base + [scan_text(str(sd), pre)])
        hit = [r for r in old if r["file"].endswith("sel_static_disp.c") and r["rank"] == "high" and r["callee"] == "fn_1_8D3F8"]
        case("pre-fix sel_static_disp.c: fn_1_13A460 hands the 0x58-byte `loc` to fn_1_8D3F8 (copied as 0x68 by fn_1_4FC50): a high row, and one for each of the five other "
             "retail-size packets of the unit (the sweep of M-173)",
             {r["fn"] for r in hit} == {"fn_1_13A460", "fn_1_139AEC", "fn_1_139D60", "fn_1_139F18", "fn_1_13A038", "fn_1_13A654"} and all(r["host_size"] == 0x58 and r["need_host"] == 0x68 for r in hit),
             [(r["fn"], r["host_size"], r["need_host"]) for r in hit])
        new, _ = join(base + [scan_text(str(sd), sd.read_text())])
        case("current sel_static_disp.c (the structs end with FONT_PACKET_HOST_TAIL, fn_1_139D60's array is sizeof(FontDrawPacket)): no row", not [r for r in new if r["file"].endswith("sel_static_disp.c")],
             [r["msg"] for r in new if r["file"].endswith("sel_static_disp.c")])
    for name, ok, detail in results:
        print(("ok   " if ok else "FAIL ") + name + ("" if ok else "  (%s)" % (detail,)))
    print("=== %d/%d cases pass" % (sum(ok for _, ok, _ in results), len(results)))
    return ok_all


# ------------------------------------------------------------------------------------------------------------------ main

def main():
    argv = sys.argv[1:]
    if "--selftest" in argv:
        return 0 if selftest() else 1
    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--only", "--json", "--jobs", "--triage", "--text", "--as")]
    only = _only.value(argv)
    version = opt("--version")
    if version:
        if version not in PC.VERSIONS:
            print("fontpacket_audit: --version must be one of %s" % ", ".join(PC.VERSIONS), file=sys.stderr)
            return 2
        if "--regional" in argv:
            print("fontpacket_audit: --version parses the version's own files (a *_regional.c whole, as the port compiles it): drop --regional", file=sys.stderr)
            return 2
        PC.set_version(version)
        files = [str(C.ROOT / f) for f in PC.manifest_files(version)]
    else:
        files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    text_file, text_as = opt("--text"), opt("--as")
    results = []
    if text_file:
        if not text_as:
            print("fontpacket_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
            return 2
        target = str(C.ROOT / "src" / text_as)
        files = [f for f in files if f != target]
        results.append(scan_text(target, Path(text_file).read_text(errors="replace")))
    results += list(C.scan(files, file_scan, label="files", cache=True))
    rows, stats = join(results)
    stale = [] if "--no-triage" in argv else apply_triage(rows, load_triage(opt("--triage", str(TRIAGE))))
    if only:
        rows = [r for r in rows if only in r["file"]]
    show(rows, stale if not only else [], stats, "--all" in argv)
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    nopen = sum(1 for r in rows if r["rank"] in ("high", "med"))
    return 1 if nopen else 0


if __name__ == "__main__":
    sys.exit(main())
