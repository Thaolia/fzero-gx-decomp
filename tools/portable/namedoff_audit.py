#!/usr/bin/env python3
"""Members whose NAME or COMMENT encodes a retail offset that the host layout no longer has (r315, the M-135 class).

M-135 (bg_cas_c.c `FD844_Slot`): `unk_4104` / `unk_4108` are the two scales that fn_1_FC760 reads through
`Texture::unk_40E4` / `unk_40E8`, i.e. at slot + 0x4104 / 0x4108, and the NAME says so. A layout-dependent
`u8 pad_F0[FD844_SLOT_FIELDS - 0xF0]` (0x4100 on LP64) put them at 0x4100/0x4104 on the host: the emblem was invisible.
The decomp names members by their retail offset (`unk_4104`, `pad_410C`, `field_46`, `/* 0x410C */`), so on the host
any member whose offset is no longer the one in its name is a view shifted against the retail object. Nothing compared
the name with the host offset: ctxview (type links by flow), hdr_audit (generated headers), padview/padptr (views over
pad arrays) and CHECK_OFFSET (a no-op where pointers widen) do not.

Algorithm (one libclang pass per source, the file parsed twice: aarch64-none-elf = host, powerpc-none-eabi = the port's
PPC32 probe, whose layout is retail's; no -D__MWERKS__). For every complete struct/union (headers once; a record that
is nested inline in another is flattened into it) each member gets three numbers:
  N  the offset the name or the comment claims: `unk_4104`, `pad_410C`, `field_46`, `w_88`, ... (prefixes: the always
     trusted unk_/pad_/field_/reserved_ family, and any other `<prefix>_<HEX>` whose names agree with the retail layout
     in at least 80% of their uses, at least 4 uses: `--conventions` lists them) and trailing `/* 0xHEX */` or leading
     `/* 0xHEX */ decl` comments of the member's line (`// 0xHEX` too); bitfields, direct members of a union and
     comments on lines declaring several members are not read;
  R  the offset in the PPC32 parse (the same member found by name path);
  H  the offset in the aarch64 parse.
Offsets are taken from the outermost record (`abs`) or from the innermost inline one (`loc`, the decomp often names a
nested block by its own offsets): the frame that agrees with R is used. Members with N != R are not findings (the name
does not encode the retail offset, or it is stale: class d, counted only). N == R and H != N is a shifted member:
  a  something before it changed size or presence for a reason other than a pointer widening: a layout-dependent
     pad/array (`pad[X - 0xF0]`), a member present in one parse only (`#if FZGX_RETAIL_LAYOUT`), a record that differs
     with no pointer in it, a lone alignment shift of a non-pointer. The host branch moved a member that its name
     puts elsewhere: a layout defect (FD844_Slot.unk_4104 before r315). proved when R confirms the name, likely when
     the member has no retail counterpart (host-only) and only the name speaks.
  b  every earlier difference is a widening member (pointer, `long`, `uptr`/`sptr`, an aggregate or array of them) or
     the member widens itself (alignment): the expected host shift, correct while every access goes through the type.
     It is a defect only if something reaches the member at the retail offset. Evidence, from the same pass: an
     integer constant K == N added to a base (`base + K`, `base[K / size]`, K scaled by the pointee) in a function
     of the tree. proved when the base IS the record (a variable, a cast, `&var` or the left side of a sum, never a
     member read: `*(u8 *)state + 0x34 + i`, rep_memcard.c before r315); a base that is only address-like (a cast, a
     `uptr`/pointer) in a function that names the record is listed as a lead (the `evidence` of a coincidence row)
     and not ranked: such constants are mostly indices and strides (rawoff_audit / rawgaps_audit type those bases
     with the call graph; this audit does not). Everything else is coincidence (aggregated: one row per record, the
     first shifted member + the number of shifted members).
  c  `CHECK_OFFSET_FIXED(T, m, ..)`, `LAYOUT_OFFSETOF(T, m)` / `offsetof` in a `typedef char[]` / `_Static_assert` /
     `CHECK_*` line name the member: it is checked on every target, the row is triaged (info). A plain `CHECK_OFFSET`
     is a no-op where pointers widen (layout_check.h): it only appears in the message and keeps the rank.
  Host views are told apart from guesses: a class-a row whose pad before it is computed from the host layout
  (`LAYOUT_OFFSETOF`, `offsetof`, or a macro that reaches one or a token-pasted `*HOST*##` offset table)
  is triaged automatically (the view lands on the real member by construction); a record written or enclosed in
  `#if FZGX_RETAIL_LAYOUT` / `__MWERKS__` is likely, not proved (both layouts are spelled by hand); a plain
  constant or a macro for one (`FD844_SLOT_FIELDS`) stays proved.
PAL/JP fragments (r820): a row of a `*_regional.c` whose USA twin file (`x_palNN_regional.c` -> `x.c`) has the same record with the
same class and the same N/R/H, and that row is triaged, is triaged with the twin's `why` (the fragment is cut from the USA text); a
fragment row with raw-offset evidence of its own is never closed that way.
Ranks: proved, likely, triaged (tools/portable/namedoff_triage.json: [{file, struct, member?, cls?, why}] or [{key, why}],
`why` mandatory), coincidence (b without evidence, d). Keys are stable (`file|struct|member|N|R|H`, no line numbers).

Usage (decomp root):
  python3 tools/portable/namedoff_audit.py [--only SUBSTR] [--scope SUBSTR] [--rev REV] [--all] [--conventions]
        [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage]
  --only    report rows whose file, struct or member contains SUBSTR (the scan still covers every source)
  --scope   scan only the sources whose path contains SUBSTR (their headers are read too)
  --rev     audit a git revision: `git archive include src config` into a scratch copy, the audit runs there
  --all     print triaged and coincidence rows too
Not seen: layouts the two parses derive from different macro states of one header (the first TU wins), members
named by a convention not listed above (add it to NAME_RE), a shifted member that is reached only through a
differently named view of the same bytes (view_audit/ctxview_audit follow those).
Exit status 0 (rows are a report).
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
    rev = opt("--rev")
    if not rev or os.environ.get("NAMEDOFF_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="namedoff_rev_")).resolve()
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
    if "--triage" not in args:
        args += ["--triage", str(HERE / "namedoff_triage.json")]
    env = dict(os.environ, NAMEDOFF_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import K, scan, source_files  # noqa: E402

ci = C.ci
TK = ci.TypeKind
ROOT = C.ROOT
PPC_ARGS = C.ppc_args() + ["-ferror-limit=0"]

# prefixes whose hex tail is a retail offset by the decomp's own convention (the other `<prefix>_<HEX>` prefixes must
# prove it by agreeing with the retail layout, see agreement())
TRUSTED = {"unk_", "pad_", "field_", "reserved_", "_pad_"}
NAME_RE = re.compile(r"^(?P<pre>[A-Za-z][A-Za-z0-9]*?)(?P<us>_?)(?P<hex>[0-9A-F]+)$")
CMT_RE = re.compile(r"/\*\s*0x([0-9A-Fa-f]+)\s*\*/|//\s*0x([0-9A-Fa-f]+)\s*$")
SKIP_PRE = {"u", "s", "f", "i", "v", "x", "d", "r", "t"}      # u8/s16/f32/v128 ...: not offsets even if a layout agrees
MAXK = 0x40000
MINK = 8

_state = {}
_lines = {}
_relcache = {}


def relpath(name):
    r = _relcache.get(name)
    if r is None:
        r = _relcache[name] = C.rel(name) or name
    return r


def loc_key(cur):
    loc = cur.location
    return "%s:%d:%d" % (relpath(loc.file.name) if loc.file else "?", loc.line, loc.column)


def name_claim(name):
    m = NAME_RE.match(name)
    if not m:
        return None
    pre, us, hx = m.group("pre"), m.group("us"), m.group("hex")
    if not us and (len(hx) < 2 or not any(ch.isdigit() for ch in hx)):
        return None
    if not us and pre in SKIP_PRE:
        return None
    if us and not any(ch.isdigit() for ch in hx) and (pre + "_") not in TRUSTED and len(hx) < 2:
        return None
    return pre + us, int(hx, 16)


def comment_claim(fname, line, name):
    ls = _lines.get(fname)
    if ls is None:
        try:
            ls = _lines[fname] = Path(fname).read_text(errors="replace").split("\n")
        except OSError:
            ls = _lines[fname] = []
    if not (1 <= line <= len(ls)):
        return None
    t = ls[line - 1]
    if t.count(";") != 1 or name not in t:
        return None
    i = t.index(";")
    m = None
    for part in (t[i:], t[:i]):
        ms = CMT_RE.findall(part)
        if ms:
            m = ms[0][0] or ms[0][1]
            break
    return int(m, 16) if m else None


DEF_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(?:\([^)]*\))?[ \t]*(.*)$")
ID_RE = re.compile(r"[A-Za-z_]\w*")
HOSTFN = {"LAYOUT_OFFSETOF", "offsetof", "__builtin_offsetof"}      # not sizeof: `pad[X - (sizeof(void *) - 4)]` is arithmetic
HOSTTAB_RE = re.compile(r"\w*HOST\w*##")     # `ROB_HOST_##m`: a hand-owned host offset table, asserted elsewhere
MACROS = {}            # macro name -> list of bodies, read once in the parent before the workers fork
_hxmemo = {}


def load_macros(files):
    for f in files:
        try:
            text = Path(f).read_text(errors="replace")
        except OSError:
            continue
        if "define" not in text:
            continue
        lines = text.split("\n")
        i = 0
        while i < len(lines):
            ln = lines[i]
            m = DEF_RE.match(ln) if "define" in ln else None
            if m:
                body = m.group(2)
                while body.endswith("\\") and i + 1 < len(lines):
                    i += 1
                    body = body[:-1] + " " + lines[i]
                MACROS.setdefault(m.group(1), []).append(body)
            i += 1


def derived_from_host(ids, depth=0, seen=None):
    """An identifier list that reaches offsetof/sizeof, directly or through macro bodies."""
    seen = seen if seen is not None else set()
    for n in ids:
        if n in HOSTFN:
            return True
        if n in seen or depth > 5:
            continue
        seen.add(n)
        for body in MACROS.get(n, ()):
            if HOSTTAB_RE.search(body):
                return True
            if derived_from_host(ID_RE.findall(body), depth + 1, seen):
                return True
    return False


def host_expr(loc):
    """The member's declaration computes its size from the host layout of the real member (`pad[LAYOUT_OFFSETOF(..)]`,
    `offsetof`, a macro that expands to them or token-pastes a host offset table); a plain number, `sizeof`
    arithmetic or a macro for one is a hand calculation."""
    if loc.file is None:
        return False
    ls = _lines.get(loc.file.name)
    if ls is None:
        try:
            ls = _lines[loc.file.name] = Path(loc.file.name).read_text(errors="replace").split("\n")
        except OSError:
            ls = _lines[loc.file.name] = []
    if not (1 <= loc.line <= len(ls)):
        return False
    key = (loc.file.name, loc.line)
    r = _hxmemo.get(key)
    if r is None:
        r = _hxmemo[key] = derived_from_host(ID_RE.findall(ls[loc.line - 1].split("/*")[0].split("//")[0]))
    return r


LAYOUT_COND_RE = re.compile(r"FZGX_RETAIL_LAYOUT|__MWERKS__|__SIZEOF_POINTER__|__LP64__|__BYTE_ORDER__|__aarch64__")
IF_RE = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
_cond = {}


def cond_lines(fname):
    """Per line (1-based): True when it lies inside a conditional that mentions the layout switches."""
    r = _cond.get(fname)
    if r is not None:
        return r
    try:
        ls = Path(fname).read_text(errors="replace").split("\n")
    except OSError:
        ls = []
    stack, out = [], [False]
    for ln in ls:
        m = IF_RE.match(ln)
        if m:
            k, rest = m.groups()
            if k in ("if", "ifdef", "ifndef"):
                stack.append(bool(LAYOUT_COND_RE.search(rest)))
            elif k == "elif" and stack:
                stack[-1] = stack[-1] or bool(LAYOUT_COND_RE.search(rest))
            elif k == "endif" and stack:
                stack.pop()
        out.append(any(stack))
    _cond[fname] = out
    return out


def layout_conditional(c):
    """The record is defined inside, or contains, a conditional on the layout switches."""
    if c.location.file is None:
        return False
    cl = cond_lines(c.location.file.name)
    a, b = c.extent.start.line, c.extent.end.line
    return any(cl[i] for i in range(max(a, 1), min(b, len(cl) - 1) + 1))


def widens(t, memo=None, depth=0):
    """A type that changes size on LP64: a pointer, `long`, or an aggregate/array of them."""
    c = t.get_canonical()
    k = c.kind
    if k == TK.POINTER or k in (TK.LONG, TK.ULONG):
        return True
    if k in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        return widens(c.element_type, memo, depth + 1)
    if k == TK.RECORD and depth < 8:
        d = c.get_declaration()
        key = (loc_key(d), _state.get("target"))
        memo = _state.setdefault("widen", {})
        if key in memo:
            return memo[key]
        memo[key] = False
        r = any(widens(f.type, memo, depth + 1) for f in c.get_fields())
        memo[key] = r
        return r
    return False


def tsize(t):
    s = t.get_size()
    return s if s > 0 else 0


def inline_decl(ft, rec):
    """The record declared inside `rec` that a member's type (or element type) names, else None."""
    c = ft.get_canonical()
    while c.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        c = c.element_type.get_canonical()
    if c.kind != TK.RECORD:
        return None
    d = c.get_declaration().get_definition()
    if d is None or d.location.file is None or rec.location.file is None:
        return None
    if d.location.file.name != rec.location.file.name:
        return None
    if rec.extent.start.offset <= d.extent.start.offset and d.extent.end.offset <= rec.extent.end.offset and d != rec:
        return d
    return None


