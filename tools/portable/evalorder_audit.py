#!/usr/bin/env python3
"""Audit: results that depend on an unspecified evaluation order (MWCC picked one, GCC/AArch64 picks another).

Built from port requests M-102 (shadowmap.c fn_1_5745C: a comma expression in one argument assigns `cam`,
another argument takes `&cam->pos`), a1646b47 (rob.c: `f(a * rob_rand(), b * rob_rand())`, two draws of one
generator in one call; bg_cas.c: `x = (x-- > 0) ? x-- : 0`). One libclang parse per file (host flags, no
`__MWERKS__`), then a merge of per-function summaries (globals read/written, callees) over every file.

  E-unseq       what clang's -Wunsequenced reports (modify/modify or modify/access of one object)
  E-arg-assign  two operands of one call or of one non-sequencing operator (+ - * / % << >> comparisons & | ^ =, op=):
                one assigns / increments an object (variable, member, `*p`) that the other reads or assigns.
                Catches what clang misses through members and pointers (`&cam->pos` against `cam = ...`).
  E-arg-calls   two operands each call a function, and the callees (transitively, over every definition of the tree)
                share state: the same callee that writes a global twice (`f(rob_rand(), rob_rand())`), or one
                callee writes a global the other reads or writes. `sev=info`: the same *undefined* callee twice
                whose name looks stateful (rand/next/pop/alloc/read/...).

Operands are `f(a, b)` arguments, the two sides of a binary operator, and for `=`/`op=` the lvalue's own
subexpressions, the right side and the store itself. `&&`, `||`, `?:` and `,` sequence their parts and are not
sites, but an operand containing them is read as a whole. Keys are paths (`G:usr`, `.member`, `->member`, `*`,
`[]`); a write to a path conflicts with a read of the same path or below it, and with a read of a prefix only
when the path between has no pointer step. Callee effects only cover globals (a write through a pointer
parameter is not seen).

Known false-positive classes: the two operands touch different elements of one array or fields reached by two
pointers that never alias (`[]` and `*` are one key); a callee whose global write is a cache or debug counter
that the other operand cannot observe; writes in a branch the other operand never takes. Findings are in
code that compiles for the host only (`#ifdef __MWERKS__` branches are not parsed).

  python3 tools/portable/evalorder_audit.py [--only SUBSTR] [--files F.c ...] [--include-dir D] [--jobs N]
        [--min-sev high|info] [--json OUT.json] [--md OUT.md]

`--files` scans exactly those files (scratch copies of old sources) instead of the units of the build; `--only SUBSTR` and plain FILE.c
arguments narrow the rows to those files, the scan is the whole tree (r790: a callee's writes are read from its definition);
`--include-dir` puts a directory ahead of include/. Exit status is 0.
"""
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
import _only  # noqa: E402
import portflags  # noqa: E402

ci = C.ci
K = C.K
TK = ci.TypeKind
BO = ci.BinaryOperator
ASSIGNS = {BO.Assign, BO.AddAssign, BO.SubAssign, BO.MulAssign, BO.DivAssign, BO.RemAssign, BO.ShlAssign,
           BO.ShrAssign, BO.AndAssign, BO.OrAssign, BO.XorAssign}
SEQUENCING = {BO.LAnd, BO.LOr, BO.Comma}
STATEFUL = re.compile(r"rand|next|pop|alloc|getc|getchar|counter|tick|_id$|seq", re.I)
POINTERS = (TK.POINTER, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


_src = {}


def _bytes(name):
    if name not in _src:
        try:
            _src[name] = Path(name).read_bytes()
        except OSError:
            _src[name] = b""
    return _src[name]


def unary_op(c):
    """The operator of a UNARY_OPERATOR cursor, read from the source bytes around its operand (tokens of a
    huge operand are too slow): '++', '--', '*', '&', ... and 'post++' / 'post--' for postfix forms."""
    kids = list(c.get_children())
    if not kids or c.extent.start.file is None:
        return None
    data = _bytes(c.extent.start.file.name)
    s, e = c.extent.start.offset, c.extent.end.offset
    if kids[0].extent.start.offset > s:
        head = data[s:s + 2]
        return head.decode() if head in (b"++", b"--") else chr(data[s]) if s < len(data) else None
    tail = data[max(e - 2, 0):e]
    return "post" + tail.decode() if tail in (b"++", b"--") else None


def strip(c):
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = list(c.get_children())
        if not kids:
            break
        c = kids[-1] if c.kind == K.CSTYLE_CAST_EXPR else kids[0] if len(kids) == 1 else None
        if c is None:
            return None
    return c


def is_global(ref):
    try:
        return ref.semantic_parent.kind == K.TRANSLATION_UNIT or ref.storage_class == ci.StorageClass.STATIC
    except Exception:
        return False


def root_key(ref):
    if is_global(ref):
        return "G:" + (ref.get_usr() or ref.spelling)
    loc = ref.location
    return f"L:{ref.spelling}@{loc.line}:{loc.column}"


def lv_key(e):
    """Path of an lvalue as a tuple, or None."""
    e = strip(e)
    if e is None:
        return None
    k = e.kind
    if k == K.DECL_REF_EXPR:
        ref = e.referenced
        if ref is not None and ref.kind in (K.VAR_DECL, K.PARM_DECL):
            return (root_key(ref),)
        return None
    kids = list(e.get_children())
    if k == K.MEMBER_REF_EXPR and kids:
        base = strip(kids[0])
        if base is None:
            return None
        bk = lv_key(base)
        if bk is None:
            return None
        arrow = base.type.get_canonical().kind in POINTERS
        return bk + (("->" if arrow else ".") + e.spelling,)
    if k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) == 2:
        bk = lv_key(kids[0])
        if bk is None:
            return None
        ptr = strip(kids[0]).type.get_canonical().kind == TK.POINTER
        idx = const_index(kids[1])
        return bk + ((("*" if ptr else "[]") + (idx if idx is not None else "")),)
    if k == K.UNARY_OPERATOR and unary_op(e) == "*" and kids:
        bk = lv_key(kids[0])
        return bk + ("*",) if bk else None
    return None


