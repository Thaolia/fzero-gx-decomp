#!/usr/bin/env python3
"""Host-arm aliases of MWCC-arm objects that designate another retail object (the M-154 class 52, r770).

M-154 (Time Attack ghost save): ghost.c defines, under MWCC, the static table
`fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_handlers[17]` (17 logic handlers: retail `lbl_1_data_3E358 + 0x98`) and, in the host arm,
`#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_handlers ((GhostHandler *)&lbl_1_data_3E434)`: the display table of the same data
block. Every code line is right alone; the host indexed the wrong table, the logic handlers never ran and no ghost file was created.
Nothing compared the two arms of an `#ifdef __MWERKS__` pair.

What it reads. Every pair `#ifdef __MWERKS__ ... #else ... #endif` of every unit source (also `#ifndef`, `#if defined(__MWERKS__) || ...`:
the arm that holds under MWCC is the "MWCC arm") and, per C name that the MWCC arm defines (initialiser or storage) or declares and the host arm
gives again (a `#define`: cast alias, `FZGX_OWNER` + offset, member of a data unit; an `extern`; another definition): an alias. Per alias:

  A-addr    The retail address the MWCC arm means is read from the NAME (`<fn>__<sym>__fzgx_offset_<HEX>` = sym + HEX, `__fzgx_obj_<sym>`,
            `pool_data_<sym>_<HEX>`), else from the `pool` map of config/GFZE01/units.json, else, for the `pool_native_<sym>_<x>` statics of one
            collapsed pool, from the chain of the `_gap_<HEX>` statics (a static sits at the previous one's offset + its PPC32 size; a `gap_<HEX>`
            name states its own offset and checks the chain: ghost.c's handlers = gap_0 + 0x98 = the next gap's name, 0xDC - 0x44). The retail
            address the host arm designates is read from the compiler: `const void *const p = (const void *)(ALIAS);` is appended to the source
            and compiled with clang for powerpc-none-eabi (the port's 32-bit probe: retail's layout, the host arm active); the relocation
            `sym + off` is resolved with config/GFZE01/*/symbols.txt to (module, section, address). Different = the host reads another object.
  A-bundle  A host-only object that bundles a retail range (`fzgx_dvd_bss`, `bg_cas_state`) is reached by aliases `bundle + off` whose names state
            their retail address: (address - offset) must be one start for every alias of the bundle; the minority is the one that reaches
            something else than its name says.
  B-content The MWCC arm's initialiser, when it is data (not the `= 0` / `= {1}` / null-pointer placeholder of a private pool copy), is flattened
            at the PPC32 offsets (symbols, ints, floats, strings) and compared with the retail image at the address the host arm designates (the
            dtk asm of the split units, build/GFZE01/**/asm), or, for a host arm that is a definition with an initialiser, leaf by leaf with it
            (same length and kinds). Only the listed extent is compared.
  C-lp64    The same probe compiled for aarch64 gives the host offset N into the target; the member of the target's declared type (the unit's
            own declaration, else the data unit's definition) that covers N on the host must be the member that covers the retail offset M on PPC32
            (path of fields and indices). A raw `+ 0x8` over a pointer, `+ 12` for `+ 3 * sizeof(void *)`: the host reads the member before.
  D-elem    The C type of the alias in the PPC32 view against the MWCC object's: another element size or class (float / pointer / integer) = an
            index or a read goes to another type. D-size (same elements, another length: a window of the object) is only counted.

Ranks. proved (A, B, A-bundle) = high, likely (C with two typed paths, D-elem) = med, triaged (aliasarm_triage.json: [{file, name (regex), tier?,
why}], `why` mandatory) = info. Not findings, listed by `--all` and counted: scaffold (every use of the alias is in `.fzgxpool` code MWCC links out:
a layout primer, never run), unused (no use outside the pair), weak (the target's declared type is a pad or byte array at one of the two layouts:
the host layout cannot be judged from the declaration), extent (D-size), decl (two declarations of one object: decl/hdr/extsize judge those).

Not seen: an alias written inside a function body; a name that is a macro in both arms (counted); a pair in a header (counted); a host arm that
redefines the alias later in the file (the probe is appended at the end of the file); an alias whose address is not a constant expression or names
a host-only symbol alone (counted as unprovable); bss (no content tier, address and layout only); the object a macro names by a member of a
host struct whose members are not `at_HEX`/`unk_HEX` of the same type view.

Usage (decomp root):
  python3 tools/portable/aliasarm_audit.py [F.c ...] [--only SUBSTR] [--jobs N] [--json OUT] [--md OUT] [--aliases OUT]
        [--triage F | --no-triage] [--all]
  F.c      audit these files (any path of the tree, also one that units.json does not know: the pre-fix ghost.c of a test); `--file F.c ...` too
  --all    print the non-findings too
Exit status 0 (rows are a report).
"""
import json
import multiprocessing
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))
import _clang as C  # noqa: E402

ci, K = C.ci, C.K
ROOT = C.ROOT
TRIAGE = HERE / "aliasarm_triage.json"
SECTS = r"(?:data|bss|rodata|sdata2|sdata|sbss2|sbss|ctors|dtors|text)"
LBL = re.compile(r"(?:lbl|fn)_(?:\d+_%s_[0-9A-F]+|\d+_[0-9A-F]+|[0-9A-F]{8})" % SECTS)
CLANG = os.environ.get("FZGX_CLANG") or "clang-21"


def opt(name, default=None):
    a = sys.argv
    return a[a.index(name) + 1] if name in a[:-1] else default


# ---- retail symbols ---------------------------------------------------------------------------------------------------------

_SYMS = None


def symbols():
    """name -> (module, section, address) from config/GFZE01/**/symbols.txt (DOL: module 'dol')"""
    global _SYMS
    if _SYMS is None:
        t = {}
        for p in sorted((ROOT / "config/GFZE01").glob("**/symbols.txt")):
            mod = p.parent.name if p.parent.name != "GFZE01" else "dol"
            for ln in p.read_text(errors="replace").splitlines():
                m = re.match(r"^(\S+) = \.(\w+):0x([0-9A-Fa-f]+);", ln)
                if m and m.group(1) not in t:
                    t[m.group(1)] = (mod, m.group(2), int(m.group(3), 16))
        _SYMS = t
    return _SYMS


_MODNUM = None


def addr_of(sym, off):
    """(module, section, address + off) of a retail symbol; a `lbl_<n>_<section>_<HEX>` that symbols.txt does not list (an address inside
    another object) is read from its own name"""
    global _MODNUM
    s = symbols().get(sym)
    if s:
        return (s[0], s[1], s[2] + off)
    m = re.fullmatch(r"lbl_(\d+)_(%s)_([0-9A-F]+)" % SECTS, sym)
    if m:
        if _MODNUM is None:
            _MODNUM = {}
            for n, v in symbols().items():
                mm = re.match(r"(?:lbl|fn)_(\d+)_", n)
                if mm and v[0] != "dol":
                    _MODNUM.setdefault(mm.group(1), v[0])
        if m.group(1) in _MODNUM:
            return (_MODNUM[m.group(1)], m.group(2), int(m.group(3), 16) + off)
    return None