def flatten(rec, base, nest, counter, out, prefix="", wrap=False):
    """Leaves of `rec` in declaration order: dicts with offsets from the outermost record (abs) and from `rec`
    itself (loc). Inline nested records are flattened; arrays count as one leaf."""
    is_union = rec.kind == K.UNION_DECL
    for f in rec.type.get_fields():
        bits = f.get_field_offsetof()
        if bits < 0:
            raise ValueError("incomplete")
        ft = f.type
        name = f.spelling
        path = prefix + name if name else prefix
        d = inline_decl(ft, rec)
        isbit = f.is_bitfield()
        if isbit:
            size = (bits % 8 + f.get_bitfield_width() + 7) // 8
        else:
            size = tsize(ft)
        leaf = {"name": name, "path": path, "loc": bits // 8, "abs": base + bits // 8, "size": size, "nest": nest,
                "bit": isbit, "union": is_union, "w": widens(ft), "ew": wrap, "line": f.location.line,
                "hx": host_expr(f.location),
                "file": f.location.file.name if f.location.file else ""}
        if name or d is None:
            out.append(leaf)
        if d is not None:
            counter[0] += 1
            flatten(d, base + bits // 8, nest + (counter[0],), counter, out, path + "." if name else prefix,
                    wrap or widens(ft))


