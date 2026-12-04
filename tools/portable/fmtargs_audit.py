#!/usr/bin/env python3
"""printf-style calls whose arguments do not match the format (r310, M-136).

Retail reads whatever the PowerPC calling convention leaves behind: a format with two conversions and one argument
prints the residual r6 (car.c fn_1_818BC: `sprintf(buf, "%s_cv%d.tpl", buf)` read the `(u8)to` still sitting in r6).
The AArch64 host reads an unrelated register or the stack: a `%s` conversion fed a stale value crashes (the port's
`DVDConvertPathToEntrynum: no 'darks_cv1918985263.tpl'`, then a NULL model). The same shape of defect exists for
the types (`%s` given a 32-bit integer cut from a pointer, `%f` given an integer, `%lld` given an int) and for a
destination buffer that is also the `%s` source (undefined behaviour with a host sprintf; fixed in memcard.c by
a temporary copy).

Every call of a function that takes a format is collected with one libclang pass per translation unit (aarch64
host parse: `#ifdef __MWERKS__` text is not seen, the host branch is):
  * known formatters: printf sprintf snprintf fprintf OSReport OSPanic (the `v*` forms only for DST=SRC);
  * discovered ones: any variadic function of the tree whose last named parameter is a `char *`: that parameter
    is the format.
The format is a string literal, or a data symbol (through any cast / macro such as CAR_DATA_AT) whose initialiser
is a string literal or a list of numbers: a `char[]`, or u32/u16/u8 words written as retail big-endian text
(FZGX_BE32_WORD, FZGX_U8_QUAD ...). Static data is resolved in its own file first, then the global data units.
A format that cannot be resolved (a local pointer, a table element, a parameter) is only counted.

Checks (rank in brackets):
  MISSING  more conversions than arguments (`*` counts): retail read a residual register, the host reads garbage
           [proved]
  EXCESS   more arguments than conversions: harmless, kept for the record [coincidence]
  TYPE     the argument cannot be what the conversion reads on LP64:
             `%s` given an integer of 32 bits [proved] or of 64 bits (`uptr`: works, no type check) [likely];
             `%f/%e/%g` given an integer or a pointer [proved], `%d/%x/%c` given a float [likely];
             `%d/%x/%u/%c` given a pointer (cut to 32 bits, prints the host address) [likely];
             `%p` given a 32-bit integer [likely]; `%ld/%lx/%j/%z` given a 32-bit integer (the upper half of the
             register is not defined) [likely], `%lld/%llx` [proved];
  DST=SRC  the destination of sprintf/snprintf/vsprintf also appears as a `%s` source (identical expression
           [proved], the same object with an offset [likely]): overlapping buffers are undefined behaviour
           (glibc's `_FORTIFY_SOURCE` aborts, plain glibc happens to copy onto itself).

Ranks: proved, likely, triaged (tools/portable/fmtargs_triage.json: [{file, fn?, callee?, check, fmt?, why}], `why`
mandatory, `file` a glob, `fmt` a substring of the key), coincidence (`--all`). Keys are stable (`file|fn|check|fmt` + ` argN`, and `#n` for
the n-th identical key of one function; no line numbers).

  python3 tools/portable/fmtargs_audit.py [FILE.c ...] [--only SUBSTR] [--check MISSING,EXCESS,TYPE,DST=SRC] [--all]
        [--rev REV] [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--unresolved] [--list-callees]
        [--no-scan-cache]

--rev REV audits the tree of a git revision (`git archive` into a scratch directory; the scan cache of the copy is
private; build/GFZE01/include is linked from the live tree).

Not handled: formats built at run time, a format stored in a table (`fmts[i]`), MSL extensions, arguments forwarded
as a `va_list` (only DST=SRC applies to the `v*` forms).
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
    if not rev or os.environ.get("FMTARGS_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="fmtargs_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage"):
            a = str((live / a).resolve())           # outputs and inputs named relative to the live tree
        args.append(a)
    env = dict(os.environ, FMTARGS_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "fmtargs_triage.json")]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}

# name -> (index of the format argument, index of the destination buffer or None, takes a va_list)
KNOWN = {
    "printf": (0, None, False), "sprintf": (1, 0, False), "snprintf": (2, 0, False), "fprintf": (1, None, False),
    "OSReport": (0, None, False), "OSPanic": (2, None, False),
    "vprintf": (0, None, True), "vsprintf": (1, 0, True), "vsnprintf": (2, 0, True), "vfprintf": (1, None, True),
}
SCANNERS = {"sscanf", "scanf", "fscanf"}      # their arguments are pointers: only the count is checked
DST_FUNCS = {n for n, v in KNOWN.items() if v[1] is not None}


# --- format strings --------------------------------------------------------------------------------------------------

CONV = re.compile(r"%([-+ #0]*)(\*|\d+)?(?:\.(\*|\d+)?)?(hh|h|ll|l|j|z|t|L)?([diouxXcsSpfFeEgGaAn%])")


def unescape(lit):
    """Bytes of a C string literal spelling (escapes decoded; adjacent literals joined)."""
    out = bytearray()
    for m in re.finditer(r'"((?:[^"\\]|\\.)*)"', lit):
        s = m.group(1)
        i = 0
        while i < len(s):
            ch = s[i]
            if ch != "\\":
                out += ch.encode("latin-1", "replace")
                i += 1
                continue
            i += 1
            if i >= len(s):
                break
            e = s[i]
            if e in "01234567":
                j = i
                while j < len(s) and j < i + 3 and s[j] in "01234567":
                    j += 1
                out.append(int(s[i:j], 8) & 0xFF)
                i = j
            elif e == "x":
                j = i + 1
                while j < len(s) and s[j] in "0123456789abcdefABCDEF":
                    j += 1
                out.append(int(s[i + 1:j] or "0", 16) & 0xFF)
                i = j
            else:
                out.append({"n": 10, "t": 9, "r": 13, "a": 7, "b": 8, "f": 12, "v": 11}.get(e, ord(e)))
                i += 1
    return bytes(out)


def text_of(b):
    """The retail text up to the first NUL, as latin-1 (conversion specifiers are ASCII)."""
    return b.split(b"\0", 1)[0].decode("latin-1")


def convs(fmt):
    """[(conversion char, length modifier, number of `*`)] of the conversions that consume an argument."""
    out = []
    for m in CONV.finditer(fmt):
        if m.group(5) == "%":
            continue
        out.append((m.group(5), m.group(4) or "", (m.group(2) == "*") + (m.group(3) == "*")))
    return out


# --- per-file facts --------------------------------------------------------------------------------------------------

def tcls(t):
    """('ptr'|'f'|'i'|'?', size)"""
    c = t.get_canonical()
    k = c.kind
    if k in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
        return "ptr", 8
    if k == TK.BOOL:
        return "i", 1
    if k == TK.ENUM or TK.CHAR_U.value <= k.value <= TK.INT128.value:
        return "i", max(c.get_size(), 0)
    if k in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return "f", c.get_size()
    return "?", 0


def kids(e):
    return [k for k in e.get_children() if k.kind != K.TYPE_REF]


def peel_all(e):
    """Parentheses, implicit conversions and C casts: the object an expression designates."""
    while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        ks = kids(e)
        if len(ks) != 1:
            break
        e = ks[0]
    return e


def first_declref(e, depth=0):
    """The first data symbol an expression names (through casts, macros such as CAR_DATA_AT, `&x`, `x + 0`)."""
    e = peel_all(e)
    if e is None or depth > 6:
        return None
    if e.kind == K.DECL_REF_EXPR:
        r = e.referenced
        return r if r is not None and r.kind == K.VAR_DECL else None
    if e.kind in (K.UNARY_OPERATOR, K.BINARY_OPERATOR):
        for k in kids(e):
            r = first_declref(k, depth + 1)
            if r is not None:
                return r
    return None


def ser(e):
    """(spelling of the object a pointer expression points into, exact?): `&x[i]`, `p + k` are inexact, the same
    variable / member chain gives the same string."""
    exact = True
    for _ in range(12):
        e = peel_all(e)
        if e is None:
            return None, False
        if e.kind == K.UNARY_OPERATOR:
            ks = kids(e)
            toks = [t.spelling for t in e.get_tokens()]
            if len(ks) == 1 and toks and toks[0] == "&":
                inner = peel_all(ks[0])
                if inner is not None and inner.kind == K.ARRAY_SUBSCRIPT_EXPR:
                    exact = False
                e = ks[0]
                continue
            return None, False
        if e.kind == K.BINARY_OPERATOR:
            ptrs = [k for k in kids(e) if tcls(peel_all(k).type)[0] == "ptr"]
            if len(ptrs) == 1:
                e = ptrs[0]
                exact = False
                continue
            return None, False
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(e)
            if ks and ks[0].type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.POINTER):
                e = ks[0]
                exact = False
                continue
            return None, False
        break
    if e.kind == K.DECL_REF_EXPR and e.referenced is not None:
        d = e.referenced
        return "%s@%d:%d" % (d.spelling, d.location.line, d.location.column), exact
    if e.kind == K.MEMBER_REF_EXPR:
        ks = kids(e)
        base, ex = ser(ks[0]) if ks else (None, False)
        if base is None:
            return None, False
        return "%s.%s" % (base, e.spelling), exact and ex
    return None, False


def init_bytes(d):
    """Retail text bytes of a data definition's initialiser, or None. A string literal (char array / pointer) or a
    brace list of integer literals whose element size gives the width (words written big-endian)."""
    ks = [k for k in d.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR) and not k.kind.is_attribute()]
    if not ks:
        return None
    ini = ks[-1]
    inner = peel_all(ini)
    if inner is not None and inner.kind == K.STRING_LITERAL:
        return unescape(inner.spelling)
    if ini.kind != K.INIT_LIST_EXPR:
        return None
    ct = d.type.get_canonical()
    while ct.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        ct = ct.element_type.get_canonical()
    sz = ct.get_size()
    if sz not in (1, 2, 4, 8) or tcls(ct)[0] != "i":
        return None
    out = bytearray()
    for t in ini.get_tokens():
        s = t.spelling
        if t.kind == ci.TokenKind.LITERAL:
            if s.startswith("'"):
                v = unescape('"' + s[1:-1] + '"')
                if len(v) != 1:
                    return None
                out += v
                continue
            if '"' in s or ("." in s and not s.lower().startswith("0x")):
                return None
            try:
                v = int(re.sub(r"[uUlL]+$", "", s), 0)
            except ValueError:
                return None
            out += (v & ((1 << (8 * sz)) - 1)).to_bytes(sz, "big")
        elif t.kind == ci.TokenKind.IDENTIFIER and not s.startswith("FZGX_"):
            return None
        elif t.kind == ci.TokenKind.PUNCTUATION and s not in ("{", "}", ",", "(", ")"):
            return None
    return bytes(out)


def own(c):
    f = c.location.file
    r = C.rel(f.name) if f is not None else None
    return r is not None and not r.startswith("build/")


def per_file(tu, path):
    out = {"vars": [], "calls": [], "callees": collections.Counter()}
    for top in tu.cursor.get_children():
        if not own(top):
            continue
        if top.kind == K.FUNCTION_DECL and top.spelling.endswith("fzgx_string_layout"):
            continue        # layout primer in a section dropped at integration: never executed
        if top.kind == K.VAR_DECL and top.is_definition():
            b = init_bytes(top)
            if b is not None:
                out["vars"].append(dict(name=top.spelling, file=C.rel(top.location.file.name),
                                        static=top.linkage == ci.LinkageKind.INTERNAL, text=text_of(b)))
        elif top.kind == K.FUNCTION_DECL and top.is_definition():
            walk(top, top.spelling, out)
    return out


def walk(c, fn, out):
    for ch in c.get_children():
        if ch.kind == K.CALL_EXPR:
            call(ch, fn, out)
        walk(ch, fn, out)


def callee_format(ref, name):
    """(format index, destination index or None, va_list?) for a call, or None."""
    if name in KNOWN:
        return KNOWN[name]
    if ref is None or ref.kind != K.FUNCTION_DECL:
        return None
    try:
        if not ref.type.is_function_variadic():
            return None
    except Exception:
        return None
    ps = list(ref.get_arguments())
    if not ps:
        return None
    pt = ps[-1].type.get_canonical()
    if pt.kind != TK.POINTER or pt.get_pointee().get_canonical().get_size() != 1:
        return None
    return len(ps) - 1, None, False


def call(c, fn, out):
    name = c.spelling
    if not name:
        return
    spec = callee_format(c.referenced, name)
    if spec is None or not own(c):
        return
    fi, di, va = spec
    args = list(c.get_arguments())
    if len(args) <= fi:
        return
    row = dict(file=C.rel(c.location.file.name), line=c.location.line, fn=fn, callee=name, nargs=len(args) - fi - 1,
               va=va, args=[], fmt=None, sym=None, dst=None, dst_exact=False)
    fa = peel_all(args[fi])
    if fa is not None and fa.kind == K.STRING_LITERAL:
        row["fmt"] = text_of(unescape(fa.spelling))
    elif fa is not None and fa.kind != K.ARRAY_SUBSCRIPT_EXPR:
        d = first_declref(args[fi])
        if d is not None:
            row["sym"] = d.spelling
            row["sym_static"] = d.linkage == ci.LinkageKind.INTERNAL
            row["sym_file"] = C.rel(d.location.file.name) if d.location.file else None
            if d.semantic_parent is not None and d.semantic_parent.kind != K.TRANSLATION_UNIT and d.is_definition():
                lb = init_bytes(d)          # a local `const char *fmt = "..."` / `char fmt[] = "..."`
                if lb is not None:
                    row["fmt"], row["sym"] = text_of(lb), None
    for a in args[fi + 1:]:
        pa = strip(a)
        cls, sz = tcls(pa.type)
        pp = peel_all(a)
        lit0 = False
        if pp is not None and pp.kind == K.INTEGER_LITERAL:
            tk = [t.spelling for t in pp.get_tokens()]
            lit0 = bool(tk) and tk[0].rstrip("uUlL") == "0"
        src, ex = ser(a) if cls == "ptr" else (None, False)
        row["args"].append(dict(cls=cls, size=sz, type=pa.type.spelling, lit0=lit0, src=src, exact=ex))
    if di is not None and len(args) > di:
        row["dst"], row["dst_exact"] = ser(args[di])
    out["calls"].append(row)
    out["callees"][name] += 1


# --- evaluation ------------------------------------------------------------------------------------------------------

def merge(results):
    glob, stat, calls = {}, {}, []
    callees = collections.Counter()
    for r in results:
        for v in r["vars"]:
            if v["static"]:
                stat.setdefault((v["file"], v["name"]), v["text"])
            else:
                glob.setdefault(v["name"], v["text"])
        calls += r["calls"]
        callees.update(r["callees"])
    return glob, stat, calls, callees


def resolve(c, glob, stat):
    if c["fmt"] is not None:
        return c["fmt"], None
    s = c.get("sym")
    if s is None:
        return None, None
    t = stat.get((c.get("sym_file"), s)) if c.get("sym_static") else glob.get(s)
    return t, s


def expect_bad(conv, mod, arg):
    """None when the argument matches the conversion, else (rank, why)."""
    cls, sz, ty = arg["cls"], arg["size"], arg["type"]
    if cls == "?":
        return None
    if conv in "sS":
        if cls == "i" and not arg["lit0"]:
            return (("proved" if sz <= 4 else "likely"),
                    "%%%s given an integer (%s, %d bits): %s" % (
                        conv, ty, sz * 8, "a pointer cut to 32 bits on LP64" if sz <= 4 else "no pointer type, unchecked"))
        if cls == "f":
            return "proved", "%%%s given a float (%s)" % (conv, ty)
        return None
    if conv in "fFeEgGaA":
        if cls in ("i", "ptr"):
            return "proved", "%%%s given %s (%s): the host reads a floating-point register" % (
                conv, "an integer" if cls == "i" else "a pointer", ty)
        return None
    if conv in "diuoxXc":
        if cls == "f":
            return "likely", "%%%s given a float (%s): the host reads an integer register" % (conv, ty)
        if mod in ("ll", "j", "z", "t", "l"):
            if cls == "i" and sz <= 4:
                return (("proved" if mod == "ll" else "likely"),
                        "%%%s%s given a 32-bit integer (%s): retail's long is 32 bits, the host reads 64" % (mod, conv, ty))
            return None
        if cls == "ptr":
            return "likely", "%%%s given a pointer (%s): cut to 32 bits, prints the host address" % (conv, ty)
        return None
    if conv == "p":
        if cls == "i" and sz <= 4 and not arg["lit0"]:
            return "likely", "%%p given a 32-bit integer (%s): the host reads 64 bits" % ty
    return None


def rows_for(calls, glob, stat, checks):
    rows, unresolved = [], []
    seen = collections.Counter()
    for c in calls:
        fmt, sym = resolve(c, glob, stat)
        if fmt is None:
            unresolved.append(c)
            # the format is unknown but the destination is still passed as a source: a `%s` very likely reads it
            if c["dst"] and c["callee"] in DST_FUNCS and "DST=SRC" in checks:
                for ai, a in enumerate(c["args"]):
                    if a["src"] == c["dst"]:
                        lab = c.get("sym") or "?"
                        k = "%s|%s|DST=SRC|%s arg%d" % (c["file"], c["fn"], lab, ai + 1)
                        seen[k] += 1
                        rows.append(dict(file=c["file"], line=c["line"], fn=c["fn"], callee=c["callee"], fmt=None, sym=c.get("sym"),
                                         check="DST=SRC", rank="likely", key=k if seen[k] == 1 else "%s#%d" % (k, seen[k]),
                                         msg="%s(%s): the destination is also passed as argument %d (format unresolved)"
                                             % (c["callee"], lab, ai + 1)))
            continue
        cv = convs(fmt)
        need = sum(1 + st for (_, _, st) in cv)
        have = c["nargs"]
        label = (sym or fmt).encode("unicode_escape").decode("ascii")
        base = dict(file=c["file"], line=c["line"], fn=c["fn"], callee=c["callee"], fmt=fmt, sym=sym)

        def add(check, rank, msg, detail=""):
            if check not in checks:
                return
            k = "%s|%s|%s|%s" % (c["file"], c["fn"], check, label + detail)
            seen[k] += 1
            key = k if seen[k] == 1 else "%s#%d" % (k, seen[k])
            rows.append(dict(base, check=check, rank=rank, key=key,
                             msg="%s(%s%s): %s" % (c["callee"], label, " = %r" % fmt[:70] if sym else "", msg)))

        # variadic arguments are taken by register class (AAPCS64 and PowerPC alike): the n-th integer/pointer
        # conversion reads the n-th integer/pointer argument, the n-th floating-point one the n-th float
        gp_conv, fp_conv, gp_arg, fp_arg = [], [], [], []
        for (conv, mod, st) in cv:
            gp_conv += [("d", "", None)] * st
            (fp_conv if conv in "fFeEgGaA" else gp_conv).append((conv, mod, len(gp_conv)))
        for ai, a in enumerate(c["args"]):
            if a["cls"] == "f":
                fp_arg.append(ai)
            elif a["cls"] != "?":
                gp_arg.append(ai)
        scan = c["callee"] in SCANNERS
        if not c["va"]:
            if need > have:
                add("MISSING", "proved", "%d argument(s) read by %s, %d passed: retail reads residual registers, "
                    "the host reads garbage" % (need, " ".join("%" + x[1] + x[0] for x in cv), have))
            elif have > need and not scan:
                add("EXCESS", "coincidence", "%d argument(s) for %d conversion(s)" % (have, need))
            if need == have and not scan and (len(gp_conv) != len(gp_arg) or len(fp_conv) != len(fp_arg)) \
                    and len(gp_arg) + len(fp_arg) == have:
                add("TYPE", "proved", "%d integer/pointer and %d floating-point conversion(s) (%s) for %d integer/pointer "
                    "and %d floating-point argument(s): the host reads the register class of the conversion"
                    % (len(gp_conv), len(fp_conv), " ".join("%" + x[1] + x[0] for x in cv), len(gp_arg), len(fp_arg)),
                    " classes")
            elif not scan:
                for (conv, mod, _), ai in zip(gp_conv, gp_arg):
                    r = expect_bad(conv, mod, c["args"][ai]) if conv else None
                    if r:
                        add("TYPE", r[0], "argument %d: %s" % (ai + 1, r[1]), " arg%d" % (ai + 1))
        if c["dst"] and c["callee"] in DST_FUNCS:
            for (conv, mod, _), ai in zip(gp_conv, gp_arg):
                if conv == "s" and c["args"][ai]["src"] == c["dst"]:
                    ex = c["dst_exact"] and c["args"][ai]["exact"]
                    add("DST=SRC", "proved" if ex else "likely",
                        "the destination is also the source of conversion %d (%s)" % (
                            ai + 1, "same expression" if ex else "same object, shifted"), " arg%d" % (ai + 1))
    return rows, unresolved


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("fmtargs_triage: every entry needs a `why`: %r" % (r,))
    return out


def main():
    checks = set((opt("--check") or "MISSING,EXCESS,TYPE,DST=SRC").split(","))
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--check"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = source_files([], data=True)        # data units define the formats: the whole tree is read, --only narrows the report
    files += [f for f in explicit if f not in files and Path(f).exists()]
    results = list(scan(files, per_file, label="files", cache=True))
    glob, stat, calls, callees = merge(results)
    if "--list-callees" in sys.argv:
        for n, k in sorted(callees.items(), key=lambda x: -x[1]):
            print("%5d %s%s" % (k, n, "" if n in KNOWN else "  (discovered)"))
        return
    rows, unresolved = rows_for(calls, glob, stat, checks)
    only = opt("--only")
    if explicit:
        rows = [r for r in rows if r["file"] in explicit]
    elif only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "fmtargs_triage.json"))
    for r in rows:
        for t in triage:
            if fnmatch.fnmatch(r["file"], t["file"]) and t.get("fn", r["fn"]) == r["fn"] \
                    and t.get("callee", r["callee"]) == r["callee"] and t.get("check", r["check"]) == r["check"] \
                    and (not t.get("fmt") or t["fmt"] in r["key"]) and r["rank"] in ("proved", "likely"):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    bycheck = collections.Counter((r["check"], r["rank"]) for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %-7s %s:%d %s: %s" % (r["rank"], r["check"], r["file"], r["line"], r["fn"], r["msg"]))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")))
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycheck.get((c, k), 0)) for k in
                                            ("proved", "likely", "triaged", "coincidence")))
                    for c in ("MISSING", "EXCESS", "TYPE", "DST=SRC")))
    print("%d format calls, %d resolved, %d unresolved (a local pointer, a table element, a parameter)"
          % (len(calls), len(calls) - len(unresolved), len(unresolved)))
    if "--unresolved" in sys.argv:
        for c in unresolved:
            print("unresolved %s:%d %s: %s(%s)" % (c["file"], c["line"], c["fn"], c["callee"], c.get("sym") or "?"))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# fmtargs_audit (tools/portable/fmtargs_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | check | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["check"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