def fmt_addr(a):
    if not a:
        return "?"
    return "%s:.%s:0x%X" % a if len(a) == 3 else "%s%+d" % a


def decode_name(name):
    """(retail symbol, offset, certain): the retail object a pool / interior name spells. `certain` = the name states the offset
    (`__fzgx_offset_<HEX>`, `__fzgx_obj_<sym>`, a bare `<fn>__<sym>`, `pool_data_<sym>_<HEX>`); a `pool_native_<sym>_<x>` names the pool's
    first object only (offset from the gap chain)."""
    off, base = 0, name
    m = re.search(r"__fzgx_offset_([0-9A-F]+)$", name)
    if m:
        off, base = int(m.group(1), 16), name[:m.start()]
    toks = list(LBL.finditer(base))
    if not toks or addr_of(toks[-1].group(0), 0) is None:
        return None
    t = toks[-1]
    tail, head = base[t.end():], base[:t.start()]
    certain = True
    if not m and tail:
        m2 = re.fullmatch(r"_([0-9A-F]+)", tail)
        if "pool_data" in head and m2:
            off = int(m2.group(1), 16)
        else:
            certain = False
    if "pool_native" in head:
        certain = False
    return t.group(0), off, certain


# ---- the pairs of a file ----------------------------------------------------------------------------------------------------

def find_pairs(lines):
    """[{start, els, end, neg}]: every `#if*` with __MWERKS__ in its condition and an `#else`/`#elif`; 1-based directive lines. `neg`:
    the first arm is the host arm (`#ifndef`, `!defined(__MWERKS__)`). The retail arm is the arm that holds under MWCC."""
    stack, out = [], []
    for i, l in enumerate(lines, 1):
        m = re.match(r"\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)", l)
        if not m:
            continue
        d, rest = m.groups()
        if d in ("if", "ifdef", "ifndef"):
            neg = d == "ifndef" or bool(re.search(r"!\s*defined\s*\(?\s*__MWERKS__", rest))
            stack.append({"start": i, "mw": "__MWERKS__" in rest, "neg": neg, "els": None})
        elif d in ("else", "elif") and stack:
            if stack[-1]["els"] is None:
                stack[-1]["els"] = i
        elif d == "endif" and stack:
            b = stack.pop()
            if b["mw"] and b["els"] is not None:
                b["end"] = i
                a1, a2 = (b["start"] + 1, b["els"] - 1), (b["els"] + 1, i - 1)
                b["mw_range"], b["host_range"] = (a2, a1) if b["neg"] else (a1, a2)
                out.append(b)
    return out


def owner_pair(pairs, line, which):
    """the innermost pair whose `which` arm holds `line`"""
    best = None
    for p in pairs:
        a, b = p[which]
        if a <= line <= b and (best is None or (b - a) < (best[which][1] - best[which][0])):
            best = p
    return best


def toplevel_vars(tu, path):
    rp = os.path.realpath(path)
    for c in tu.cursor.get_children():
        if c.kind == K.VAR_DECL and c.location.file and os.path.realpath(c.location.file.name) == rp:
            yield c


def init_tokens(c):
    """the tokens of the initialiser of a variable declaration (after the top-level `=`), or None"""
    toks = [t.spelling for t in c.get_tokens() if t.kind != ci.TokenKind.COMMENT]
    depth = 0
    for i, t in enumerate(toks):
        if t in "([{":
            depth += 1
        elif t in ")]}":
            depth -= 1
        elif t == "=" and depth == 0:
            return toks[i + 1:]
    return None


def is_array(t):
    return t.get_canonical().kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY)


def elem_info(t):
    """(is array, element size, class of the element) of a type: class f (float), p (pointer), r (record), i (integer / other)"""
    c = t.get_canonical()
    arr = c.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY)
    while c.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
        c = c.get_array_element_type().get_canonical()
    k = c.kind
    cl = "f" if k in (ci.TypeKind.FLOAT, ci.TypeKind.DOUBLE, ci.TypeKind.LONGDOUBLE) else "p" if k == ci.TypeKind.POINTER else "r" if k == ci.TypeKind.RECORD else "i"
    return arr, c.get_size(), cl


def obj_row(c):
    """what the audit keeps of an object declaration (picklable)"""
    it = init_tokens(c)
    extern = c.storage_class == ci.StorageClass.EXTERN and it is None
    t = c.type
    return {"name": c.spelling, "line": c.location.line, "kind": "extern" if extern else ("init" if it is not None else "storage"),
            "array": is_array(t), "elem": elem_info(t), "size": t.get_size(), "align": t.get_align(), "type": t.spelling, "init": it}


def placeholder(o):
    """`= 0` / `= {0}` / `= {1}` / `= {{0}}`: the private copy of an object whose pool bytes the build empties; the value is a dummy, not data"""
    t = [x for x in (o["init"] or []) if x not in ("{", "}")]
    return len(t) == 1 and re.fullmatch(r"[01]", t[0]) is not None


def macro_names(lines, a, b):
    out = {}
    i = a
    while i <= b:
        m = re.match(r"\s*#\s*define\s+(\w+)(.*)$", lines[i - 1])
        if m:
            body = m.group(2)
            j = i
            while body.rstrip().endswith("\\") and j < b:
                j += 1
                body += " " + lines[j - 1]
            out[m.group(1)] = (i, body)
            i = j
        i += 1
    return out


# ---- probes -----------------------------------------------------------------------------------------------------------------

def compile_probe(src_text, srcdir, aliases, args, workdir, tag):
    """Compile the source with one probe line per alias for the target of `args`; {idx: (symbol|None, offset|value)}. A probe that
    does not compile (not a constant address) is dropped and the file compiled again."""
    src_text = src_text.rstrip("\n") + "\n"
    n0 = src_text.count("\n")
    drop = set()
    res = {}
    for _ in range(3):
        probe = []
        order = []
        for i, a in enumerate(aliases):
            forms = ["b"] if not a["mw"]["array"] else ["a", "b"]
            for f in forms:
                if (i, f) in drop:
                    continue
                e = "(const void *)(%s)" % a["name"] if f == "a" else "(const void *)&(%s)" % a["name"]
                probe.append("const void *const __aa_%d_%s = %s;" % (i, f, e))
                order.append((i, f))
        text = src_text + "\n".join(probe) + "\n"
        pc = Path(workdir) / (tag + ".c")
        pc.write_text(text)
        out = Path(workdir) / (tag + ".s")
        p = subprocess.run(["nice", "-n", "15", CLANG, "-S", "-o", str(out), "-x", "c", "-w", "-O0", "-ferror-limit=0",
                            "-fno-color-diagnostics", "-I", srcdir] + args + [str(pc)], capture_output=True, text=True, errors="replace")
        if p.returncode == 0:
            break
        bad = set()
        for m in re.finditer(r"%s:(\d+):\d+: error" % re.escape(str(pc)), p.stderr):
            ln = int(m.group(1))
            if ln >= n0 + 1:
                bad.add(order[ln - n0 - 1])
            else:
                return {"__tu_error__": re.sub(r"\s+", " ", p.stderr.strip().splitlines()[0] if p.stderr.strip() else "?")}
        if not bad:
            return {"__tu_error__": (p.stderr.strip().splitlines() or ["?"])[-1][:200]}
        drop |= bad
    else:
        return {"__tu_error__": "probe drop loop"}
    asm = out.read_text()
    for m in re.finditer(r"^__aa_(\d+)_([ab]):\n(?:\s*\.[^\n]*\n)*?\s*\.(?:long|xword|quad|word|4byte|8byte)\s+([^\n#/]+)", asm, re.M):
        i, f, v = int(m.group(1)), m.group(2), m.group(3).strip()
        mm = re.fullmatch(r"([A-Za-z_.$][\w.$]*)(?:\s*([+-])\s*(0x[0-9a-fA-F]+|\d+))?", v)
        if mm:
            r = (mm.group(1), (int(mm.group(3), 0) * (1 if mm.group(2) != "-" else -1)) if mm.group(3) else 0)
        else:
            try:
                r = (None, int(v, 0))
            except ValueError:
                continue
        if i not in res or (res[i][0] is None and r[0] is not None):
            res[i] = r
    return res