def leaves_of(rec):
    out = []
    flatten(rec, 0, (0,), [0], out)
    return out


def claims_of(L):
    c = []
    if L["bit"]:
        return c
    n = name_claim(L["name"]) if L["name"] else None
    # a direct member of a union starts at the union's offset whatever its name says
    if n and not L["union"]:
        c.append(("name", n[0], n[1]))
    if L["name"] and L["file"] and not L["union"]:
        v = comment_claim(L["file"], L["line"], L["name"])
        if v is not None:
            c.append(("cmt", "/*0x*/", v))
    return c


def frame_causes(M, hl, pmap, pl, frame):
    """Why the host offset of M differs from the retail one in `frame`: earlier leaves whose size or presence
    differs. (wide, other, net): the widening members (pointer/long inside), everything else, and the bytes the
    non-widening differences add on the host (members present in one parse only cancel each other out)."""
    wide, other, net, hx = [], [], 0, True
    ho = M[frame]
    for L in hl:
        if L is M or (frame == "loc" and L["nest"] != M["nest"]):
            continue
        if L[frame] + L["size"] > ho or L["bit"]:
            continue
        P = pmap.get(L["path"])
        if P is None:
            if L["name"]:
                other.append("+" + L["path"])
                net += L["size"]
                hx = False
        elif P["size"] != L["size"]:
            if L["w"]:
                wide.append(L["path"])
            else:
                other.append(L["path"])
                net += L["size"] - P["size"]
                hx = hx and L["hx"]
    P = pmap.get(M["path"])
    if P is not None:
        hset = {x["path"] for x in hl}
        for Q in pl:
            if Q["path"] in hset or Q["bit"] or (frame == "loc" and Q["nest"] != M["nest"]):
                continue
            if Q[frame] + Q["size"] <= P[frame] and Q["name"]:
                other.append("-" + Q["path"])
                net -= Q["size"]
                hx = False
    return wide[:4], other[:4], net, bool(net) and hx