def const_index(e):
    """'7' for an integer-literal index (so a[0] and a[1] differ), else None."""
    e = strip(e)
    if e is not None and e.kind == K.INTEGER_LITERAL:
        t = [t.spelling for t in e.get_tokens()]
        if len(t) == 1:
            try:
                return str(int(t[0].rstrip("uUlL"), 0))
            except ValueError:
                return None
    return None


def same_comp(a, b):
    if a == b:
        return True
    return a[:1] == b[:1] and a[0] in "[*" and (a[1:] == "" or b[1:] == "") and len(a) > 0 and a.rstrip("0123456789") == b.rstrip("0123456789") and a.rstrip("0123456789") in ("[]", "*")


def deref_step(comp):
    return comp.startswith("->") or comp.startswith("*")


def conflict(w, r):
    """Does a write to path w alias a read/write of path r?"""
    n = min(len(w), len(r))
    if not all(same_comp(a, b) for a, b in zip(w[:n], r[:n])):
        return False
    if len(w) <= len(r):
        return True
    return not any(deref_step(c) for c in w[len(r):])


class Walk:
    """Reads, writes and callees of one expression subtree."""

    def __init__(self):
        self.reads = set()
        self.writes = set()
        self.calls = []        # callee USRs (or '?name' for undefined)
        self.weak = set()      # keys written by a plain `=` (value-identical chains `a = b = v` are benign)
        self.store = False     # the store of an assignment: it conflicts only with other writes

    def lvalue_reads(self, e):
        """Reads needed to locate lvalue `e` (index values, base pointers), not the object itself."""
        e = strip(e)
        if e is None:
            return
        k = e.kind
        kids = list(e.get_children())
        if k == K.DECL_REF_EXPR:
            return
        if k == K.MEMBER_REF_EXPR and kids:
            b = strip(kids[0])
            if b is not None and b.type.get_canonical().kind in POINTERS:
                self.expr(kids[0])
            else:
                self.lvalue_reads(kids[0])
            return
        if k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) == 2:
            b = strip(kids[0])
            if b is not None and b.type.get_canonical().kind == TK.POINTER:
                self.expr(kids[0])
            else:
                self.lvalue_reads(kids[0])
            self.expr(kids[1])
            return
        if k == K.UNARY_OPERATOR and kids:
            self.expr(kids[0])
            return
        self.expr(e)

    def expr(self, e):
        if e is None:
            return
        k = e.kind
        kids = list(e.get_children())
        if k == K.BINARY_OPERATOR and len(kids) == 2:
            op = e.binary_operator
            if op in ASSIGNS:
                key = lv_key(kids[0])
                if key:
                    self.writes.add(key)
                    if op != BO.Assign:
                        self.reads.add(key)
                    else:
                        self.weak.add(key)
                self.lvalue_reads(kids[0])
                sub = walk_of(kids[1])
                self.reads |= sub.reads
                self.writes |= sub.writes
                self.weak |= sub.weak
                self.calls += sub.calls
                return
        elif k == K.UNARY_OPERATOR and kids:
            op = unary_op(e)
            if op in ("++", "--", "post++", "post--"):
                key = lv_key(kids[0])
                if key:
                    self.writes.add(key)
                    self.reads.add(key)
                self.lvalue_reads(kids[0])
                return
            if op == "&":
                self.lvalue_reads(kids[0])     # an address reads nothing, but index/base values are read
                return
        elif k == K.CALL_EXPR:
            ref = e.referenced
            if ref is not None and ref.kind == K.FUNCTION_DECL:
                self.calls.append(ref.get_usr() or ("?" + ref.spelling))
            for ch in kids[1:]:
                self.expr(ch)
            if kids:
                c0 = strip(kids[0])
                if c0 is not None and c0.kind != K.DECL_REF_EXPR:
                    self.expr(kids[0])
            return
        elif k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (
                k == K.UNARY_OPERATOR and unary_op(e) == "*"):
            key = lv_key(e)
            if key:
                self.reads.add(key)
            self.lvalue_reads(e)
            return
        for ch in kids:
            self.expr(ch)