# ---- the pool map of units.json ---------------------------------------------------------------------------------------------

_POOL = None


def pool_map():
    """private pool name -> (retail symbol, offset), config/GFZE01/units.json `pool`"""
    global _POOL
    if _POOL is None:
        _POOL = {}
        for u in json.loads((ROOT / "config/GFZE01/units.json").read_text()):
            for k, v in (u.get("pool") or {}).items():
                m = re.fullmatch(r"([\w$]+)(?:\+0x([0-9A-Fa-f]+))?", v)
                if m and not k.startswith("..."):
                    _POOL.setdefault(k, (m.group(1), int(m.group(2) or "0", 16)))
    return _POOL


def family(name):
    for f, pat in (("pool_native", "pool_native"), ("pool_data", "pool_data"), ("pool_init", "pool_init"),
                   ("fzgx_obj", "fzgx_obj"), ("fzgx_offset", "__fzgx_offset_"), ("pool_other", "_pool_")):
        if pat in name:
            return f
    return "other"


def chain_addresses(objs):
    """{name: (sym, off)} for the `pool_native_<sym>_<label>` statics of one file that hang on a `_gap_<HEX>` anchor: the offset of a
    static is the previous one's offset + its PPC32 size (aligned to its own alignment); a `gap_<HEX>` name states its offset and
    checks the chain. {name: None} for a group whose chain disagrees with its own gap names."""
    groups = {}
    for o in objs:
        m = re.match(r"^(.*?)_?_?fzgx_pool_native_(.+)$", o["name"])
        if not m:
            continue
        dm = decode_name(o["name"])
        if not dm or dm[0] not in symbols():
            continue
        groups.setdefault((m.group(1), dm[0]), []).append(o)
    out = {}
    for (pre, sym), v in groups.items():
        v.sort(key=lambda o: o["line"])
        off, ok, anchored = None, True, False
        res = {}
        for o in v:
            g = re.search(r"_gap_([0-9A-F]+)$", o["name"])
            if off is not None:
                off = (off + o["align"] - 1) // o["align"] * o["align"] if o["align"] > 0 else off
            if g:
                if off is not None and off != int(g.group(1), 16):
                    ok = False
                off, anchored = int(g.group(1), 16), True
            if off is not None:
                res[o["name"]] = (sym, off)
                off += max(o["size"], 0)
        for n, r in res.items():
            out[n] = r if (ok and anchored) else None
    return out


# ---- one file ---------------------------------------------------------------------------------------------------------------

