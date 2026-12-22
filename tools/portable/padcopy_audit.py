#!/usr/bin/env python3
"""A whole-struct copy whose LP64 padding bytes nothing writes (M-169, M-161, M-147: uninitialised padding copied into a static object).

M-169 (console vs Ryujinx): `handle->input_chunks[channel] = input_chunk;` in ax_rna.c copied a local `SJCK {unsigned char *data; int len;}` into
the static AXRNA object. The local was filled by `get_chunk` (data and len only). SJCK is 8 bytes on PowerPC and 16 on LP64: the 4 bytes after
`len` and the 4 after the pointer are padding that exists only on the host and that nothing writes, so the copy moved stack garbage into a static
object that the port's net-sum detector hashes, and the garbage differs between machines. M-161 was the same with the reserved words of a
GXLightObj. The padding audits that exist (padview, padptr, shadowpad, slotwalk, copy_audit) start from a view or a slot of one object; none asks
"which bytes of this record does the SOURCE of the copy ever write".

What this audit does (libclang, aarch64 host parse like the others; `__MWERKS__` branches are not parsed, so a host-only member-wise arm makes the
row disappear; a second parse of the file as retail (powerpc, -D__MWERKS__) gives the retail layout of the same record, joined by clang USR):
  1. a COPY SITE is a struct assignment `A = B`, or `memcpy/memmove(&A, &B, sizeof(T))` whose operands point at the record T;
  2. T must have a host-only PADDING hole: a byte range that no member covers on the host and that is not a hole of the same place (same preceding
     member) on retail. Holes that both layouts have are copied by retail too (the console has the same garbage): not reported;
  3. the SOURCE must not be provably fully written. A local (automatic) record is written fully by `T x = {0}` / `{}`, by `memset(&x, 0, ...)` or by
     a whole assignment from a safe source, all BEFORE the copy; member-wise stores and handing `&x` to a callee (get_chunk(&x): unknown writes) are
     not. A by-value parameter is unsafe when some caller passes an unsafe local for it; a call result is unsafe when the callee returns an unsafe
     local (by-value arguments and returns are edges of this graph, not rows: their destination is the callee's own frame). A source that lives in
     memory (a static, a heap block, `*p`, `p->m`) is not an origin: its padding was settled where it was written (statics are zero, the allocators
     hand out zeroed blocks since M-161/M-170), so it is not reported (counted in the summary line);
  3b. memory behind a pointer of unknown origin (`*p`, `p->m` with p a parameter nobody feeds a static, or any other pointer) is not proved
     settled: its copy into a high/med destination is a `low` row (shown with --all, never counted by the exit status): the padding is what the
     allocator left there, and only the allocators fixed so far (M-161/M-166/M-170) are known to hand out zeroed blocks;
  4. the DESTINATION decides the rank: static / global object, or a member of one (`high`); a member reached through a pointer PARAMETER is `high`
     when some caller (resolved through the call chain, by function name across files) hands it the address of a static object, else `med`; a
     pointer of unknown origin is `med`; a local destination is skipped (its padding dies with the frame).
  A row is keyed `file|function|T|source-expr|dest-expr`; a triage entry is {file, fn, key, verdict, why} with `key` = `T|source-expr|dest-expr`
  (the full row key is accepted too) and verdict `harmless` (the evidence in `why`: what the bytes are and why no reader sees them), `fixed`
  or `held`; `why` is mandatory.

  python3 tools/portable/padcopy_audit.py [FILE.c ...] [--only SUBSTR] [--regional | --version GFZE01|GFZP01|GFZJ01] [--jobs N] [--all] [--strict-init] [--json OUT]
        [--triage F | --no-triage] [--rev REV] [--text FILE --as REL.c] [--no-scan-cache] [--selftest]
  --version V parse as V's host build instead of GFZE01's: V's defines and build/V/include, over the files V's manifest compiles (version_manifest.py files and arm files;
              a *_regional.c file whole, as the port compiles it). The default parse is GFZE01's, so the `#if defined(VERSION_GFZP01) && !defined(__MWERKS__)` arms of the PAL
              host are never seen; with `--version GFZP01` they are (and the PAL-only macros of the fragment units are defined). Not with --regional.
              Triage entries have no version: the entries of a file V does not compile (a USA-only file under PAL) are listed as stale
  --all       also the `low` and the triaged rows
  --strict-init   `T x = {0}` is not a whole write (C leaves the padding of an automatic object unspecified, and GCC may scalarise the local):
              the rows that only this option adds are the ones whose source is zero-initialised by a list and then filled member by member
  exit status 1 when an untriaged high or med row is shown, 0 otherwise
  --rev REV   audits the tree of a git revision (a scratch copy and a private scan cache)
  --text FILE --as REL.c   scans FILE's text as if it were src/REL.c (a pre-fix text from `git show REV:path`); the rest of the tree is the live one
  --selftest  inline cases, plus the pre-fix text of ax_rna.c (git show 9e803249~1:src/dol/adx/ax_rna.c): three `high` rows at the three stores,
              none in the current file. Exit 1 when a case fails.
A file libclang reports errors for is listed (`PARSE ERRORS file: N error diagnostic(s), first ...`, not counted by the exit status): the parse goes on after an error, but a
function it could not parse is a copy site nobody saw. The fragment units are parsed under GFZE01's defines, so a PAL-only macro (`GX_PAL_ZSCALE`) is an undeclared call there
and a `static` declaration after a non-static one is an error; the two port-replaced files (dol/os/OSLink.c, dol/av/mmu.c) are not listed.
Not seen: a record copied member by member through a loop over bytes, a copy through a function pointer (`memcpy` called by pointer), a record
copied by `T *d = &g; *d = local` where `d`'s origin is a call result (rank med), unions written through another member (a union is covered by the
union of its members), the order of a write against a copy inside a loop (the source offset decides), a callee that writes the whole record through
`&x` (counted as unknown writes: the row stays; triage it).
"""
import collections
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