def walk_of(e):
    w = Walk()
    w.expr(e)
    return w


def operands(e):
    """Unsequenced operands of site `e`: list of Walk, or None when `e` is not a site."""
    k = e.kind
    kids = list(e.get_children())
    if k == K.CALL_EXPR:
        args = kids[1:]
        if len(args) < 2:
            return None
        return [walk_of(a) for a in args]
    if k == K.BINARY_OPERATOR and len(kids) == 2:
        op = e.binary_operator
        if op in SEQUENCING:
            return None
        if op in ASSIGNS:
            lhs = Walk()
            lhs.lvalue_reads(kids[0])
            tgt = Walk()
            tgt.store = True
            key = lv_key(kids[0])
            if key:
                tgt.writes.add(key)
            return [lhs, walk_of(kids[1]), tgt]
        return [walk_of(kids[0]), walk_of(kids[1])]
    return None


def in_scope(path, main):
    if path is None:
        return False
    return path == main or C.rel(path) is not None


def snippet(path, line, _c={}):
    if path not in _c:
        try:
            _c[path] = Path(path).read_text(errors="replace").splitlines()
        except OSError:
            _c[path] = []
    ls = _c[path]
    return ls[line - 1].strip() if 0 < line <= len(ls) else ""


def scan_file(tu, path):
    main = tu.spelling
    out = {"summ": {}, "sites": [], "diag": [], "errs": 0, "main": main}
    for d in tu.diagnostics:
        if d.severity >= 3:
            out["errs"] += 1
        if "unsequenced" in d.spelling and d.location.file:
            out["diag"].append((d.location.file.name, d.location.line, d.spelling))

    def fold(w, e):
        w2 = walk_of(e)
        w.reads |= w2.reads
        w.writes |= w2.writes
        w.calls += w2.calls

    def summarize(n, w):
        for ch in n.get_children():
            if ch.kind.is_expression():
                fold(w, ch)
            elif ch.kind == K.DECL_STMT:
                for v in ch.get_children():
                    for init in v.get_children():
                        if init.kind.is_expression():
                            fold(w, init)
            else:
                summarize(ch, w)

    def visit_fn(fn):
        usr = fn.get_usr() or ("?" + fn.spelling)
        w = Walk()
        stack = [c for c in fn.get_children() if c.kind == K.COMPOUND_STMT]
        for body in stack[:]:
            summarize(body, w)
        while stack:
            n = stack.pop()
            if n.kind in (K.BINARY_OPERATOR, K.CALL_EXPR):
                loc = n.location
                f = loc.file.name if loc.file else None
                ops = operands(n) if in_scope(f, main) else None
                if ops:
                    out["sites"].append((f, loc.line, loc.column, fn.spelling, [
                        (sorted(o.reads), sorted(o.writes), o.calls, o.store, sorted(o.weak)) for o in ops]))
            stack.extend(n.get_children())
        s = out["summ"].setdefault(usr, {"name": fn.spelling, "r": set(), "w": set(), "c": set()})
        s["r"] |= {k for k in w.reads if k[0].startswith("G:")}
        s["w"] |= {k for k in w.writes if k[0].startswith("G:")}
        s["c"] |= set(w.calls)

    for c in tu.cursor.get_children():
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            try:
                visit_fn(c)
            except Exception as ex:  # a broken construct must not kill the whole file
                out["errs"] += 1
                print(f"{path}: {c.spelling}: {ex!r}", file=sys.stderr)
    return out


def closure(summ):
    """Transitive global reads/writes per function over every definition seen."""
    eff = {u: [set(s["r"]), set(s["w"])] for u, s in summ.items()}
    changed = True
    while changed:
        changed = False
        for u, s in summ.items():
            for c in s["c"]:
                if c in eff and c != u:
                    for i in (0, 1):
                        n = len(eff[u][i])
                        eff[u][i] |= eff[c][i]
                        if len(eff[u][i]) != n:
                            changed = True
    return eff