def record_name(c, aliases):
    return c.spelling or (aliases[0] if aliases else "")


def record_info(c, ppc_recs):
    """Row data of one host record, or None when it has no member that claims an offset."""
    _state["target"] = "host"
    leaves = leaves_of(c)
    cands = []
    for L in leaves:
        cl = claims_of(L)
        if cl:
            cands.append((L, cl))
    if not cands:
        return None
    key = loc_key(c)
    pc = ppc_recs.get(key)
    pl = None
    if pc is not None:
        _state["target"] = "ppc"
        try:
            pl = leaves_of(pc)
        except ValueError:
            pl = None
        _state["target"] = "host"
    pmap = {}
    for L in pl or ():
        pmap.setdefault(L["path"], L)
    out = []
    for L, cl in cands:
        P = pmap.get(L["path"]) if pl is not None else None
        fr = {}
        for frame in ("abs", "loc"):
            if P is not None and P[frame] == L[frame]:
                continue
            if P is None:
                w = ["%s" % x["path"] for x in leaves if not x["bit"] and x["w"] and x[frame] + x["size"] <= L[frame]
                     and (frame == "abs" or x["nest"] == L["nest"])]
                fr[frame] = (w[:4], [], 0, False)
            else:
                fr[frame] = frame_causes(L, leaves, pmap, pl, frame)
        out.append({"path": L["path"], "name": L["name"], "claims": cl, "hAbs": L["abs"], "hLoc": L["loc"],
                    "pAbs": P["abs"] if P else None, "pLoc": P["loc"] if P else None, "w": L["w"], "ew": L["ew"], "size": L["size"],
                    "line": L["line"], "fr": fr, "retail": P is not None})
    return {"key": key, "file": relpath(c.location.file.name), "line": c.location.line, "tag": c.spelling,
            "kind": "union" if c.kind == K.UNION_DECL else "struct", "leaves": out, "nleaves": len(leaves),
            "hsize": tsize(c.type), "psize": tsize(pc.type) if pc is not None else None,
            "lc": layout_conditional(c)}