def analyze(path):
    """rows of one source (picklable): one per alias name, with both addresses; plus the file's counters"""
    lines = Path(path).read_text(errors="replace").split("\n")
    pairs = find_pairs(lines)
    st = {"pairs": len(pairs), "mw_objs": 0, "aliases": 0, "tu_error": "", "macro_pairs": 0}
    for q in pairs:
        st["macro_pairs"] += len(set(macro_names(lines, *q["mw_range"])) & set(macro_names(lines, *q["host_range"])))
    if not pairs:
        return [], st
    rel = C.rel(path) or str(path)
    idx = ci.Index.create()
    opts = ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES
    tum = idx.parse(path, args=C.ppc_args() + ["-D__MWERKS__", "-Wno-everything"], options=opts)
    tuh = idx.parse(path, args=C.ppc_args() + ["-Wno-everything"], options=opts)
    mw_objs, host_objs, native = [], {}, []
    mw_cur, host_cur, host_cur_a = {}, {}, {}
    tua = idx.parse(path, args=list(C.ARGS) + ["-Wno-everything"], options=opts)
    for c in toplevel_vars(tua, path):
        p = owner_pair(pairs, c.location.line, "host_range")
        if p is not None:
            host_cur_a[(p["start"], c.spelling)] = c
    for c in toplevel_vars(tum, path):
        if "pool_native" in c.spelling:
            native.append(obj_row(c))
        p = owner_pair(pairs, c.location.line, "mw_range")
        if p is not None:
            o = obj_row(c)
            o["pair"] = p["start"]
            mw_objs.append(o)
            mw_cur[(p["start"], o["name"])] = c
    for c in toplevel_vars(tuh, path):
        p = owner_pair(pairs, c.location.line, "host_range")
        if p is not None:
            host_objs[(p["start"], c.spelling)] = obj_row(c)
            host_cur[(p["start"], c.spelling)] = c
    st["mw_objs"] = len(mw_objs)
    chain = chain_addresses(native)
    aliases = []
    for o in mw_objs:
        p = next(q for q in pairs if q["start"] == o["pair"])
        mac = macro_names(lines, *p["host_range"])
        hk = None
        if o["name"] in mac:
            hk = "define"
        elif (p["start"], o["name"]) in host_objs:
            hk = "host-" + host_objs[(p["start"], o["name"])]["kind"]
        if hk is None:
            continue
        a = {"name": o["name"], "mw": o, "host": hk, "pair": p["start"], "file": rel, "line": o["line"], "family": family(o["name"])}
        # the retail address the MWCC arm means
        am, how = None, ""
        dm = decode_name(o["name"])
        if dm and dm[2]:
            am, how = addr_of(dm[0], dm[1]), "name"
        elif o["name"] in pool_map():
            s, off = pool_map()[o["name"]]
            am, how = addr_of(s, off), "pool"
        elif chain.get(o["name"]):
            s, off = chain[o["name"]]
            am, how = addr_of(s, off), "chain"
        a["am"], a["am_how"] = am, how
        a["am_base"] = dm[0] if dm else None
        a["leaves"] = a["leaves_err"] = a["host_leaves"] = None
        if o["kind"] == "init" and o["init"] and not placeholder(o):
            try:
                a["leaves"] = flatten(mw_cur[(p["start"], o["name"])].type, parse_init(o["init"]))
            except (ValueError, IndexError, KeyError) as e:
                a["leaves_err"] = str(e)
            hc = host_cur_a.get((p["start"], o["name"]))
            if hc is not None and init_tokens(hc):
                try:
                    a["host_leaves"] = flatten(hc.type, parse_init(init_tokens(hc)))
                except (ValueError, IndexError, KeyError):
                    pass
            if a["leaves"] is not None and dummy(a["leaves"]):
                a["leaves"], a["leaves_err"] = None, "dummy"
        aliases.append(a)
    st["aliases"] = len(aliases)
    if not aliases:
        return [], st
    text = "\n".join(lines)
    with tempfile.TemporaryDirectory(prefix="aliasarm") as wd:
        sd = str(Path(path).resolve().parent)
        pp = compile_probe(text, sd, aliases, C.ppc_args()[1:] if False else [x for x in C.ppc_args()], wd, "ppc")
        pa = compile_probe(text, sd, aliases, list(C.ARGS), wd, "a64")
    st["tu_error"] = pp.get("__tu_error__", "") or pa.get("__tu_error__", "")
    dt_p, dt_a = decl_types(tuh), decl_types(tua)
    for i, a in enumerate(aliases):
        for tag, res in (("ppc", pp), ("a64", pa)):
            r = res.get(i) if "__tu_error__" not in res else None
            a[tag] = r
        a["ah"] = None
        if a["ppc"] and a["ppc"][0] is not None:
            a["ah"] = addr_of(a["ppc"][0], a["ppc"][1])
        a["bad"], a["bad_unknown"], a["bad_vs"] = None, 0, ""
        if a["leaves"] is not None:
            if a["host"] == "host-init":
                a["bad"], a["bad_vs"] = compare_lists(a["leaves"], a["host_leaves"]), "host initializer"
            elif a["ah"] and a["ah"][1] in ("data", "rodata", "sdata", "sdata2"):
                img = leaves_image(a["leaves"], a["mw"]["size"])
                m_, s_, ad_ = a["ah"]
                a["bad"] = compare_images(img, lambda off: retail_cell(m_, s_, ad_ + off), img[2])
                a["bad_unknown"] = len(img[1])
                a["bad_vs"] = "retail image at %s" % fmt_addr(a["ah"])
        a["pathp"] = a["patha"] = None
        pp_, pa_ = a["ppc"], a["a64"]
        if pp_ and pa_ and pp_[0] is not None and pp_[0] == pa_[0] and pp_[0] in symbols():
            tp, ta = type_pair(pp_[0], tuh, tua, dt_p, dt_a, pp_[1])
            a["typed"] = bool(tp is not None and ta is not None and ta.get_size() > 0)
            if a["typed"]:
                a["pathp"], a["patha"] = locate(tp, pp_[1]), locate(ta, pa_[1])
            a["tsz"] = (tp.get_size() if tp is not None else None, ta.get_size() if ta is not None else None)
    # D: the C type of the alias in the PPC32 view against the MWCC object's: same byte count (a cast to a table of another length)
    tys = "\n".join("__typeof__(%s) *__aty_%d;" % (a["name"], i) for i, a in enumerate(aliases))
    ttext = text.rstrip("\n") + "\n" + tys + "\n"
    try:
        tut = idx.parse(path, args=C.ppc_args() + ["-Wno-everything", "-I", str(Path(path).resolve().parent)], unsaved_files=[(path, ttext)], options=opts)
        for c in tut.cursor.get_children():
            m = re.fullmatch(r"__aty_(\d+)", c.spelling or "")
            if c.kind == K.VAR_DECL and m:
                a = aliases[int(m.group(1))]
                pt = c.type.get_pointee()
                if pt.kind != ci.TypeKind.INVALID and pt.get_canonical().kind not in (ci.TypeKind.POINTER, ci.TypeKind.INT) or (
                        pt.get_canonical().kind == ci.TypeKind.INT and a["mw"]["size"] == 4):
                    a["alias_size"] = pt.get_size()
                    a["alias_elem"] = elem_info(pt)
    except Exception:
        pass
    flags = pool_flags(lines)
    for a in aliases:
        sus = (a["am"] and a["ah"] and a["am"] != a["ah"]) or a.get("bad") or a.get("alias_size") not in (None, a["mw"]["size"]) or a.get("alias_elem") not in (None, a["mw"]["elem"]) or (a.get("pathp") is not None and a["pathp"] != a["patha"])
        a["uses"] = use_stats(lines, flags, pairs, a["name"], a["pair"]) if sus else None
    return aliases, st


# ---- initialisers as retail bytes (tier B) ----------------------------------------------------------------------------------

def parse_init(toks):
    """tokens of an initialiser -> ('list', [items]) | ('expr', [tokens]); items split at top-level commas"""
    pos = 0

    def expr():
        nonlocal pos
        depth, out = 0, []
        while pos < len(toks):
            t = toks[pos]
            if t in ("(", "["):
                depth += 1
            elif t in (")", "]"):
                depth -= 1
            elif depth == 0 and t in (",", "}"):
                break
            out.append(t)
            pos += 1
        return ("expr", out)

    def lst():
        nonlocal pos
        pos += 1                     # {
        items = []
        while pos < len(toks) and toks[pos] != "}":
            if toks[pos] == "{":
                items.append(lst())
            else:
                items.append(expr())
            if pos < len(toks) and toks[pos] == ",":
                pos += 1
        pos += 1                     # }
        return ("list", items)
    if not toks:
        return None
    return lst() if toks[0] == "{" else expr()


def c_string(tok):
    body = tok[1:-1]
    out = bytearray()
    i = 0
    while i < len(body):
        ch = body[i]
        if ch != "\\":
            out += ch.encode("latin-1", "replace") if ord(ch) < 256 else ch.encode("utf-8")
            i += 1
            continue
        i += 1
        e = body[i]
        if e in "01234567":
            j = i
            while j < len(body) and j < i + 3 and body[j] in "01234567":
                j += 1
            out.append(int(body[i:j], 8) & 0xFF)
            i = j
        elif e == "x":
            j = i + 1
            while j < len(body) and body[j] in "0123456789abcdefABCDEF":
                j += 1
            out.append(int(body[i + 1:j], 16) & 0xFF)
            i = j
        else:
            out.append({"n": 10, "t": 9, "r": 13, "a": 7, "b": 8, "f": 12, "v": 11, "\\": 92, "'": 39, '"': 34, "?": 63}.get(e, ord(e)))
            i += 1
    return bytes(out)


def match_paren(t, i):
    d = 0
    for j in range(i, len(t)):
        d += t[j] == "("
        d -= t[j] == ")"
        if d == 0:
            return j
    return -1