def first_conflict(ws, others):
    for w in ws:
        for o in others:
            if conflict(w, o):
                return w, o
    return None


def analyse(results, summ, eff):
    findings = {}

    def add(f, line, col, cls, fn, sev, detail):
        key = (C.rel(f) or f, line, cls)
        if key not in findings:
            findings[key] = {"file": key[0], "line": line, "col": col, "class": cls, "sev": sev, "fn": fn,
                             "detail": detail, "text": snippet(f, line)}

    for r in results:
        for f, line, msg in r["diag"]:
            if in_scope(f, r["main"]):
                add(f, line, 0, "E-unseq", "", "high", msg)
        for f, line, col, fn, ops in r["sites"]:
            info = []
            for reads, writes, calls, store, weak in ops:
                cw, cr = set(), set()
                for c in calls:
                    if c in eff:
                        cr |= eff[c][0]
                        cw |= eff[c][1]
                info.append((set(map(tuple, reads)), set(map(tuple, writes)), cr, cw, calls, store, set(map(tuple, weak))))
            n = len(info)
            for i in range(n):
                for j in range(i + 1, n):
                    for a, b in ((info[i], info[j]), (info[j], info[i])):
                        other = b[0] | b[1]
                        if a[5]:
                            other = b[1] - b[6]       # a store conflicts with a nested increment/op=, not a nested `=`
                        elif b[5]:
                            other = b[1]
                        wr = a[1] - a[6] if b[5] else a[1]
                        hit = first_conflict(wr, other)
                        if hit:
                            add(f, line, col, "E-arg-assign", fn, "high",
                                f"write to {'/'.join(hit[0])} against {'/'.join(hit[1])}")
                        hit = first_conflict(a[3], b[0] | b[1] | b[2] | b[3])
                        if hit:
                            add(f, line, col, "E-arg-calls", fn, "high",
                                f"callee writes {'/'.join(hit[0])} also used by the other operand")
                    for c in set(info[i][4]) & set(info[j][4]):
                        if c in eff:
                            if eff[c][1]:
                                add(f, line, col, "E-arg-calls", fn, "high",
                                    f"{summ[c]['name']}() called twice and writes a global")
                        else:
                            nm = c.lstrip("?")
                            if STATEFUL.search(nm):
                                add(f, line, col, "E-arg-calls", fn, "info", f"{nm}() (no definition) called twice")
    return sorted(findings.values(), key=lambda x: (x["file"], x["line"], x["class"]))


def main():
    if "--files" in sys.argv:
        i = sys.argv.index("--files") + 1
        files = []
        while i < len(sys.argv) and not sys.argv[i].startswith("--"):
            files.append(sys.argv[i])
            i += 1
    else:
        # FILE.c arguments and --only narrow the rows, not the scan: a callee's global writes are read from its definition in another file (r790)
        explicit = _only.positional(sys.argv)
        files = _only.with_explicit(C.source_files(_only.read_all(sys.argv), data=True), explicit)
    if opt("--include-dir"):
        C.ARGS[0:0] = ["-I", str(Path(opt("--include-dir")).resolve())]
    C.ARGS.extend(["-Wunsequenced", *portflags.pick("-fsigned-char")])
    results = list(C.scan([str(Path(f).resolve()) for f in files], scan_file, label="files", cache=True))
    summ = {}
    for r in results:
        for u, s in r["summ"].items():
            t = summ.setdefault(u, {"name": s["name"], "r": set(), "w": set(), "c": set()})
            for k in "rwc":
                t[k] |= s[k]
    eff = closure(summ)
    findings = analyse(results, summ, eff)
    only = opt("--only")
    if "--files" not in sys.argv:
        if explicit:
            want = _only.rels(explicit)
            findings = [f for f in findings if _only.listed(f["file"], want)]
        if only:
            findings = [f for f in findings if only in f["file"] or only in f["fn"]]
    if opt("--min-sev") == "high":
        findings = [f for f in findings if f["sev"] == "high"]
    errs = sum(r["errs"] for r in results)
    counts = collections.Counter(f["class"] for f in findings)
    for f in findings:
        print(f"{f['file']}:{f['line']}: [{f['class']}/{f['sev']}] {f['fn']}: {f['detail']}\n      {f['text']}")
    print(f"{len(results)} files ({errs} parse errors)")
    for cls in ("E-unseq", "E-arg-assign", "E-arg-calls"):
        print(f"{counts.get(cls, 0)} finding(s) {cls}")
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        lines = ["# evalorder audit", ""]
        for f in findings:
            lines.append(f"- `{f['file']}:{f['line']}` **{f['class']}** ({f['sev']}) {f['fn']}: {f['detail']}  \n"
                         f"  `{f['text']}`")
        Path(opt("--md")).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main()