def collect_records(tu, ppc_tu, seen, want_file):
    """(records, aliases) defined by the translation unit; each record once per worker process."""
    ppc_recs = {}
    if ppc_tu is not None:
        for c in ppc_tu.cursor.get_children():
            _find_records(c, ppc_recs, None, None)
    hosts = {}
    aliases = collections.defaultdict(set)
    for c in tu.cursor.get_children():
        _find_records(c, hosts, aliases, seen)
    # a retail branch that defines the record at another line: pair by file and name
    byname = {}
    for k, c in ppc_recs.items():
        n = c.spelling
        if n:
            byname.setdefault((k.rsplit(":", 2)[0], n), c)
    out = []
    for key, c in hosts.items():
        if key not in ppc_recs and c.spelling:
            alt = byname.get((key.rsplit(":", 2)[0], c.spelling))
            if alt is not None:
                ppc_recs[key] = alt
        try:
            info = record_info(c, ppc_recs)
        except ValueError:
            continue
        if info:
            out.append(info)
    return out, {k: sorted(v) for k, v in aliases.items()}


def _find_records(c, into, aliases, seen):
    """Struct/union definitions below a top-level declaration (not below another record, not inside functions)."""
    k = c.kind
    if k in (K.STRUCT_DECL, K.UNION_DECL):
        if c.is_definition() and c.location.file is not None:
            key = loc_key(c)
            if seen is not None:
                if key in seen:
                    return
                seen.add(key)
            into[key] = c
        return
    if k == K.TYPEDEF_DECL:
        if c.location.file is None:
            return
        if aliases is not None:
            u = c.underlying_typedef_type.get_canonical()
            if u.kind == TK.RECORD:
                d = u.get_declaration().get_definition()
                if d is not None and d.location.file is not None:
                    aliases[loc_key(d)].add(c.spelling)
        for ch in c.get_children():
            _find_records(ch, into, aliases, seen)
    elif k in (K.VAR_DECL, K.FIELD_DECL):
        for ch in c.get_children():
            if ch.kind in (K.STRUCT_DECL, K.UNION_DECL):
                _find_records(ch, into, aliases, seen)


# evidence: raw constant offsets applied to a base in a function that names a record
TYPED = {K.DECL_REF_EXPR, K.CSTYLE_CAST_EXPR, K.VAR_DECL, K.PARM_DECL}


def rec_key(t):
    c = t.get_canonical()
    while c.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        c = (c.get_pointee() if c.kind == TK.POINTER else c.element_type).get_canonical()
    if c.kind != TK.RECORD:
        return None
    d = c.get_declaration()
    d = d.get_definition() or d
    return loc_key(d) if d.location.file is not None else None


def named_in(c, acc, depth=0):
    if c.kind in TYPED:
        k = rec_key(c.type)
        if k:
            acc.add(k)
    if depth < 40:
        for ch in c.get_children():
            named_in(ch, acc, depth + 1)


def literal(c):
    try:
        t = next(c.get_tokens()).spelling.rstrip("uUlL")
        return int(t, 0)
    except (StopIteration, ValueError):
        return None


def base_record(c, depth=0):
    """The record a base expression points to when it is the object itself: a variable, a cast, `&var`, the left side
    of a sum. Not a member read (`p->q + K` indexes what q points to)."""
    if c is None or depth > 8:
        return None
    k = c.kind
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        return base_record(kids[0], depth + 1) if len(kids) == 1 else None
    if k == K.CSTYLE_CAST_EXPR:
        r = rec_key(c.type)
        if r:
            return r
        kids = list(c.get_children())
        return base_record(kids[-1], depth + 1) if kids else None
    if k == K.DECL_REF_EXPR:
        return rec_key(c.type)
    if k == K.UNARY_OPERATOR:
        kids = list(c.get_children())
        return base_record(kids[0], depth + 1) if kids else None
    if k == K.BINARY_OPERATOR and c.binary_operator in (ci.BinaryOperator.Add, ci.BinaryOperator.Sub):
        for ch in c.get_children():
            r = base_record(ch, depth + 1)
            if r:
                return r
    return None


ADDRTYPES = {"uptr", "sptr", "u32", "s32", "size_t", "intptr_t", "uintptr_t"}


def addrish(c, depth=0):
    """The base looks like an address: a cast, or an expression of pointer / uptr type."""
    if c.kind == K.CSTYLE_CAST_EXPR:
        return True
    if c.type.get_canonical().kind in (TK.POINTER, TK.ULONG, TK.LONG):
        return True
    return depth < 6 and any(addrish(ch, depth + 1) for ch in c.get_children())