def strip_casts(toks):
    """the operand of an initialiser expression: casts, `&`, parentheses and FZGX_BE*_WORD( ) removed"""
    t = list(toks)
    while t:
        if t[0] == "&":
            t = t[1:]
        elif t[0] == "(":
            j = match_paren(t, 0)
            if j < 0:
                return t
            if j == len(t) - 1:
                t = t[1:-1]
            elif t[1:j] and all(re.fullmatch(r"[A-Za-z_]\w*|\*", x) for x in t[1:j]):
                t = t[j + 1:]                  # a cast
            else:
                return t
        elif len(t) > 3 and re.fullmatch(r"FZGX_BE\d+_WORD|FZGX_BE\d+", t[0]) and t[1] == "(" and match_paren(t, 1) == len(t) - 1:
            t = t[2:-1]
        else:
            return t
    return t


def leaf_value(toks):
    """('i', int) | ('f', float) | ('s', symbol, addend) | ('str', bytes) | None"""
    t = strip_casts(toks)
    if not t:
        return None
    if len(t) == 1:
        x = t[0]
        if x.startswith('"'):
            return ("str", c_string(x))
        if x.startswith("'"):
            return ("i", c_string(x)[0])
        m = re.fullmatch(r"(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*", x)
        if m:
            return ("i", int(m.group(1), 0) if not re.fullmatch(r"0\d+", m.group(1)) else int(m.group(1), 8))
        m = re.fullmatch(r"(\d+\.\d*|\.\d+|\d+)(?:[eE][-+]?\d+)?[fF]?", x)
        if m:
            return ("f", float(re.sub(r"[fF]$", "", x)))
        if x == "NULL":
            return ("i", 0)
        if re.fullmatch(r"[A-Za-z_]\w*", x):
            return ("s", x, 0)
    if len(t) == 2 and t[0] == "-":
        v = leaf_value(t[1:])
        if v and v[0] in ("i", "f"):
            return (v[0], -v[1])
    if len(t) == 3 and t[1] in ("+", "-") and re.fullmatch(r"[A-Za-z_]\w*", t[0]):
        n = leaf_value(t[2:])
        if n and n[0] == "i":
            return ("s", t[0], n[1] if t[1] == "+" else -n[1])
    if all(x.startswith('"') for x in t):
        return ("str", b"".join(c_string(x) for x in t))
    return None


def flatten(ty, node, base=0, out=None, budget=None):
    """leaves [(offset, size, value)] of an initialiser of type `ty` (PPC32 layout): value as leaf_value, ('zero',) for the zero fill is
    not listed (compare treats an unlisted byte of the object as 0). Raises ValueError when the shape is not understood."""
    from collections import deque
    out = [] if out is None else out
    items = deque([node] if node[0] == "expr" else [node])

    def aggregate(t):
        return t.get_canonical().kind in (ci.TypeKind.RECORD, ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY)

    def fill(t, off, src):
        c = t.get_canonical()
        k = c.kind
        if k == ci.TypeKind.RECORD:
            fields = [f for f in c.get_fields()]
            if c.get_declaration().kind == ci.CursorKind.UNION_DECL:
                fields = fields[:1]
            for f in fields:
                if not src:
                    break
                if f.is_bitfield():
                    raise ValueError("bitfield")
                one(f.type, off + f.get_field_offsetof() // 8, src)
        elif k in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
            et = c.get_array_element_type()
            es = et.get_size()
            n = c.get_array_size() if k == ci.TypeKind.CONSTANTARRAY else 10 ** 9
            i = 0
            while src and i < n:
                one(et, off + i * es, src)
                i += 1
        else:
            raise ValueError("kind")

    def one(t, off, src):
        c = t.get_canonical()
        agg = aggregate(t)
        item = src[0]
        if agg:
            ek = c.get_array_element_type().get_canonical().kind if c.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY) else None
            if item[0] == "list":
                src.popleft()
                fill(t, off, deque(item[1]))
            elif item[0] == "expr" and ek in (ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U, ci.TypeKind.UCHAR, ci.TypeKind.SCHAR) \
                    and item[1] and item[1][0].startswith('"'):
                src.popleft()
                v = leaf_value(item[1])
                if not v or v[0] != "str":
                    raise ValueError("string")
                out.append((off, len(v[1]) + (1 if c.kind == ci.TypeKind.INCOMPLETEARRAY else 0), ("str", v[1])))
            else:
                fill(t, off, src)               # elided braces: the members take the next items
            return
        src.popleft()
        if item[0] == "list":
            if len(item[1]) > 1:
                raise ValueError("scalar list")
            if item[1]:
                sub = deque(item[1])
                one(t, off, sub)
            return
        v = leaf_value(item[1])
        if v is None or (c.kind == ci.TypeKind.POINTER and (v[0] == "str" or v == ("i", 0))):    # a null pointer here is a dummy
            out.append((off, t.get_size(), ("?",)))
        else:
            if c.kind in (ci.TypeKind.FLOAT, ci.TypeKind.DOUBLE) and v[0] == "i":
                v = ("f", float(v[1]))
            out.append((off, t.get_size(), v))
    one(ty, base, items)
    return out


def leaf_bytes(size, v, ty_kind=None):
    if v[0] == "i":
        return (v[1] & ((1 << (8 * size)) - 1)).to_bytes(size, "big")
    if v[0] == "f":
        return struct.pack(">f" if size == 4 else ">d", v[1])
    if v[0] == "str":
        return v[1][:size].ljust(size, b"\0")
    return None


# ---- the retail image: the dtk asm of the split units ------------------------------------------------------------------------

_ASMIDX = None
HDR = re.compile(r"^# \.(\w+):0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)\n\.obj (\S+),", re.M)


def asm_index():
    """{(module, section): sorted [(addr, size, name, file)]}"""
    global _ASMIDX
    if _ASMIDX is None:
        import bisect  # noqa: F401
        idx = {}
        for d in sorted((ROOT / "build/GFZE01").iterdir()):
            adir = d / "asm" if d.name != "asm" else d
            if not adir.is_dir() or (d.name == "gen" or d.name == "src"):
                continue
            mod = "dol" if d.name == "asm" else d.name
            for f in adir.rglob("*.s"):
                try:
                    txt = f.read_text(errors="replace")
                except OSError:
                    continue
                for m in HDR.finditer(txt):
                    sect = m.group(1)
                    if sect in ("data", "rodata", "sdata", "sdata2"):
                        idx.setdefault((mod, sect), []).append((int(m.group(2), 16), int(m.group(3), 16), m.group(4), str(f)))
        for v in idx.values():
            v.sort()
        _ASMIDX = idx
    return _ASMIDX


_OBJ = {}