# retail-only code the port replaces with host code (inline asm): libclang cannot parse it and the port does not compile it (narrow_audit.py skips the same two)
PORT_REPLACED = {"dol/os/OSLink.c", "dol/av/mmu.c"}


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv and sys.argv.index(name) + 1 < len(sys.argv) else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("PADCOPY_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="padcopy_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--triage", "--text"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, PADCOPY_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "padcopy_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "padcopy_triage.json"
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)
MEMCPY = {"memcpy", "memmove", "__builtin_memcpy", "__builtin_memmove", "__builtin___memcpy_chk", "__builtin___memmove_chk"}
MEMSET = {"memset", "__builtin_memset", "__builtin___memset_chk"}
RANGE_CAP = 8192
AXRNA_PREFIX = "9e803249~1"
OTHER, STATIC, LOCAL = "other", "static", "local"


def canon(t):
    return t.get_canonical()


# ------------------------------------------------------------------------------------------------------------ layouts

def _ranges(t, base, name, out):
    """(start, end, leaf name) of every byte a member of the canonical type `t` at `base` covers. A union covers the union of its members."""
    t = canon(t)
    if t.kind == TK.RECORD:
        for f in t.get_fields():
            off = base + f.get_field_offsetof() // 8
            if f.is_bitfield():
                bit = f.get_field_offsetof()
                out.append((base + bit // 8, base + (bit + max(1, f.get_bitfield_width()) - 1) // 8 + 1, name + f.spelling))
            else:
                _ranges(f.type, off, name + f.spelling + ".", out)
    elif t.kind == TK.CONSTANTARRAY:
        et = canon(t.element_type)
        n, es = t.element_count, et.get_size()
        if es <= 0 or n * 4 > RANGE_CAP or len(out) > RANGE_CAP:
            out.append((base, base + t.get_size(), name.rstrip(".") + "[]"))    # coarse: a very large array is not walked
            return
        for i in range(n):
            _ranges(et, base + i * es, "%s[%d]." % (name.rstrip("."), i), out)
    else:
        size = t.get_size()
        if size > 0:
            out.append((base, base + size, name.rstrip(".")))


def holes(t):
    """The padding of a record type: {anchor: bytes}, anchor = the member that ends where the hole starts ("<start>" for the first byte).
    Gaps are counted per anchor (not as a total), so that a hole that moved between layouts is a different hole."""
    out = []
    _ranges(t, 0, "", out)
    out.sort()
    size = canon(t).get_size()
    res, at, last = {}, 0, "<start>"
    for s, e, n in out:
        if s > at:
            res[last] = res.get(last, 0) + s - at
        if e > at:
            at, last = e, n
    if size > at:
        res[last] = res.get(last, 0) + size - at
    return res


def host_only(host, retail):
    """The host-only part of the holes: {anchor: bytes} where the host hole is wider than the retail one at the same anchor."""
    return {a: n - (retail or {}).get(a, 0) for a, n in host.items() if n - (retail or {}).get(a, 0) > 0}


class Layouts:
    """Host holes of record types (the host TU) and the retail holes of the same record (the retail parse of the file, by clang USR)."""

    def __init__(self, path, text):
        self.path, self.text = path, text
        self._ppc = None
        self._memo = {}

    def _retail_index(self):
        if self._ppc is None:
            self._ppc = {}
            args = C.ppc_args() + ["-D__MWERKS__", "-Wno-everything", "-I", str(Path(self.path).resolve().parent)]
            kw = {"unsaved_files": [(self.path, self.text)]} if self.text is not None else {}
            tu = ci.Index.create().parse(self.path, args=args, **kw)
            for c in tu.cursor.get_children():
                if c.kind in (K.STRUCT_DECL, K.UNION_DECL) and c.is_definition():
                    self._ppc.setdefault(c.get_usr(), c.type)
                elif c.kind == K.TYPEDEF_DECL:
                    d = canon(c.underlying_typedef_type).get_declaration()
                    if d.kind in (K.STRUCT_DECL, K.UNION_DECL):
                        self._ppc.setdefault(d.get_usr(), canon(c.underlying_typedef_type))
        return self._ppc

    def of(self, t):
        """(host-only holes {anchor: bytes}, host size, retail size or None) of the record type t."""
        t = canon(t)
        usr = t.get_declaration().get_usr()
        key = usr or t.spelling
        if key in self._memo:
            return self._memo[key]
        h = holes(t)
        res = (None, t.get_size(), None)
        if h:
            rt = self._retail_index().get(usr) if usr else None
            res = (host_only(h, holes(rt) if rt is not None else {}), t.get_size(), rt.get_size() if rt is not None else None)
        self._memo[key] = res
        return res


# ---------------------------------------------------------------------------------------------------------- AST helpers

def strip(c):
    """Parentheses, implicit and explicit casts down to the meaningful operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = [k for k in c.get_children() if k.kind != K.TYPE_REF]
        if not kids:
            break
        c = kids[-1]
    return c


def unary_op(c):
    toks = [t.spelling for t in c.get_tokens()]
    for t in (toks[:1] + toks[-1:]):
        if t in ("++", "--", "&", "*", "-", "!", "~"):
            return t
    return None


def binop(c):
    try:
        return {"Assign": "=", "Add": "+", "Sub": "-"}.get(c.binary_operator.name, c.binary_operator.name)
    except Exception:    # noqa: BLE001 - an older binding without binary_operator
        return None


def text_of(c):
    """The tokens of an expression, joined so that two words never touch: the stable spelling of a row key."""
    out = []
    for t in c.get_tokens():
        s = t.spelling
        if out and re.match(r"\w", s) and re.match(r"\w", out[-1][-1]):
            out.append(" ")
        out.append(s)
    res = "".join(out) or "<macro expression>"
    return res if len(res) <= 160 else res[:157] + "..."       # a macro can stretch an extent over a whole generated unit


def is_static_var(r):
    sc = r.storage_class.name if r.storage_class else "NONE"
    if sc == "STATIC":
        return True
    p = r.semantic_parent
    return not (p is not None and p.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT)) and r.kind == K.VAR_DECL


def var_key(r):
    return "%s@%d" % (r.spelling, r.location.line)


class Env:
    """Per-function facts the classifiers read: parameter indexes and the classes of local pointer variables."""

    def __init__(self, fd):
        self.params = {a.spelling: i for i, a in enumerate(fd.get_arguments())}
        self.derived = {}                 # pointer variable (parameters included) -> set of classes


def addr_class(e, env):
    """The classes of the object a pointer-valued expression points at: `static`, `local`, ("p", i) for the i-th parameter, `other`."""
    e = strip(e)
    if e is None:
        return {OTHER}
    k, t = e.kind, canon(e.type)
    if k == K.DECL_REF_EXPR:
        r = e.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return {OTHER}
        if t.kind in ARRAYS:
            return {STATIC if is_static_var(r) else LOCAL}
        if t.kind == TK.POINTER:
            if r.kind == K.PARM_DECL or not is_static_var(r):
                return set(env.derived.get(r.spelling, {OTHER}))
        return {OTHER}
    if k == K.UNARY_OPERATOR and unary_op(e) == "&":
        kids = list(e.get_children())
        return lval_root(kids[0], env)[0] if kids else {OTHER}
    if k == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
        out = set()
        for kid in e.get_children():
            if canon(kid.type).kind in (TK.POINTER,) + ARRAYS:
                out |= addr_class(kid, env)
        return out or {OTHER}
    if k == K.CONDITIONAL_OPERATOR:
        kids = list(e.get_children())
        return (addr_class(kids[1], env) | addr_class(kids[2], env)) if len(kids) == 3 else {OTHER}
    if t.kind in ARRAYS and k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        return lval_root(e, env)[0]
    return {OTHER}


def lval_root(e, env):
    """(classes of the object an lvalue lives in, root variable cursor when the path has no pointer dereference)."""
    e = strip(e)
    if e is None:
        return {OTHER}, None
    k = e.kind
    kids = list(e.get_children())
    if k == K.DECL_REF_EXPR:
        r = e.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return {OTHER}, None
        return {STATIC if is_static_var(r) else LOCAL}, r
    if k == K.MEMBER_REF_EXPR and kids:
        base = strip(kids[0])
        if base is None:
            return {OTHER}, None
        if canon(base.type).kind == TK.POINTER:
            return addr_class(base, env), None
        return lval_root(base, env)
    if k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) >= 2:
        base = strip(kids[0])
        if base is not None and canon(base.type).kind in ARRAYS:
            return lval_root(base, env)
        return addr_class(base, env), None
    if k == K.UNARY_OPERATOR and unary_op(e) == "*" and kids:
        return addr_class(kids[0], env), None
    if k == K.COMPOUND_LITERAL_EXPR:
        return {LOCAL}, None
    return {OTHER}, None


def only_zero_tokens(c):
    """An initialiser list that spells nothing but zeros (`{0}`, `{}`, `{{0}, 0}`): every byte of the object is zero. C does not promise it
    for the padding of an automatic object (GCC may scalarise the local and never write it): `--strict-init` does not take the list for a write."""
    return "--strict-init" not in sys.argv and all(t.spelling in ("{", "}", "0", ",") for t in c.get_tokens())


def holds_record(t):
    """The type is a record or a (multi-dimensional) array of records."""
    t = canon(t)
    while t.kind == TK.CONSTANTARRAY:
        t = canon(t.element_type)
    return t.kind == TK.RECORD


def classify_src(e, env, fn):
    """Where the bytes of a record-valued expression come from:
    ("zero",) fully written; ("mem",) a memory object, not an origin; ("list",) an initialiser list or literal with data;
    ("local", key) / ("param", fn, i) a local record or a by-value parameter; ("call", callee)."""
    e = strip(e)
    if e is None:
        return ("mem",)
    k = e.kind
    if k in (K.INIT_LIST_EXPR, K.COMPOUND_LITERAL_EXPR):
        return ("zero",) if only_zero_tokens(e) else ("list",)
    if k == K.CALL_EXPR:
        kids = list(e.get_children())
        ce = strip(kids[0]) if kids else None
        if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None and ce.referenced.kind == K.FUNCTION_DECL:
            return ("call", ce.spelling)
        return ("mem",)
    if k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        roots, var = lval_root(e, env)
        if roots == {LOCAL} and var is not None:
            if var.kind == K.PARM_DECL:
                return ("param", fn, env.params.get(var.spelling, -1))
            return ("local", var_key(var))
    return ("mem",)


# ------------------------------------------------------------------------------------------------------------ extraction

def analyse_function(fd, rel, lay, facts):
    name = fd.spelling
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if body is None:
        return
    env = Env(fd)
    for p, i in env.params.items():
        env.derived[p] = {("p", i)}
    nodes, stack = [], [body]
    while stack:
        c = stack.pop()
        nodes.append(c)
        stack.extend(reversed(list(c.get_children())))
    # classes of the local pointer variables: assignments and initialisers, to a fixpoint
    assigns = []
    for c in nodes:
        if c.kind == K.VAR_DECL and canon(c.type).kind == TK.POINTER:
            init = [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
            if init:
                assigns.append((c.spelling, init[-1]))
        elif c.kind == K.BINARY_OPERATOR and binop(c) == "=":
            kids = list(c.get_children())
            lhs = strip(kids[0]) if kids else None
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and canon(lhs.type).kind == TK.POINTER:
                assigns.append((lhs.spelling, kids[1]))
    for _ in range(6):
        changed = False
        for lhs, rhs in assigns:
            cls = addr_class(rhs, env)
            cur = env.derived.setdefault(lhs, set())
            if not cls <= cur:
                cur |= cls
                changed = True
        if not changed:
            break
    locs = facts["locals"].setdefault(name, {})

    def event(var, off, src):
        locs.setdefault(var_key(var), []).append((off, src))

    def lay_of(t):
        t = canon(t)
        return lay.of(t) if t.kind == TK.RECORD else (None, 0, None)

    for c in nodes:
        k = c.kind
        if k == K.VAR_DECL and holds_record(c.type) and not is_static_var(c):
            kids = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
            if canon(c.type).kind != TK.RECORD:     # an array: its size expressions are children too, only a list initialises it
                kids = [x for x in kids if x.kind == K.INIT_LIST_EXPR]
            if kids:
                init = kids[-1]
                src = ("zero",) if init.kind == K.INIT_LIST_EXPR and only_zero_tokens(init) else (
                    None if init.kind == K.INIT_LIST_EXPR else classify_src(init, env, name))
                if src is not None:
                    event(c, c.location.offset, src)
        elif k == K.BINARY_OPERATOR and binop(c) == "=":
            kids = list(c.get_children())
            if len(kids) != 2 or canon(kids[0].type).kind != TK.RECORD:
                continue
            lhs, rhs = strip(kids[0]), kids[1]
            src = classify_src(rhs, env, name)
            if lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None and lhs.referenced.kind == K.VAR_DECL \
                    and not is_static_var(lhs.referenced):
                event(lhs.referenced, c.location.offset, src)      # a whole write of a local
            ho, size, rsize = lay_of(kids[0].type)
            if not ho:
                continue
            facts["seen"] += 1
            if src == ("zero",):
                skip(facts, "source is a zero initialiser")
                continue
            if src == ("mem",):
                scls = lval_root(rhs, env)[0] if strip(rhs).kind != K.CALL_EXPR else set()
                if scls <= {STATIC, LOCAL}:        # a static object, or no object at all: settled where it was written
                    skip(facts, "source lives in a static object (padding settled where it was written)")
                    continue
                src = ("memptr",)
            facts["copies"].append(dict(file=rel, line=c.location.line, fn=name, kind="assign", T=canon(kids[0].type).spelling.replace("struct ", ""),
                                        src=src, off=c.location.offset, srctext=text_of(kids[1]), dsttext=text_of(kids[0]),
                                        dst=_cls(lval_root(kids[0], env)[0]), holes=ho, size=size, rsize=rsize,
                                        scls=_cls(lval_root(rhs, env)[0]) if src == ("memptr",) else []))
        elif k == K.RETURN_STMT:
            kids = list(c.get_children())
            if kids and canon(kids[0].type).kind == TK.RECORD and lay_of(kids[0].type)[0]:
                facts["rets"].setdefault(name, []).append((c.location.offset, classify_src(kids[0], env, name)))
        elif k == K.CALL_EXPR:
            kids = list(c.get_children())
            ce = strip(kids[0]) if kids else None
            if ce is None or ce.kind != K.DECL_REF_EXPR:
                continue
            callee, args = ce.spelling, kids[1:]
            if callee in MEMSET and len(args) >= 2:
                roots, var = obj_of(args[0], env)
                if var is not None and var.kind == K.VAR_DECL and roots == {LOCAL}:
                    event(var, c.location.offset, ("zero",) if re.fullmatch(r"0|'\\0'|0x0+", text_of(args[1])) else ("mem",))
                continue
            if callee in MEMCPY and len(args) >= 3:
                _memcpy(c, args, env, name, rel, lay, facts, event)
                continue
            rec = []
            for a in args:
                at = canon(a.type)
                cls = _cls(addr_class(a, env)) if at.kind in (TK.POINTER,) + ARRAYS else None
                byval = None
                if at.kind == TK.RECORD and lay_of(a.type)[0]:
                    byval = classify_src(a, env, name)
                rec.append((cls, byval))
            if any(c2 or b for c2, b in rec):
                facts["calls"].append(dict(fn=name, callee=callee, args=rec, off=c.location.offset))


def obj_of(e, env):
    """(classes, root variable) of the object a pointer argument designates: `&x` and an array name designate the variable; any other
    pointer value (a parameter, a local pointer) designates memory whose origin is not this function's business (no variable)."""
    e = strip(e)
    if e is not None and e.kind == K.UNARY_OPERATOR and unary_op(e) == "&":
        kids = list(e.get_children())
        return lval_root(kids[0], env) if kids else ({OTHER}, None)
    if e is not None and canon(e.type).kind in ARRAYS:
        return lval_root(e, env)
    return addr_class(e, env), None


def _cls(s):
    return sorted(("p%d" % x[1]) if isinstance(x, tuple) else x for x in s)


def whole_size(arg, host, retail):
    """True when the size argument of a memcpy copies the whole record: a `sizeof(...)` and nothing else, or the literal host / retail size."""
    toks = [t.spelling for t in arg.get_tokens()]
    if toks and toks[0] == "sizeof":
        return not any(t in ("+", "-", "*", "/", "offsetof", "__builtin_offsetof") for t in toks[1:])
    return len(toks) == 1 and re.fullmatch(r"0[xX][0-9A-Fa-f]+|\d+", toks[0]) is not None and int(toks[0], 0) in (host, retail)


def _memcpy(c, args, env, fn, rel, lay, facts, event):
    """memcpy/memmove of a whole record: the pointee type of either side, a size that is sizeof the record."""
    dst, src = args[0], args[1]
    rt = None
    for a in (dst, src):
        e = strip(a)
        t = canon(e.type) if e is not None else None
        if t is None:
            continue
        el = t.get_pointee() if t.kind == TK.POINTER else (canon(t.element_type) if t.kind in ARRAYS else None)
        if el is not None and canon(el).kind == TK.RECORD:
            rt = canon(el)
            break
    if rt is None:
        return
    ho, size, rsize = lay.of(rt)
    droots, dvar = obj_of(dst, env)
    sroots, svar = obj_of(src, env)
    if sroots == {LOCAL} and svar is not None:
        sd = ("param", fn, env.params.get(svar.spelling, -1)) if svar.kind == K.PARM_DECL else ("local", var_key(svar))
    else:
        sd = ("mem",)
    if dvar is not None and dvar.kind == K.VAR_DECL and droots == {LOCAL} and whole_size(args[2], size, rsize):
        event(dvar, c.location.offset, sd)       # a whole write of a local from `src`
    if not ho or not whole_size(args[2], size, rsize):
        return
    facts["seen"] += 1
    if sd == ("mem",):
        if sroots <= {STATIC, LOCAL}:
            skip(facts, "source lives in a static object (padding settled where it was written)")
            return
        sd = ("memptr",)
    facts["copies"].append(dict(file=rel, line=c.location.line, fn=fn, kind="memcpy", T=rt.spelling.replace("struct ", ""), src=sd, off=c.location.offset,
                                srctext=text_of(src), dsttext=text_of(dst), dst=_cls(droots), holes=ho, size=size, rsize=rsize,
                                scls=_cls(sroots) if sd == ("memptr",) else []))


VERSIONS = ("GFZE01", "GFZP01", "GFZJ01")


def set_version(version):
    """parse as `version`'s host build: its defines and build/<version>/include in place of GFZE01's (in place: the scan workers fork from this process). Without it the
    `#if defined(VERSION_GFZP01) && !defined(__MWERKS__)` arms of the PAL host are never parsed, so a copy site written there is never seen."""
    old_inc = ["-I", str(C.ROOT / "build/GFZE01/include")]
    old_def = C.portflags.version_defines("GFZE01", declspec=False)
    args = list(C.ARGS)
    i = next(k for k in range(len(args)) if args[k:k + 2] == old_inc)
    args[i + 1] = str(C.ROOT / "build" / version / "include")
    assert args[-len(old_def):] == old_def, "the version defines are not the tail of the parse flags"
    args[-len(old_def):] = C.portflags.version_defines(version, declspec=False)
    C.ARGS[:] = args


def manifest_files(version):
    """src-relative C files `version`'s host build compiles (version_manifest.py: files and arm files, no asm units), a *_regional.c file whole as the port compiles it"""
    sys.path.insert(0, str(HERE))
    import version_manifest as vm
    versions, units, frags = vm.load()
    man, _problems = vm.build(versions, units, frags)
    v = man["versions"][version]
    return sorted({"src/" + r["file"] for r in list(v["files"]) + list(v["arm_files"]) if r.get("kind") != "asm" and r["file"].endswith(".c") and (C.ROOT / "src" / r["file"]).exists()})


def skip(facts, why):
    """a copy site of a padded record that is not a row, with the reason (the summary line counts them)"""
    facts["skipped"] += 1
    facts["reasons"][why] = facts["reasons"].get(why, 0) + 1


def extract(tu, path, text=None):
    """Plain data of one file (cacheable): copy sites with an unsafe-looking source, local write events, calls (argument classes, by-value sources)
    and returns of padded records."""
    facts = {"copies": [], "locals": {}, "calls": [], "rets": {}, "seen": 0, "skipped": 0, "reasons": {}, "errors": 0, "first_error": "", "unit": C.rel(path) or path}
    # libclang goes on after an error and drops what it cannot parse: a function missing from the AST is a copy site nobody saw
    errs = [d for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error]
    facts["errors"] = len(errs)
    facts["first_error"] = "%s:%d: %s" % (C.rel(errs[0].location.file.name) or errs[0].location.file.name, errs[0].location.line, errs[0].spelling) if errs and errs[0].location.file else (
        errs[0].spelling if errs else "")
    if C.rel(path) is None:
        return facts
    lay = Layouts(path, text)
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
    """Rows from the facts of every file: resolve the sources (locals, by-value parameters, call results), then the destinations."""
    locs, rets, calls, copies = defaultdict(dict), defaultdict(list), [], []
    seen = skipped = 0
    broken, reasons = [], collections.Counter()
    for r in results:
        if r.get("errors") and r.get("unit", "").removeprefix("src/") not in PORT_REPLACED:
            broken.append((r.get("unit", "?"), r["errors"], r["first_error"]))
        for fn, d in r["locals"].items():
            for k, ev in d.items():
                locs[fn].setdefault(k, []).extend(ev)
        for fn, rs in r["rets"].items():
            rets[fn].extend(rs)
        calls.extend(r["calls"])
        copies.extend(r["copies"])
        seen += r["seen"]
        skipped += r["skipped"]
        reasons.update(r.get("reasons", {}))
    ret_unsafe, arg_unsafe = set(), set()

    def resolve(sd, fn, off, depth=0):
        """True when the bytes `sd` stands for are not fully written."""
        k = sd[0]
        if k in ("zero", "mem"):
            return False
        if k == "list":
            return True
        if k == "call":
            return sd[1] in ret_unsafe
        if k == "param":
            return (sd[1], sd[2]) in arg_unsafe
        if k == "local":
            if depth > 6:
                return False
            ev = [s for o, s in locs.get(fn, {}).get(sd[1], []) if o < off]
            return not any(not resolve(s, fn, off, depth + 1) for s in ev)
        return False

    for _ in range(12):                      # least fixpoint of the by-value edges
        n0 = (len(ret_unsafe), len(arg_unsafe))
        for fn, rs in rets.items():
            if fn not in ret_unsafe and any(resolve(sd, fn, off) for off, sd in rs):
                ret_unsafe.add(fn)
        for c in calls:
            for i, (_, byval) in enumerate(c["args"]):
                if byval and (c["callee"], i) not in arg_unsafe and resolve(byval, c["fn"], c["off"]):
                    arg_unsafe.add((c["callee"], i))
        if (len(ret_unsafe), len(arg_unsafe)) == n0:
            break
    static_params = set()                    # (function, index) some caller hands the address of a static object
    for _ in range(12):
        n0 = len(static_params)
        for c in calls:
            for i, (cls, _) in enumerate(c["args"]):
                if cls and (c["callee"], i) not in static_params and (
                        STATIC in cls or any(x.startswith("p") and (c["fn"], int(x[1:])) in static_params for x in cls)):
                    static_params.add((c["callee"], i))
        if len(static_params) == n0:
            break
    rows, dedup = [], {}
    for cp in copies:
        memptr = cp["src"] == ("memptr",)
        if memptr:      # memory behind a pointer that is no static object (and no caller hands one): the allocator settled its padding
            if all(x == STATIC or (x.startswith("p") and (cp["fn"], int(x[1:])) in static_params) for x in cp["scls"]):
                skipped += 1
                reasons["source is memory behind a pointer a caller feeds a static (settled)"] += 1
                continue
        elif not resolve(cp["src"], cp["fn"], cp["off"]):
            skipped += 1
            reasons["source is a local written whole before the copy (or a call / parameter whose chain is)"] += 1
            continue
        dst = set(cp["dst"])
        if STATIC in dst:
            rank, dkind = "high", "static"
        elif any(x.startswith("p") and (cp["fn"], int(x[1:])) in static_params for x in dst):
            rank, dkind = "high", "static through a pointer parameter"
        elif any(x.startswith("p") for x in dst):
            rank, dkind = "med", "pointer parameter, no caller hands a static"
        elif OTHER in dst:
            rank, dkind = "med", "pointer of unknown origin"
        else:
            skipped += 1
            reasons["destination is a local (its padding dies with the frame)"] += 1
            continue
        if memptr:
            rank = "low"
        sd = cp["src"]
        what = {"memptr": "memory behind a pointer of unknown origin (its padding is whatever the allocator left)", "local": "a local that nothing writes whole", "param": "a by-value parameter whose caller passes an unwritten local",
                "call": "the result of %s (it returns an unwritten local)" % (sd[1:] or ("?",))[0], "list": "an initialiser list"}[sd[0]]
        pad = ", ".join("%d byte(s) after `%s`" % (n, a) for a, n in sorted(cp["holes"].items()))
        row = dict(rank=rank, file=cp["file"], line=cp["line"], fn=cp["fn"], kind=cp["kind"], T=cp["T"], src=cp["srctext"], dst=cp["dsttext"],
                   key="%s|%s|%s" % (cp["T"], cp["srctext"], cp["dsttext"]), srckind=sd[0], dstkind=dkind, host_size=cp["size"],
                   retail_size=cp["rsize"], pad=pad, src_classes=cp.get("scls", []), why=None, verdict=None, msg="source is %s; destination: %s; host-only padding: %s (host %d bytes, retail %s)" % (
                       what, dkind, pad, cp["size"], cp["rsize"] if cp["rsize"] is not None else "?"))
        full = "%s|%s|%s" % (row["file"], row["fn"], row["key"])
        if full in dedup:
            dedup[full]["lines"].append(row["line"])
            continue
        row["lines"] = [row["line"]]
        dedup[full] = row
        rows.append(row)
    return rows, dict(broken=broken, reasons=dict(reasons), seen=seen, skipped=skipped, ret_unsafe=len(ret_unsafe), arg_unsafe=len(arg_unsafe), static_params=len(static_params))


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
        print("[%s] P-copy %s:%d %s: %s `%s` = `%s`" % (r["rank"].upper(), r["file"], r["line"], r["fn"], r["T"], r["dst"], r["src"]))
        print("    %s%s" % (r["msg"], ("\n    %s: %s" % (r["verdict"], r["why"])) if r["why"] else ""))
    for e in stale:
        print("stale triage entry (no row): %s %s %s" % (e["file"], e["fn"], e["key"]))
    for why, k in sorted(stats.get("reasons", {}).items(), key=lambda kv: -kv[1]):
        print("skipped %5d  %s" % (k, why))
    for unit, count, first in stats.get("broken", []):
        print("PARSE ERRORS %s: %d error diagnostic(s), first %s (functions libclang dropped are copy sites nobody saw)" % (unit, count, first))
    n = lambda k: sum(1 for r in rows if r["rank"] == k)
    print("%d row(s): %d high, %d med, %d low, %d triaged; %d copy site(s) of padded records seen, %d with a source that is no origin or fully written; "
          "%d function(s) return an unwritten local, %d by-value parameter(s) receive one, %d pointer parameter(s) reach a static" % (
              len(rows), n("high"), n("med"), n("low"), n("triaged"), stats["seen"], stats["skipped"], stats["ret_unsafe"], stats["arg_unsafe"],
              stats["static_params"]))


# -------------------------------------------------------------------------------------------------------------- selftest

PRE = """
typedef struct S { char *d; int n; } S;
typedef struct G { int a; S c[2]; } G;
static G g;
static S gs;
void get(S *c);
S mk(void);
void put(S s);
void keep(S s) { gs = s; }
void f_unwritten(int ch) { S l; get(&l); g.c[ch] = l; }
void f_zero_init(int ch) { S l = {0}; get(&l); g.c[ch] = l; }
void f_memset(int ch) { S l; memset(&l, 0, sizeof(S)); get(&l); g.c[ch] = l; }
void f_memset_late(int ch) { S l; get(&l); g.c[ch] = l; memset(&l, 0, sizeof(S)); }
void f_member(int ch) { S l; get(&l); g.c[ch].d = l.d; g.c[ch].n = l.n; }
void f_local_dst(void) { S l, m; get(&l); m = l; put(m); }
void f_param_dst(G *h, int ch) { S l; get(&l); h->c[ch] = l; }
void f_param_static(G *h, int ch) { S l; get(&l); h->c[ch] = l; }
void f_call_static(void) { f_param_static(&g, 1); }
void f_memcpy(void) { S l; get(&l); memcpy(&gs, &l, sizeof(S)); }
void f_byval(void) { S l; get(&l); keep(l); }
void f_ret(void) { gs = mk(); }
S mk(void) { S l; get(&l); return l; }
void f_mem_src(int i) { g.c[i] = g.c[0]; }
void f_whole_zero(void) { S z = {0}; S l; l = z; get(&l); gs = l; }
void f_after(void) { S l; get(&l); gs = l; }
void f_mem_ptr(S *p) { gs = *p; }
void f_mem_ptr_fed(S *p) { gs = *p; }
void f_mem_feed(void) { f_mem_ptr_fed(&gs); }
void f_arr_zero(void) { S a[2] = {0}; a[0].n = 1; gs = a[0]; }
void f_arr_unwritten(void) { S a[2]; a[0].n = 1; gs = a[0]; }
void f_ptr_src(const void *p) { memcpy(&gs, p, sizeof(S)); }
void f_ptr_src2(S *p) { memcpy(&gs, p, sizeof(S)); }
void f_partial(void) { S l; get(&l); memcpy(&gs, &l, 4); }
void f_partial2(void) { S l; get(&l); memcpy(&gs, &l, sizeof(S) - 4); }
typedef struct W { int a; int b; } W;
static W gw;
void f_nopad(void) { W l; l.a = 1; gw = l; }
typedef struct B { char a; int b; } B;
static B gb;
void f_both(void) { B l; l.a = 1; l.b = 2; gb = l; }
typedef struct L { long a; int b; } L;
static L gl;
void f_long(void) { L l; l.a = 1; l.b = 2; gl = l; }
"""


def selftest():
    ok_all, results = True, []

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    fake = str(C.ROOT / "src" / "_padcopy_selftest.c")
    prelude = "typedef unsigned long size_t; void *memcpy(void *, const void *, size_t); void *memset(void *, int, size_t);\n"
    facts = scan_text(fake, prelude + PRE)
    rows, _ = join([facts])
    by = {r["fn"]: r for r in rows}
    case("an unwritten local copied into a static is high (get_chunk shape, the M-169 text)", by.get("f_unwritten", {}).get("rank") == "high", by.get("f_unwritten"))
    case("`= {0}`, memset before the copy, a whole assignment from a zeroed local: no row",
         not ({"f_zero_init", "f_memset", "f_whole_zero"} & set(by)), sorted(by))
    case("memset AFTER the copy does not count", by.get("f_memset_late", {}).get("rank") == "high", by.get("f_memset_late"))
    case("member-wise copy: no row", "f_member" not in by)
    case("a local destination: no row", "f_local_dst" not in by)
    case("a pointer parameter nobody feeds a static: med", by.get("f_param_dst", {}).get("rank") == "med", by.get("f_param_dst"))
    case("a pointer parameter whose caller passes &static: high", by.get("f_param_static", {}).get("rank") == "high", by.get("f_param_static"))
    case("memcpy(&static, &local, sizeof): high", by.get("f_memcpy", {}).get("rank") == "high" and by["f_memcpy"]["kind"] == "memcpy", by.get("f_memcpy"))
    case("a by-value parameter stored by the callee, caller passes an unwritten local: the store in keep() is high", by.get("keep", {}).get("rank") == "high", by.get("keep"))
    case("the result of a function that returns an unwritten local, stored in a static: high", by.get("f_ret", {}).get("rank") == "high", by.get("f_ret"))
    case("a memory source (g.c[0], a static) is no origin: no row", "f_mem_src" not in by)
    case("memory behind a pointer parameter: a `low` row, never counted by the exit status", by.get("f_mem_ptr", {}).get("rank") == "low", by.get("f_mem_ptr"))
    case("memory behind a pointer parameter whose caller passes a static: settled, no row", "f_mem_ptr_fed" not in by, by.get("f_mem_ptr_fed"))
    case("a local array of records: `= {0}` writes it whole, otherwise an element is an unwritten local",
         "f_arr_zero" not in by and by.get("f_arr_unwritten", {}).get("rank") == "high", (by.get("f_arr_zero"), by.get("f_arr_unwritten")))
    case("memcpy from a pointer parameter is memory, not a local: at most a `low` row", all(by[f]["rank"] == "low" for f in ("f_ptr_src", "f_ptr_src2") if f in by), sorted(by))
    case("memcpy of part of the record (a literal 4, sizeof - 4) is not a whole-record copy", not ({"f_partial", "f_partial2"} & set(by)), sorted(by))
    case("a record with no host padding: no row", "f_nopad" not in by)
    case("padding that retail has too (char; int): no row", "f_both" not in by)
    case("`long` + int (4 host-only tail bytes): high", by.get("f_long", {}).get("rank") == "high", by.get("f_long"))
    # --version: a copy site written in a PAL host arm is invisible to the default (GFZE01) parse and seen under `--version GFZP01`
    pal_text = prelude + PRE + "#if defined(VERSION_GFZP01) && !defined(__MWERKS__)\nvoid f_pal_arm(int ch) { S l; get(&l); g.c[ch] = l; }\n#endif\n"
    saved = list(C.ARGS)
    try:
        before = {r["fn"] for r in join([scan_text(fake, pal_text)])[0]}
        set_version("GFZP01")
        after = {r["fn"] for r in join([scan_text(fake, pal_text)])[0]}
    finally:
        C.ARGS[:] = saved
    case("--version GFZP01 parses the PAL host arm (a high row at f_pal_arm); the default parse does not", "f_pal_arm" not in before and "f_pal_arm" in after, (sorted(before), sorted(after)))
    # a file libclang cannot parse is reported with its first error instead of being a silent hole (the old facts had no such field)
    bad = scan_text(fake, prelude + PRE + "void f_syntax(void) { S l; get(&l; gs = l; }\n")
    _, bstats = join([bad])
    case("a file with a parse error is listed with its first error", bstats["broken"] and bstats["broken"][0][1] >= 1 and bstats["broken"][0][2], bstats["broken"])
    _, gstats = join([facts])
    case("a file that parses cleanly is not listed", not gstats["broken"], gstats["broken"])
    case("every skipped copy site has a reason (the reasons add up to `skipped`, and the zero-initialised and static sources are named)",
         gstats["skipped"] > 0 and sum(gstats["reasons"].values()) == gstats["skipped"] and any("static" in w for w in gstats["reasons"]), gstats["reasons"])
    sys.argv.append("--strict-init")
    try:
        strict = {r["fn"] for r in join([scan_text(fake, prelude + PRE)])[0]}
    finally:
        sys.argv.remove("--strict-init")
    case("--strict-init: `= {0}` is no whole write (f_zero_init, f_whole_zero rows); memset still is", {"f_zero_init", "f_whole_zero"} <= strict and "f_memset" not in strict, sorted(strict))
    # the triage binds a row by file|fn|key and survives a line move
    r0 = [dict(by["f_unwritten"])]
    stale = apply_triage(r0, [dict(file=r0[0]["file"], fn="f_unwritten", key=r0[0]["key"], verdict="harmless", why="selftest")])
    case("a triage entry closes its row and is not stale", r0[0]["rank"] == "triaged" and not stale, r0)
    # the pre-fix text of M-169 (git show 9e803249~1:src/dol/adx/ax_rna.c)
    ax = C.ROOT / "src/dol/adx/ax_rna.c"
    try:
        pre = subprocess.run(["git", "show", "%s:src/dol/adx/ax_rna.c" % AXRNA_PREFIX], capture_output=True, text=True, cwd=C.ROOT, check=True).stdout
    except (subprocess.CalledProcessError, OSError) as e:
        results.append(("pre-fix ax_rna.c cases skipped: git show failed (%s)" % e, True, ""))
    else:
        rp, _ = join([scan_text(str(ax), pre)])
        keys = {(r["fn"], r["dst"], r["src"], r["rank"]) for r in rp}
        want = {("axrna_transfer", "handle->input_chunks[channel]", "input_chunk", "high"),
                ("axrna_transfer", "handle->buffer_chunks[channel]", "buffer_chunk", "high"),
                ("axrna_flash", "handle->buffer_chunks[channel]", "flash_chunk", "high")}
        case("pre-fix ax_rna.c: the three stores of M-169 are three high rows", want <= keys, sorted(keys))
        now, _ = join([extract(ci.Index.create().parse(str(ax), args=C.ARGS), str(ax))])
        case("current ax_rna.c (host member-wise arm): none of those rows", not [r for r in now if r["fn"] in ("axrna_transfer", "axrna_flash")], [r["key"] for r in now])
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
        if version not in VERSIONS:
            print("padcopy_audit: --version must be one of %s" % ", ".join(VERSIONS), file=sys.stderr)
            return 2
        if "--regional" in argv:
            print("padcopy_audit: --version parses the version's own files (a *_regional.c whole, as the port compiles it): drop --regional", file=sys.stderr)
            return 2
        set_version(version)
        files = [str(C.ROOT / f) for f in manifest_files(version)]
        if "--only" in argv:
            files = [f for f in files if _only.value(argv) in f]
    else:
        files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    text_file, text_as = opt("--text"), opt("--as")
    results = []
    if text_file:
        if not text_as:
            print("padcopy_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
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