def fn_evidence(fn):
    named = set()
    ks = set()
    stack = []

    def visit(c):
        if c.kind in TYPED:
            k = rec_key(c.type)
            if k:
                named.add(k)
        if c.kind == K.INTEGER_LITERAL:
            par = len(stack) - 1
            while par >= 0 and stack[par][0].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                par -= 1
            if par >= 0:
                p = stack[par][0]
                v = None
                scale = None
                if p.kind == K.BINARY_OPERATOR and p.binary_operator == ci.BinaryOperator.Add:
                    v = literal(c)
                    pt = p.type.get_canonical()
                    scale = 1 if pt.kind != TK.POINTER else (tsize(pt.get_pointee()) or None)
                elif p.kind == K.ARRAY_SUBSCRIPT_EXPR:
                    v = literal(c)
                    scale = tsize(p.type) or None
                if v is not None and scale and MINK <= v * scale <= MAXK:
                    others = [o for o in p.get_children() if o.extent.start.offset != c.extent.start.offset]
                    base = others[0] if others else None
                    ks.add((v * scale, base_record(base) or "", bool(base is not None and addrish(base)), c.location.line))
        stack.append((c, None))
        for ch in c.get_children():
            visit(ch)
        stack.pop()
    visit(fn)
    return named, ks


def per_file(tu, path):
    if "ppc" not in _state:
        _state["ppc"] = ci.Index.create()
        _state["seen"] = set()
    seen = _state["seen"]
    ppc_tu = _state["ppc"].parse(path, args=PPC_ARGS)
    recs, aliases = collect_records(tu, ppc_tu, seen, path)
    ev = []
    ap = relpath(path)
    for c in tu.cursor.get_children():
        if c.kind == K.FUNCTION_DECL and c.is_definition() and c.location.file is not None \
                and c.location.file.name == path:
            try:
                named, ks = fn_evidence(c)
            except RecursionError:
                continue
            if ks:
                ev.append({"file": ap, "fn": c.spelling, "line": c.location.line, "named": sorted(named),
                           "ks": sorted(ks)})
    return {"recs": recs, "alias": aliases, "ev": ev}


# ---------------------------------------------------------------- evaluation

RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}


def merge(results):
    recs, alias, ev = {}, collections.defaultdict(set), []
    for r in results:
        for rec in r["recs"]:
            recs.setdefault(rec["key"], rec)
        for k, v in r["alias"].items():
            alias[k].update(v)
        ev += r["ev"]
    return recs, alias, ev


def agreement(recs):
    """prefix -> (uses with a retail counterpart, uses whose claim equals a retail offset)."""
    st = collections.defaultdict(lambda: [0, 0])
    for rec in recs.values():
        for L in rec["leaves"]:
            if L["pAbs"] is None:
                continue
            for src, pre, v in L["claims"]:
                if src != "name":
                    continue
                st[pre][0] += 1
                if v in (L["pAbs"], L["pLoc"]):
                    st[pre][1] += 1
    return st


def trusted_prefixes(st):
    ok = set(TRUSTED)
    for pre, (n, a) in st.items():
        if pre not in ok and n >= 4 and a * 5 >= n * 4 and pre.rstrip("_") not in SKIP_PRE:
            ok.add(pre)
    return ok


CHK_FIXED = re.compile(r"CHECK_OFFSET_FIXED\(\s*(\w+)\s*,\s*([\w.\[\]]+)\s*,")
CHK_PLAIN = re.compile(r"CHECK_OFFSET\(\s*(\w+)\s*,\s*([\w.\[\]]+)\s*,")
CHK_OFF = re.compile(r"(?:LAYOUT_OFFSETOF|__builtin_offsetof|\boffsetof)\(\s*(?:struct\s+)?(\w+)\s*,\s*([\w.\[\]]+)\s*\)")


def read_checks(files):
    """(type, first member segment) -> 'fixed' | 'plain' from the text of every source and header."""
    out = {}
    for f in files:
        try:
            text = Path(f).read_text(errors="replace")
        except OSError:
            continue
        if "OFFSET" not in text and "offsetof" not in text:
            continue
        for line in text.split("\n"):
            if "OFFSET" not in line and "offsetof" not in line:
                continue
            for m in CHK_FIXED.finditer(line):
                out[(m.group(1), re.split(r"[.\[]", m.group(2))[0])] = "fixed"
            if "typedef char" in line or "_Static_assert" in line or "CHECK_" in line:
                for m in CHK_OFF.finditer(line):
                    out[(m.group(1), re.split(r"[.\[]", m.group(2))[0])] = "fixed"
            for m in CHK_PLAIN.finditer(line):
                out.setdefault((m.group(1), re.split(r"[.\[]", m.group(2))[0]), "plain")
    return out


def classify(L, claim, ok_pre):
    """(class, frame, N, R, H, wide, other) for one claim of a leaf, or None when it is consistent / not a claim."""
    src, pre, N = claim
    if src == "name" and pre not in ok_pre:
        return None
    if L["retail"]:
        frame = "abs" if L["pAbs"] == N else "loc" if L["pLoc"] == N else None
        if frame is None:
            return ("d", None, N, L["pAbs"], L["hAbs"], [], [], False)
        R = L["pAbs"] if frame == "abs" else L["pLoc"]
    else:
        if N in (L["hAbs"], L["hLoc"]):
            return None
        frame, R = "abs", None
    H = L["hAbs"] if frame == "abs" else L["hLoc"]
    if H == N:
        return None
    wide, other, net, hx = L["fr"].get(frame, ([], [], 0, False))
    if net or (not wide and not (L["w"] or L["ew"])):
        cls = "a"
    else:
        cls = "b"
    return (cls, frame, N, R, H, wide, other, hx)