def asm_object(mod, sect, addr):
    """(object start, {offset: ('b', byte) | ('s', symbol, addend)} sized) of the retail object holding addr, or None"""
    import bisect
    v = asm_index().get((mod, sect))
    if not v:
        return None
    i = bisect.bisect_right(v, (addr, 1 << 62, "", "")) - 1
    if i < 0 or not (v[i][0] <= addr < v[i][0] + max(v[i][1], 1)):
        return None
    start, size, name, f = v[i]
    key = (f, name)
    if key not in _OBJ:
        txt = Path(f).read_text(errors="replace")
        m = re.search(r"^\.obj %s,[^\n]*\n(.*?)^\.endobj %s" % (re.escape(name), re.escape(name)), txt, re.M | re.S)
        cells, off = {}, 0
        for ln in (m.group(1).split("\n") if m else []):
            ln = ln.split("#")[0].strip()
            if not ln.startswith("."):
                continue
            d, _, rest = ln.partition(" ")
            rest = rest.strip()
            if d == ".4byte":
                for x in [y.strip() for y in rest.split(",")]:
                    mm = re.fullmatch(r"(0[xX][0-9A-Fa-f]+|-?\d+)", x)
                    if mm:
                        for k, b in enumerate((int(x, 0) & 0xFFFFFFFF).to_bytes(4, "big")):
                            cells[off + k] = ("b", b)
                    else:
                        mm = re.fullmatch(r"([\w$.]+)(?:\+(0x[0-9A-Fa-f]+|\d+))?", x)
                        cells[off] = ("s", mm.group(1) if mm else x, int(mm.group(2), 0) if mm and mm.group(2) else 0)
                        for k in (1, 2, 3):
                            cells[off + k] = ("c",)
                    off += 4
            elif d in (".2byte", ".byte"):
                n = 2 if d == ".2byte" else 1
                for x in [y.strip() for y in rest.split(",")]:
                    for k, b in enumerate((int(x, 0) & ((1 << (8 * n)) - 1)).to_bytes(n, "big")):
                        cells[off + k] = ("b", b)
                    off += n
            elif d == ".float":
                for x in [y.strip() for y in rest.split(",")]:
                    for k, b in enumerate(struct.pack(">f", float(x))):
                        cells[off + k] = ("b", b)
                    off += 4
            elif d == ".double":
                for x in [y.strip() for y in rest.split(",")]:
                    for k, b in enumerate(struct.pack(">d", float(x))):
                        cells[off + k] = ("b", b)
                    off += 8
            elif d == ".skip":
                for k in range(int(rest, 0)):
                    cells[off + k] = ("b", 0)
                off += int(rest, 0)
            elif d in (".string", ".ascii"):
                b = c_string(rest[rest.index('"'):rest.rindex('"') + 1]) + (b"\0" if d == ".string" else b"")
                for k, x in enumerate(b):
                    cells[off + k] = ("b", x)
                off += len(b)
        _OBJ[key] = (cells, off)
    return start, _OBJ[key][0], _OBJ[key][1]


def image_cell(mod, sect, addr):
    r = asm_object(mod, sect, addr)
    if r is None:
        return None
    start, cells, size = r
    return cells.get(addr - start, ("b", 0) if addr - start < size else None)


def canon_sym(name, add=0):
    """(module, section, address) of the retail symbol a data word names (`<sym>__fzgx_offset_<HEX>` too), else (name, add)"""
    m = re.search(r"__fzgx_offset_([0-9A-F]+)$", name)
    base, k = (name[:m.start()], int(m.group(1), 16)) if m else (name, 0)
    a = addr_of(base, add + k)
    if a:
        return a
    dm = decode_name(name)
    if dm:
        return addr_of(dm[0], dm[1] + add) or (name, add)
    return (name, add)


def dummy(leaves):
    """every listed value is a placeholder (0, 1, NULL): the private copy of a pool object whose content the build never reads"""
    return all(v[0] == "i" and v[1] in (0, 1) or v[0] == "?" for _, _, v in leaves)


def norm_leaf(v):
    return ("i", v[1]) if v[0] == "i" else ("f", v[1]) if v[0] == "f" else ("s", canon_sym(v[1], v[2])) if v[0] == "s" else v


def compare_lists(mw, host):
    """[(index, text)]: the values of two initialisers leaf by leaf (the host arm in its own layout: a pointer is 8 bytes there, an
    int-text-as-doubles object is another list altogether); only lists of the same length and kinds are compared"""
    if host is None or len(mw) != len(host):
        return []
    if any(a[2][0] != b[2][0] for a, b in zip(mw, host)):
        return []
    bad = []
    for k, (a, b) in enumerate(zip(mw, host)):
        if "?" in (a[2][0], b[2][0]):
            continue
        if norm_leaf(a[2]) != norm_leaf(b[2]):
            bad.append((a[0], "MWCC arm leaf %d = %s, host arm %s" % (k, a[2][1:], b[2][1:])))
            if len(bad) >= 3:
                break
    return bad


def leaves_image(leaves, size):
    """{offset: ('b', byte) | ('s', canonical symbol) | ('c',)} of leaves, {offsets that are not understood}, extent"""
    img, unknown, ext = {}, set(), 0
    for off, sz, v in leaves:
        ext = max(ext, off + sz)
        if v[0] == "?":
            unknown.update(range(off, off + sz))
        elif v[0] == "s":
            img[off] = ("s", canon_sym(v[1], v[2]))
            for k in range(1, sz):
                img[off + k] = ("c",)
        else:
            b = leaf_bytes(sz, v)
            if b is None:
                unknown.update(range(off, off + sz))
                continue
            for k, x in enumerate(b):
                img[off + k] = ("b", x)
    return img, unknown, ext


def retail_cell(mod, sect, addr):
    c = image_cell(mod, sect, addr)
    if c is None:
        return None
    if c[0] == "s":
        return ("s", canon_sym(c[1], c[2]))
    return c


def compare_images(mw, other, size):
    """[(offset, text)] where two images differ over [0, size): `mw` is a dict, `other(off)` a cell or None (no data)"""
    img, unknown, ext = mw
    bad = []
    n = max(ext, size)
    for off in range(n):
        if off in unknown:
            continue
        a = img.get(off, ("b", 0))
        b = other(off)
        if b is None:
            break
        if a[0] == "c" and b[0] == "c":
            continue
        if a != b:
            def show(x):
                return ("symbol " + fmt_addr(x[1])) if x[0] == "s" else ("byte 0x%02X" % x[1] if x[0] == "b" else "continuation")
            bad.append((off, "MWCC arm %s, other %s" % (show(a), show(b))))
            if len(bad) >= 3:
                break
    return bad


# ---- layouts (tier C) -------------------------------------------------------------------------------------------------------

_DEFIDX = None


def data_unit_of(sym):
    """the data unit (src/**/data/*.c) that defines `sym`, or None"""
    global _DEFIDX
    if _DEFIDX is None:
        _DEFIDX = {}
        pat = re.compile(r'^__declspec\(section "[^"]*"\)\s+(?:const\s+)?[\w\s\*]+?\b(\w+)\s*(?:\[[^\]]*\]\s*)*(?:__attribute__\(\([^)]*\)\)\s*)*(?:=|;)', re.M)
        for f in sorted((ROOT / "src").glob("**/data/*.c")):
            for m in pat.finditer(f.read_text(errors="replace")):
                _DEFIDX.setdefault(m.group(1), str(f))
    return _DEFIDX.get(sym)


def decl_types(tu):
    """name -> type of every file-scope variable the unit sees (a complete type wins over an incomplete one)"""
    out = {}
    for c in tu.cursor.get_children():
        if c.kind == K.VAR_DECL:
            t = c.type
            if c.spelling not in out or (out[c.spelling].get_size() < 0 <= t.get_size()):
                out[c.spelling] = t
    return out


def locate(t, off, depth=0):
    """the member path of byte `off` inside a value of type `t` (fields by name, array elements by index, `=N` a byte inside a
    scalar, `<pad>` a byte no member covers)"""
    t = t.get_canonical()
    k = t.kind
    if depth > 12:
        return ("<deep>",)
    if k == ci.TypeKind.RECORD:
        for f in t.get_fields():
            ft = f.type
            fo = f.get_field_offsetof() // 8
            sz = ft.get_size()
            if f.is_bitfield():
                continue
            if fo <= off < fo + max(sz, 1):
                return (f.spelling or "<anon>",) + locate(ft, off - fo, depth + 1)
        return ("<pad>", off)
    if k in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
        et = t.get_array_element_type()
        es = et.get_size()
        if es <= 0:
            return ("[?]", off)
        return ("[%d]" % (off // es),) + locate(et, off % es, depth + 1)
    return ("=%d" % off,) if off else ()


def type_pair(sym, tuh, tua, dt_p, dt_a, off_p):
    """(ppc type, aarch64 type) of retail symbol `sym` that contain retail offset `off_p`: the unit's own declaration, else the data
    unit's definition (a byte array is the weakest declaration; a type that ends before the offset is no view of the object)."""
    def holds(t):
        return t is not None and t.get_size() > off_p

    def strong(t):
        c = t.get_canonical()
        if c.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
            return c.get_array_element_type().get_canonical().kind not in (ci.TypeKind.UCHAR, ci.TypeKind.SCHAR, ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U)
        return True
    cands = [(dt_p.get(sym), dt_a.get(sym))]
    f = data_unit_of(sym)
    if f:
        o = ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES
        cands.append((decl_types(C.parse_memo(f, C.ppc_args() + ["-Wno-everything"], o)).get(sym),
                      decl_types(C.parse_memo(f, list(C.ARGS) + ["-Wno-everything"], o)).get(sym)))
    best = None
    for tp, ta in cands:
        if tp is None or ta is None or not holds(tp):
            continue
        if strong(tp):
            return tp, ta
        best = best or (tp, ta)
    return best if best else (None, None)


def fmt_path(p):
    return ".".join(str(x) for x in p).replace(".[", "[") or "(whole)"


def pool_flags(lines):
    """per line: True inside code the MWCC build puts in `.fzgxpool` (a section mwld ignores: layout primers, never run)"""
    flags, region, depth, infn = [], False, 0, False
    for l in lines:
        if re.search(r'#\s*pragma\s+section\s+code_type\s+"\.fzgxpool"', l):
            region = True
        elif re.search(r'#\s*pragma\s+section\s+code_type\s+"\.text"', l):
            region = False
        if not infn and ".fzgxpool" in l and "declspec" in l and "{" in l:
            infn, depth = True, 0
        flags.append(region or infn)
        if infn:
            depth += l.count("{") - l.count("}")
            if depth <= 0 and ("}" in l):
                infn = False
    return flags


def use_stats(lines, flags, pairs, name, pair_start):
    """(uses outside the two arms of the alias's own pair, of which inside .fzgxpool code). A use in the body of another `#define` counts
    as a use outside the primers (code expands it anywhere)."""
    pat = re.compile(r"\b%s\b" % re.escape(name))
    arms = [r for p in pairs if p["start"] == pair_start for r in (p["mw_range"], p["host_range"])]
    n = m = 0
    for i, l in enumerate(lines, 1):
        if not pat.search(l):
            continue
        if re.match(r"\s*#", l):
            d = re.match(r"\s*#\s*define\s+(\w+)", l)
            if not d or d.group(1) == name:
                continue
            if any(a <= i <= b for a, b in arms):
                continue
            n += 1                          # another macro's body: not a primer use
            continue
        if any(a <= i <= b for a, b in arms):
            continue
        n += 1
        m += flags[i - 1]
    return n, m


def weak_path(p):
    return all(isinstance(x, int) or x.startswith(("[", "=", "<pad>", "pad")) for x in p)


def judge(a):
    """findings of one alias: [{tier, msg, rank}]"""
    out = []
    sz, mz = a.get("alias_size"), a["mw"]["size"]
    ae, me = a.get("alias_elem"), a["mw"]["elem"]
    if ae and me and ae[1] > 0 and me[1] > 0 and (ae[1] != me[1] or ae[2] != me[2]) and ae[2] != "r" and me[2] != "r":
        out.append({"tier": "D-elem", "rank": "likely", "msg": "the host alias is %s of %d-byte `%s` elements, the MWCC object %s of %d-byte `%s` elements (an index or a read goes to another type)" % (
            "an array" if ae[0] else "a scalar", ae[1], {"f": "float", "p": "pointer", "i": "integer"}[ae[2]],
            "an array" if me[0] else "a scalar", me[1], {"f": "float", "p": "pointer", "i": "integer"}[me[2]])})
    elif sz is not None and sz > 0 and mz > 0 and sz != mz:
        out.append({"tier": "D-size", "rank": "extent", "msg": "the host alias is %d byte(s) in the PPC32 view, the MWCC object is %d (`%s`)" % (sz, mz, a["mw"]["type"])})
    if a.get("bad"):
        out.append({"tier": "B-content", "rank": "proved",
                    "msg": "the MWCC arm lists data that differs from the %s: %s" % (
                        a["bad_vs"], "; ".join("+0x%X %s" % (o, t) for o, t in a["bad"]))})
    am, ah = a["am"], a["ah"]
    if am and ah and am != ah:
        out.append({"tier": "A-addr", "rank": "proved",
                    "msg": "MWCC arm means %s (%s), the host arm designates %s (ppc32 probe %s)" % (
                        fmt_addr(am), a["am_how"], fmt_addr(ah), "%s%+d" % (a["ppc"][0], a["ppc"][1]))})
    if a.get("pathp") is not None and a["pathp"] != a["patha"]:
        out.append({"tier": "C-lp64", "rank": "likely" if not (weak_path(a["pathp"]) or weak_path(a["patha"])) else "weak",
                    "msg": "retail +0x%X of `%s` is member %s, the host arm reaches +0x%X = member %s" % (
                        a["ppc"][1], a["ppc"][0], fmt_path(a["pathp"]), a["a64"][1], fmt_path(a["patha"]))})
    for r in out:
        if r["tier"] in ("D-elem", "D-size") and a["host"] in ("host-extern", "host-storage") and r["rank"] == "likely":
            r["rank"] = "decl"          # two declarations of one object: the declaration audits (decl, hdr, extsize) judge those
        u = a.get("uses")
        if r["rank"] in ("proved", "likely", "weak") and u is not None:
            if u[0] == 0:
                r["rank"] = "unused"
                r["msg"] += " [no use outside the #if arms]"
            elif u[0] == u[1]:
                r["rank"] = "scaffold"
                r["msg"] += " [all %d use(s) are in .fzgxpool code: a layout primer MWCC links out, never run]" % u[0]
    return out


def bundle_rows(aliases):
    """A-bundle: a host-only object (`fzgx_dvd_bss`, `bg_cas_state`) that bundles a retail range is reached through aliases `bundle + off`
    whose names state their retail address; (retail address - ppc32 offset) must be the one start for every alias of one bundle. The
    minority is the alias that reaches another object than its name says."""
    groups = {}
    for a in aliases:
        p = a.get("ppc")
        if a["am"] and p and p[0] is not None and p[0] not in symbols() and len(a["am"]) == 3:
            groups.setdefault((a["file"], p[0]), []).append(a)
    rows = []
    for (f, b), v in groups.items():
        base = {}
        for a in v:
            k = (a["am"][0], a["am"][1], a["am"][2] - a["ppc"][1])
            base.setdefault(k, []).append(a)
        if len(base) < 2:
            continue
        main = max(base, key=lambda k: len(base[k]))
        for k, lst in base.items():
            if k == main or len(lst) >= len(base[main]):
                continue
            for a in lst:
                rows.append({"file": f, "name": a["name"], "family": a["family"], "line": a["line"], "tier": "A-bundle", "rank": "proved",
                             "msg": "`%s` is the host object of the retail range starting at %s (%d aliases); this alias means %s (%s) but reaches %s%+d = start %s" % (
                                 b, fmt_addr(main), len(base[main]), fmt_addr(a["am"]), a["am_how"], b, a["ppc"][1], fmt_addr(k))})
    return rows


def run_file(path):
    try:
        return C.slotted(analyze)(path)
    except Exception as e:   # one broken file does not stop the audit
        return [], {"pairs": 0, "mw_objs": 0, "aliases": 0, "tu_error": "EXC %s: %s" % (type(e).__name__, str(e)[:120])}


def main():
    argv = sys.argv[1:]
    files = None
    valued = ("--only", "--jobs", "--json", "--md", "--triage", "--aliases", "--root", "--file")
    given = [str(Path(a).resolve()) for i, a in enumerate(argv) if a.endswith(".c") and (i == 0 or argv[i - 1] not in valued or argv[i - 1] == "--file")]
    if "--file" in argv:
        for f in argv[argv.index("--file") + 1:]:
            if f.startswith("--"):
                break
            if str(Path(f).resolve()) not in given:
                given.append(str(Path(f).resolve()))
    if given:
        files = given
    if files is None:
        files = [str(ROOT / f) for f in C.source_files(argv, data=True)]
    jobs = int(opt("--jobs", os.cpu_count() or 1))
    symbols(), pool_map(), asm_index(), data_unit_of("")      # built once, before the workers fork
    if jobs > 1 and len(files) > 1:
        with multiprocessing.get_context("fork").Pool(min(jobs, len(files))) as pool:
            results = pool.map(run_file, files, chunksize=1)
    else:
        results = [run_file(f) for f in files]
    rows, stats = [], {"files": len(files), "pairs": 0, "aliases": 0, "tu_errors": []}
    hp = 0
    for f in sorted((ROOT / "include").glob("**/*.h")):
        hp += len(find_pairs(f.read_text(errors="replace").split("\n")))
    stats["header_pairs"] = hp
    alias_dump = []
    fam = {}
    for f, (aliases, st) in zip(files, results):
        stats["pairs"] += st["pairs"]
        stats["aliases"] += st["aliases"]
        stats["macro_pairs"] = stats.get("macro_pairs", 0) + st.get("macro_pairs", 0)
        if st["tu_error"]:
            stats["tu_errors"].append((C.rel(f) or f, st["tu_error"]))
        for a in aliases:
            alias_dump.append(a)
            fam.setdefault(a["family"], [0, 0, 0, 0])
            fam[a["family"]][0] += 1
            if a["am"]:
                fam[a["family"]][1] += 1
            if a["ah"]:
                fam[a["family"]][2] += 1
            if a.get("typed"):
                fam[a["family"]][3] += 1
            for j in judge(a):
                rows.append({"file": a["file"], "name": a["name"], "family": a["family"], "line": a["line"], **j})
    stats["families"] = fam
    rows += bundle_rows(alias_dump)
    triage = [] if "--no-triage" in argv else (json.loads((Path(opt("--triage")) if "--triage" in argv else TRIAGE).read_text())
                                               if (Path(opt("--triage")) if "--triage" in argv else TRIAGE).exists() else [])
    for t in triage:
        if not t.get("why"):
            raise SystemExit("aliasarm_triage.json: an entry without `why`: %r" % t)
    for r in rows:
        r["key"] = "%s|%s|%s" % (r["tier"], r["file"], r["name"])
        r["why"] = ""
        for t in triage:
            if t["file"] == r["file"] and re.fullmatch(t["name"], r["name"]) and t.get("tier") in (None, r["tier"]):
                r["why"] = t["why"]
                if r["rank"] in ("proved", "likely"):
                    r["rank"] = "triaged"
                break
    shown = rows if "--all" in argv else [r for r in rows if r["rank"] in ("proved", "likely", "triaged")]
    ranks = {}
    for r in rows:
        ranks[r["rank"]] = ranks.get(r["rank"], 0) + 1
    stats["ranks"] = ranks
    print("aliasarm: %d file(s), %d pair(s), %d alias(es); rows %s" % (stats["files"], stats["pairs"], stats["aliases"],
                                                                         ", ".join("%d %s" % (v, k) for k, v in sorted(ranks.items())) or "0"))
    print("  not covered: %d pair(s) in headers, %d name(s) a macro in both arms" % (stats["header_pairs"], stats.get("macro_pairs", 0)))
    for k, v in sorted(fam.items()):
        print("  %-12s %5d aliases, MWCC address known %5d, host address resolved %5d, layout typed %5d" % (k, *v))
    for r in shown:
        print("%s [%s] %s:%d %s: %s%s" % (r["tier"], r["rank"], r["file"], r["line"], r["name"], r["msg"], ("  -- " + r["why"]) if r["why"] else ""))
    for f, e in stats["tu_errors"]:
        print("TU-ERROR %s: %s" % (f, e))
    if "--aliases" in argv:
        Path(opt("--aliases")).write_text(json.dumps(alias_dump, default=str, indent=0))
    if "--json" in argv:
        Path(opt("--json")).write_text(json.dumps({"findings": rows, "stats": stats}, indent=1, default=str))
    if "--md" in argv:
        lines = ["# aliasarm audit", "", "%d pair(s), %d alias(es), rows %s" % (stats["pairs"], stats["aliases"], ranks), "",
                 "| tier | rank | file | name | message |", "|---|---|---|---|---|"]
        for r in shown:
            lines.append("| %s | %s | %s:%d | `%s` | %s |" % (r["tier"], r["rank"], r["file"], r["line"], r["name"], r["msg"].replace("|", "/")))
        Path(opt("--md")).write_text("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