def evidence_index(ev):
    byk = collections.defaultdict(list)
    for e in ev:
        named = set(e["named"])
        for k, base, ad, ln in e["ks"]:
            byk[k].append((e["file"], e["fn"], named, base, ad, ln))
    return byk


def evaluate(recs, alias, ev, checks):
    st = agreement(recs)
    ok_pre = trusted_prefixes(st)
    byk = evidence_index(ev)
    rows = []
    for rec in recs.values():
        names = sorted(set(([rec["tag"]] if rec["tag"] else []) + list(alias.get(rec["key"], ()))))
        sname = rec["tag"] or (names[0] if names else "<anon@%s>" % (rec["leaves"][0]["path"] if rec["leaves"] else "?"))
        shifted = []
        dcount = 0
        for L in rec["leaves"]:
            for claim in L["claims"]:
                r = classify(L, claim, ok_pre)
                if r is None:
                    continue
                cls, frame, N, R, H, wide, other, hx = r
                if cls == "d":
                    dcount += 1
                    continue
                shifted.append((L, claim, r))
        for L, claim, (cls, frame, N, R, H, wide, other, hx) in shifted:
            ck = None
            seg = re.split(r"[.\[]", L["path"])[0]
            for nm in names:
                ck = {"fixed": "fixed", "plain": "plain"}.get(checks.get((nm, seg)) or "") or ck
            ev_rows = []
            if True:
                for (f, fn, named, base, ad, ln) in byk.get(N, ()):
                    if base == rec["key"]:
                        ev_rows.append((2, f, fn, ln))
                    elif not base and ad and rec["key"] in named:
                        ev_rows.append((1, f, fn, ln))      # a lead only: the base is not proved to be the record
            if cls == "a":
                rank = "proved" if L["retail"] and not rec["lc"] else "likely"
            elif any(e[0] == 2 for e in ev_rows):
                rank = "proved"
            else:
                rank = "coincidence"
            why = None
            if hx and cls == "a":
                rank, why = "triaged", "host view: the pad before it is computed from the host layout (offsetof/sizeof)"
            if ck == "fixed" and rank != "coincidence":
                rank = "triaged"
                why = why or "checked on every target (CHECK_OFFSET_FIXED / LAYOUT_OFFSETOF)"
            rows.append({"cls": cls, "rank": rank, "file": rec["file"], "line": L["line"], "struct": sname,
                         "member": L["path"], "src": claim[0], "N": N, "R": R, "H": H, "frame": frame,
                         "wide": wide, "other": other, "retail": L["retail"], "check": ck,
                         "evidence": ["%s:%d %s" % (e[1], e[3], e[2]) for e in sorted(set(ev_rows), key=lambda e: (-e[0], e[1], e[2], e[3]))[:6]],
                         "key": "%s|%s|%s|%x|%s|%x" % (rec["file"], sname, L["path"], N,
                                                       "-" if R is None else "%x" % R, H),
                         "reckey": rec["key"], "why": why})
        if dcount:
            rows.append({"cls": "d", "rank": "coincidence", "file": rec["file"], "line": rec["line"], "struct": sname,
                         "member": "*", "src": "name", "N": None, "R": None, "H": None, "frame": None, "wide": [],
                         "other": [], "retail": True, "check": None, "evidence": [], "count": dcount,
                         "key": "%s|%s|*|d" % (rec["file"], sname), "reckey": rec["key"]})
    # b rows without evidence: one row per record (the first shifted member, how many follow)
    out, grouped = [], collections.OrderedDict()
    for r in rows:
        if r["cls"] == "b" and r["rank"] == "coincidence":
            g = grouped.setdefault(r["reckey"], dict(r, count=0))
            g["count"] += 1
        else:
            out.append(r)
    for g in grouped.values():
        g["key"] = "%s|%s|%s|b" % (g["file"], g["struct"], g["member"])
        out.append(g)
    return out, st, ok_pre


REGIONAL_RE = re.compile(r"(?:_(?:pal|jp)\w*?)?_regional\.c$")


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("namedoff_triage: every entry needs a `why`: %r" % (r,))
    return out


def apply_triage(rows, triage):
    for r in rows:
        if r["rank"] not in ("proved", "likely"):
            continue
        for t in triage:
            if t.get("key") and t["key"] == r["key"] or \
                    (not t.get("key") and t["file"] == r["file"] and t["struct"] == r["struct"]
                     and t.get("member", r["member"]) == r["member"] and t.get("cls", r["cls"]) == r["cls"]):
                r["rank"] = "triaged"
                r["why"] = t["why"]
                break
    # r820: a PAL/JP fragment is cut from the USA text, so a record it copies verbatim keeps its USA verdict.
    # The twin must be the USA row of the same record with the same N/R/H in both parses (the layout cannot differ),
    # and that row must itself be triaged; the fragment's own accesses are the USA functions' PAL variants, so a fragment row
    # that carries raw-offset `evidence` the audit found itself is never closed this way.
    usa = {(r["file"], r["struct"], r["member"], r["cls"], r["N"], r["R"], r["H"]): r
           for r in rows if r["rank"] == "triaged" and not REGIONAL_RE.search(r["file"])}
    for r in rows:
        if r["rank"] not in ("proved", "likely") or not REGIONAL_RE.search(r["file"]) or r.get("evidence"):
            continue        # a raw-offset access that only the fragment has keeps its row open
        twin = usa.get((REGIONAL_RE.sub(".c", r["file"]), r["struct"], r["member"], r["cls"], r["N"], r["R"], r["H"]))
        if twin:
            r["rank"] = "triaged"
            r["why"] = "PAL/JP text of %s, same record and same N/R/H: %s" % (twin["file"], twin["why"])


def fmt(v):
    return "-" if v is None else "0x%X" % v


def line_of(r):
    s = "%-11s %s %s:%d %s.%s" % (r["rank"], r["cls"], r["file"], r["line"], r["struct"], r["member"])
    if r["cls"] == "d":
        return s + " (%d members whose name is not their retail offset)" % r.get("count", 0)
    s += " N=%s R=%s H=%s [%s]" % (fmt(r["N"]), fmt(r["R"]), fmt(r["H"]), r["src"])
    if r.get("count"):
        s += " +%d more shifted members" % (r["count"] - 1)
    if r["cls"] == "a":
        s += " cause: " + ", ".join((r["other"] + r["wide"])[:4] or ["alignment" if r["retail"] else "host-only"])
    elif r["wide"]:
        s += " widening before: " + ", ".join(r["wide"][:3])
    if r["check"]:
        s += " check:" + r["check"]
    if r["evidence"]:
        s += " | raw +0x%X in %s" % (r["N"], ", ".join(r["evidence"][:3]))
    if r.get("why"):
        s += " | triaged: " + r["why"]
    return s


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--scope"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = source_files([], data=True)
    if opt("--scope"):
        files = [f for f in files if opt("--scope") in f]
    files += [f for f in explicit if f not in files and Path(f).exists()]
    load_macros([str(p) for p in list((ROOT / "src").rglob("*.[ch]")) + list((ROOT / "include").rglob("*.h"))])
    results = list(scan(files, per_file, label="files", cache=False))
    recs, alias, ev = merge(results)
    checks = read_checks([str(p) for p in list((ROOT / "src").rglob("*.[ch]")) + list((ROOT / "include").rglob("*.h"))])
    rows, st, ok_pre = evaluate(recs, alias, ev, checks)
    if "--no-triage" not in sys.argv:
        apply_triage(rows, load_triage(opt("--triage", HERE / "namedoff_triage.json")))
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["struct"] or only in r["member"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["cls"], r["file"], r["struct"], r["N"] or 0, r["member"]))
    for r in rows:
        r["sev"] = SEV[r["rank"]]
        r["generated"] = r["file"].endswith(".h") and C.generated_header(r["file"])
    if "--conventions" in sys.argv:
        for pre, (n, a) in sorted(st.items(), key=lambda kv: -kv[1][0]):
            print("%-10s uses %-6d agree %-6d %s" % (pre, n, a, "trusted" if pre in ok_pre else ""))
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print(line_of(r))
    counts = collections.Counter(r["rank"] for r in rows)
    bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANKORDER))
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANKORDER)) for c in "abd"))
    print("hand-written / generated headers (rows by rank): " + "; ".join(
        "%s %d/%d" % (k, sum(1 for r in rows if r["rank"] == k and not r["generated"]),
                      sum(1 for r in rows if r["rank"] == k and r["generated"])) for k in RANKORDER))
    print("%d records with a claiming member, %d functions with raw offsets" % (len(recs), len(ev)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows, "prefixes": {
            k: {"uses": v[0], "agree": v[1], "trusted": k in ok_pre} for k, v in st.items()}}, indent=1) + "\n")
    if opt("--md"):
        md = ["# namedoff_audit (tools/portable/namedoff_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANKORDER]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| file:line | struct.member | class | N | R | H | what |", "|---|---|---|---|---|---|---|"]
            md += ["| %s:%d | %s.%s | %s | %s | %s | %s | %s |" % (r["file"], r["line"], r["struct"], r["member"], r["cls"],
                                                                  fmt(r["N"]), fmt(r["R"]), fmt(r["H"]),
                                                                  line_of(r).split(" | ", 1)[-1] if " | " in line_of(r) else "")
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
