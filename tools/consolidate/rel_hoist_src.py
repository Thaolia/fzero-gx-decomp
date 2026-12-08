#!/usr/bin/env python3
"""Propose the SOURCE half of a TU hoist: one definition per owned object, under its retail name, no scaffolding.

  rel_hoist_src.py rel/MODULE/TU.c [--symbols symbols.txt] [--out FILE | --apply] [--static-helpers] [--check]
                   [--extern [--extern-sym A,B] [--own A,B]]

Reads the TU file and rewrites it the way the pilot (main_rel/get_line.c, r620) was done by hand:

  1. every per-function copy `<fn>__fzgx_obj_<owner>` and pad `<fn>__fzgx_pad_<ADDR>` and every `<owner>__fzgx_offset_<N>`
     view is mapped to ONE retail name: the owner's own name, or `lbl_<m>_<section>_<ADDR>` when the object sits inside a
     retail symbol that dtk could not split (the name is the address, as dtk would have named it);
  2. the scaffold definitions (the MWCC branch of each `#ifdef __MWERKS__ ... #else <alias> #endif` group, or a plain
     definition) become one definition each, sorted by retail address, inserted after the top include/extern run; an
     object without initialiser gets `= 0` / `= 0.0f` because MWCC lays zero-initialised objects out in DEFINITION order
     and uninitialised ones in an order that follows their first use (a scalar only: an array or struct with `= {0}` goes
     to .data, so a .bss ARRAY cannot be ordered this way: it is emitted uninitialised, in retail address order, listed under
     ORDER and measured by rel_bss_order.py);
     an interior `OWNER__fzgx_offset_N` view that only a layout primer touches (r660: archive.c 897AD/897AE/897B0/8B2AC) is not
     an object of the retail TU and is dropped; `<fn>__fzgx_pool_<OWNER>__fzgx_offset_N` is the retail object at that address, or
     `((u8 *)HOLDER + off)` when a longer retail object (one dtk symbol over several strings) holds the bytes;
  3. the alias groups, the `.fzgxpool` primer functions and the `extern` lines of the objects now defined are deleted, and
     every use is renamed (`NAME[0]` of a now scalar object becomes `NAME`);
  4. a leftover `fzgx_interior.h` include is dropped when nothing uses FZGX_OWNER any more; `fzgx_endian.h` / `mmu_addr.h` are included when
     the text uses their macros (an imported `.data` initialiser with FZGX_BE32_WORD: MWCC stopped at "illegal constant expression").

--extern (r670): an object another TU owns is declared `extern`, never defined (the port links each definition alone: a second definition
of a retail symbol is a duplicate). Ownership is tools/fzgx/tuboundary.py `Ownership.classify`: the configuration first (a split of another
TU's non-import unit, another TU's tus.json `.data` window), the references second (only other TUs' functions read it, or it is shared and
outside the span of the objects only this TU reads); a reference-only verdict is dropped when this TU's code names the object (retail
reaches it off a cluster base) and the object stays defined, noted `defined here`. An interior address of a foreign symbol is not an
object: its aliases become `((u8 *)HOLDER + off)`. A header (or an `extern` line of the file) that declares the object already is left
alone; otherwise one `extern T NAME[..];` carries the scaffold's type. `--extern-sym` forces names, `--own` exempts them.

It does NOT touch typedefs.json / generated headers / symbols.txt / units: it prints what is to be done (the owner type
the header declares against the type now defined, the new symbol names). The MWCC bytes are the proof, not the tool:
--check compiles the rewritten TU as one object (tools/fzgx tutrial) and prints the section sizes, the objects in layout
order and the scaffolding left; then run tools/consolidate/rel_hoist.py, unitcheck / tumatch and the link.

--check ends with a numbered TO DO list (the only part to read): what stays manual from the rewrite (pool objects, aggregates, header types,
scaffolding left) and what the whole-TU object measures against retail through rel_hoist.diagnose (a section that differs, with the retail
object it falls in; a restarted literal pool and the function that begins the second one; neighbour functions that read a symbol of the
range; an import unit that straddles it, with the rel_data_split.py command), or `READY: ...` with the command to run.

Unsupported scaffolding (`fzgx_pool_*`, `fzgx_pad` of aggregates, struct-typed owners) is listed, not guessed: those
need the hand work described in docs/TU_COLLAPSE.md ("Hoist").  --static-helpers turns `static inline` helpers into plain
`static` (the pilot measured that the .rodata literal order of retail needs the helper pooled at its definition).
"""
import argparse
import bisect
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

OWNER = r"lbl_\d+_(?:bss|data|rodata)_[0-9A-Fa-f]+"
# `fn__fzgx_obj_OWNER`, `fn__fzgx_pad_ADDR`, `[fn__]OWNER__fzgx_offset_N` and the older `fn__OWNER` copies
ALIAS = re.compile(rf"\b(?P<fn>\w+?)__fzgx_(?P<kind>obj|pad)_(?P<rest>\w+)\b|\b(?:\w+?__)?(?P<owner>[A-Za-z_]\w*?)__fzgx_offset_(?P<off>[0-9A-Fa-f]+)\b"
                   rf"|\b(?P<fn3>fn_\d+_[0-9A-Fa-f]+)__(?P<own3>{OWNER})\b")
RETAIL = re.compile(r"^lbl_(?P<m>\d+)_(?P<sec>bss|data|rodata)_(?P<addr>[0-9A-Fa-f]+)$")
GROUP = re.compile(r"#ifdef __MWERKS__\n(?P<a>(?:(?!#if|#endif|#else).*\n)*?)#else\n(?P<b>(?:(?!#if|#endif|#else).*\n)*?)#endif\n")
DECL = re.compile(r"^(?P<ext>extern\s+)?(?P<type>(?:const\s+|static\s+)*[A-Za-z_]\w*(?:\s*\*+|\s+)?)\s*(?P<name>\w+__fzgx_\w+|fn_\d+_[0-9A-Fa-f]+__" + OWNER + r")"
                  r"(?P<arr>(?:\[[^\]]*\])*)\s*(?:=\s*(?P<init>.*?))?;[ \t]*(?:/\*.*?\*/)?[ \t]*$", re.M | re.S)
PRIMER = re.compile(r'#pragma section code_type "\.fzgxpool"\n.*?#pragma section code_type "\.text"\n', re.S)
SEC = {"bss": ".bss", "data": ".data", "rodata": ".rodata"}


def load_symbols(path):
    """[(name, section, addr, size)] from a dtk symbols.txt."""
    out = []
    for line in Path(path).read_text().splitlines():
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // (.*)", line)
        if m:
            s = re.search(r"size:0x([0-9A-Fa-f]+)", m[4])
            out.append((m[1], m[2], int(m[3], 16), int(s[1], 16) if s else 0))
    return out


class Obj:
    def __init__(self, name, sec, addr, mod):
        self.name, self.sec, self.addr, self.mod = name, sec, addr, mod
        self.type = None      # C type text of the definition
        self.arr = ""
        self.init = None
        self.extern_type = None
        self.aliases = set()
        self.scalar_use = False
        self.real_use = False   # an alias of it appears outside the alias groups and the layout primers
        self.primer_use = False  # an alias of it appears in a layout primer (the `.fzgxpool` functions that order the `.bss`)
        self.interior = False   # its address is inside a retail symbol (not the start of one)
        self.foreign = None     # why another TU owns it (--extern): the TU declares it `extern` instead of defining it

    @property
    def primer_only(self):
        """An interior `OWNER__fzgx_offset_N` view that a layout primer touches and nothing else does: the unit pipeline's way of ordering `.bss` objects it
        invented, not an object of the retail TU (the owner's definition covers its bytes)."""
        return self.interior and self.primer_use and not self.real_use and bool(self.aliases) and all("__fzgx_offset_" in a for a in self.aliases)

    def definition(self, scalar=lambda t: True):
        """The definition text. `= 0` only on a scalar (a structure or union with `= 0` is not C, `= {0}` would put it in .data): an
        aggregate without an initialiser stays uninitialised (MWCC orders it by first use) and is reported by the caller."""
        init = self.init
        if init is None:
            if self.type is None:
                return None
            if self.arr:
                # an uninitialised .bss array is a plain definition: MWCC places it by first use, rel_bss_order.py measures the result
                return None if self.sec != ".bss" else f"{self.type.strip().replace('static ', '').rstrip()}{'' if self.type.strip().endswith('*') else ' '}{self.name}{self.arr};"
            init = "0.0f" if self.type.strip() in ("f32", "float") else "0" if scalar(self.type) else None
        t = re.sub(r"\bstatic\s+", "", self.type).rstrip()
        if self.sec == ".rodata" and re.search(r"\bconst\b", t):
            t = "static " + t  # a non-static const object goes to .data under MWCC
        sep = "" if t.endswith("*") else " "
        if init is None:
            return f"{t}{sep}{self.name}{self.arr};"
        return f"{t}{sep}{self.name}{self.arr} = {init};"


SCALAR = {"u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64", "int", "char", "short", "long", "float", "double", "uptr", "sptr",
          "BOOL", "bool", "size_t", "unsigned", "signed", "unsigned char", "unsigned short", "unsigned int", "unsigned long", "signed char",
          "vu8", "vu16", "vu32", "vs8", "vs16", "vs32", "wchar_t"}


class TypeIndex:
    """Where the types of a text are declared, found in ONE pass (a regex search per type over a 6 MB file made interview.c minutes long)."""
    PLAIN = re.compile(r"\btypedef\b([^;{}()]*?)\b(\w+)\s*;")
    BRACE_CLOSE = re.compile(r"\}[ \t]*(\w+)\s*;")
    TAGGED = re.compile(r"\b(struct|union|enum)\s+(\w+)\s*\{")

    def __init__(self, text):
        self.text = text
        self.plain = {}   # name -> (start, end, aliased type text)
        self.brace = {}   # name -> (start, end, keyword of the body)
        self.tagged = {}  # tag -> (start, end)
        for m in self.PLAIN.finditer(text):
            self.plain.setdefault(m.group(2), (m.start(), m.end(), " ".join(m.group(1).split())))
        for m in self.BRACE_CLOSE.finditer(text):
            name = m.group(1)
            if name in self.brace or name in self.plain:
                continue
            depth, i = 0, m.start()
            while i >= 0:
                depth += (text[i] == "}") - (text[i] == "{")
                if depth == 0:
                    break
                i -= 1
            if i < 0:
                continue
            st = text.rfind("typedef", max(0, i - 80), i + 1)
            head = text[st:i] if st >= 0 else ""
            if st >= 0 and ";" not in head and "}" not in head:
                self.brace[name] = (st, m.end(), (head.split() + [""])[1] if len(head.split()) > 1 else "")
        for m in self.TAGGED.finditer(text):
            if m.group(2) in self.tagged:
                continue
            depth, i = 0, m.end() - 1
            while i < len(text):
                depth += (text[i] == "{") - (text[i] == "}")
                i += 1
                if depth == 0:
                    break
            n = re.compile(r"\s*;").match(text, i)
            if n:
                self.tagged[m.group(2)] = (m.start(), n.end())


def scalar_type(t, idx):
    """True when the type text `t` is a pointer, a builtin or a typedef of one (`typedef u32 X;`, `typedef enum {..} X;`); `idx`: TypeIndex."""
    t = re.sub(r"\b(?:const|volatile|static|register)\b", "", t).strip()
    if t.endswith("*") or t in SCALAR:
        return True
    if re.fullmatch(r"[A-Za-z_]\w*", t):
        if t in idx.plain:
            base = idx.plain[t][2]
            base = re.sub(r"^typedef\b", "", base).strip()
            return scalar_type(base, idx) if base and base != t and not base.startswith(("struct", "union")) else False
        if t in idx.brace:
            return idx.brace[t][2] == "enum"
    return False


def retail_of(alias, kind, syms, mod, section_hint):
    """(name, section, addr) of the retail object an alias stands for."""
    m = RETAIL.match(alias)
    if m:
        return alias, SEC[m["sec"]], int(m["addr"], 16), m["m"]
    return None


def analyse(text, syms, mod_name):
    by_name = {n: (s, a, z) for n, s, a, z in syms}
    mods = {m["m"] for m in (RETAIL.match(n) for n in by_name) if m}
    modnum = None
    for m in re.finditer(r"\blbl_(\d+)_(?:bss|data|rodata)_[0-9A-Fa-f]+", text):
        modnum = m[1]
        break
    objs, unsupported = {}, []
    views = {}  # alias -> (holder Obj, byte offset): a pool copy of bytes INSIDE a retail object that has its own definition

    # symbols of the data sections sorted by address: the owner of an address by bisection (the old linear scan made a TU with
    # thousands of aliases quadratic: interview.c, 147k lines)
    by_sec = {}
    for n, (s, a, z) in by_name.items():
        if s in (".rodata", ".data", ".bss"):
            by_sec.setdefault(s, []).append((a, n, z))
    for v in by_sec.values():
        v.sort()
    starts = {s: [a for a, _, _ in v] for s, v in by_sec.items()}
    all_data = sorted((a, n, z, s) for s, v in by_sec.items() for a, n, z in v)
    all_starts = [x[0] for x in all_data]

    def holder(sec, addr):
        """(address, name, size) of the symbol of `sec` that holds `addr`, or None (the last few symbols below: dtk symbols can nest)"""
        v = by_sec.get(sec, [])
        i = bisect.bisect_right(starts.get(sec, []), addr) - 1
        for j in range(i, max(i - 8, -1), -1):
            a, n, z = v[j]
            if a <= addr < a + max(z, 1):
                return a, n, z
        return None

    def obj_for(addr, sec):
        if sec not in (".rodata", ".data", ".bss"):
            return None  # a view of code (jump table owner, function interior): nothing to define
        key = (sec, addr)
        if key not in objs:
            # the retail symbol that holds the address names it; an inner address gets the dtk name for it
            h = holder(sec, addr)
            if h and h[0] == addr:
                name = h[1]
            else:
                name = f"lbl_{modnum}_{sec[1:]}_{addr:X}"
            objs[key] = Obj(name, sec, addr, modnum)
            objs[key].interior = not (h and h[0] == addr)
        return objs[key]

    def resolve(alias):
        if alias in views:
            return views[alias][0]
        m = ALIAS.fullmatch(alias)
        if m and m["owner"] and m["owner"].startswith("fzgx_pool_") and int(m["off"], 16):
            # `fn__fzgx_pool_<OWNER>__fzgx_offset_N` (N > 0): bytes the function copied from inside OWNER. When a retail object that
            # starts earlier holds them (dtk could not split a run of strings) they are read through that object, not a new one
            home = by_name.get(m["owner"][len("fzgx_pool_"):])
            if home is not None and home[0] in (".data", ".rodata"):
                addr = home[1] + int(m["off"], 16)
                h = holder(home[0], addr)
                if h is not None and h[0] != addr:
                    views[alias] = (obj_for(h[0], home[0]), addr - h[0])
                    return views[alias][0]
        o = resolve_any(alias)
        return o if o is None or o.sec in (".rodata", ".data", ".bss") else None

    def resolve_any(alias):
        m = ALIAS.fullmatch(alias)
        if not m:
            return None
        if m["own3"]:
            home = by_name.get(m["own3"])
            return obj_for(home[1], home[0]) if home else None
        if m["owner"]:
            # `fn__fzgx_pool_<OWNER>__fzgx_offset_N`: a pool copy of a retail object (a string the function reads), the same view of OWNER
            home = by_name.get(m["owner"]) or by_name.get(re.sub(r"^fzgx_pool_", "", m["owner"]))
            if home is None:
                return None
            return obj_for(home[1] + int(m["off"], 16), home[0])
        rest = m["rest"]
        r = RETAIL.match(rest)
        if m["kind"] == "obj" and r:
            return obj_for(int(r["addr"], 16), SEC[r["sec"]])
        if m["kind"] == "obj" and rest in by_name:
            return obj_for(by_name[rest][1], by_name[rest][0])
        if m["kind"] == "pad":
            addr = int(rest, 16)
            home = next((s for s in (".bss", ".data", ".rodata") if holder(s, addr) is not None), None)
            if home is None:
                # a hole between two retail symbols (dtk sized the owner short): the section of the one just below
                i = bisect.bisect_right(all_starts, addr) - 1
                if i < 0:
                    return None
                return obj_for(addr, all_data[i][3])
            return obj_for(addr, home)
        return None

    # definitions (MWCC branch of the alias groups, or plain definitions). A group keeps whatever its MWCC branch holds besides
    # alias definitions (a macro, a helper): `defs` entries are (span, body, kept text).
    defs = []
    for g in GROUP.finditer(text):
        if "__fzgx_" in g["a"] + g["b"]:
            defs.append((g.span(), g["a"], group_residual(g["a"], g["b"])))
    spans = sorted(s for s, _, _ in defs)
    span_starts = [a for a, _ in spans]
    for m in DECL.finditer(text):
        i = bisect.bisect_right(span_starts, m.start()) - 1
        if i >= 0 and spans[i][0] <= m.start() < spans[i][1]:
            continue
        defs.append(((m.start(), m.end() + 1), m.group(0) + "\n", ""))
    aliases = set()
    for span, body, _keep in defs:
        for d in DECL.finditer(body):
            alias = d["name"]
            o = resolve(alias)
            if o is None:
                unsupported.append(alias)
                continue
            aliases.add(alias)
            o.aliases.add(alias)
            if d["ext"]:
                o.extern_type = o.extern_type or (d["type"].strip(), d["arr"])
                continue
            if "fzgx_pool" in alias:
                if "__fzgx_offset_" not in alias:
                    unsupported.append(alias)
                continue  # a pool copy of an owner's bytes: the retail object's own definition (the data import) stands for it
            o.type, o.arr = d["type"].strip(), d["arr"]
            o.init = d["init"].strip() if d["init"] else None
    for m in ALIAS.finditer(text):
        a = m.group(0)
        if a not in aliases and resolve(a) is not None and ("fzgx_pool" not in a or "__fzgx_offset_" in a):
            o = resolve(a)
            o.aliases.add(a)
            aliases.add(a)
        elif "fzgx_pool" in a and a not in aliases:
            unsupported.append(a)
    # which objects the code really touches: an alias outside the alias groups and the layout primers (the primers order the `.bss`
    # objects of the per-function units and name views nobody reads)
    dspans = sorted(sp for sp, _, _ in defs)
    dstarts = [a for a, _ in dspans]
    prim = [m.span() for m in PRIMER.finditer(text)]
    prim_starts = [a for a, _ in prim]
    for m in ALIAS.finditer(text):
        a = m.group(0)
        o = resolve(a) if ("fzgx_pool" not in a or "__fzgx_offset_" in a) else None
        if o is None:
            continue
        pos = m.start()
        i = bisect.bisect_right(dstarts, pos) - 1
        if i >= 0 and dspans[i][0] <= pos < dspans[i][1]:
            continue
        i = bisect.bisect_right(prim_starts, pos) - 1
        if i >= 0 and prim[i][0] <= pos < prim[i][1]:
            o.primer_use = True
            continue
        o.real_use = True
    return objs, defs, aliases, sorted(set(unsupported)), views


def group_residual(a, b):
    """What an alias group (`#ifdef __MWERKS__ a #else b #endif`) holds besides the alias definitions, re-wrapped the way it was
    (the hoisted TU deletes the aliases; a macro or helper that shared the group stays, in the branch it belonged to)."""
    def bare(t):
        return re.sub(r"/\*.*?\*/|//[^\n]*|\s+", "", t)
    ra = DECL.sub("", a)
    rb = "".join(l for l in b.splitlines(True)
                 if "__fzgx_" not in l and not re.match(r"\s*FZGX_OWNER\(", l) and "fzgx_interior.h" not in l)
    rb = DECL.sub("", rb)
    ra, rb = (ra if bare(ra) else ""), (rb if bare(rb) else "")
    if ra and rb:
        return f"#ifdef __MWERKS__\n{ra}#else\n{rb}#endif\n"
    if ra:
        return f"#ifdef __MWERKS__\n{ra}#endif\n"
    if rb:
        return f"#ifndef __MWERKS__\n{rb}#endif\n"
    return ""


def import_defs(module, names):
    """{name: (plain definition text, include/extern lines)} from the data-import units (rel_import_defs.py). One collect for all the
    names: it parses each importer unit once (a call per name re-read the unit every time: minutes on interview.c)."""
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools/consolidate"))
    import rel_import_defs
    from fzgx.project import Project
    p = Project()
    out = {}
    names = set(names)
    if not names:
        return out
    found, _ = rel_import_defs.collect(p, module, [], names)
    for d, pre in found:
        inc, ext, _ = rel_import_defs.render_block([(d, pre)], None)
        out[d.name] = (d.render(), inc + ext)
    return out


TYPE_WORDS = {"const", "volatile", "static", "extern", "struct", "union", "enum", "unsigned", "signed", "void", "char", "short", "int", "long",
              "float", "double", "register", "typedef"}


def type_decl(text, name, idx):
    """(start, end) of the statement that declares the type `name` (`typedef .. name;`, `struct name {..};`), with the `#ifndef`
    guard that wraps it when there is one; None when the text does not define it."""
    if name in idx.plain:
        start, end, _ = idx.plain[name]
    elif name in idx.brace:
        start, end, _ = idx.brace[name]
    elif name in idx.tagged:
        start, end = idx.tagged[name]
    else:
        return None
    # the guard `#ifndef X / #define X / <decl> / #endif`
    pre = text[:start].rstrip().splitlines()[-2:]
    if len(pre) == 2 and pre[0].startswith("#ifndef") and pre[1].startswith("#define") and text[end:].lstrip().startswith("#endif"):
        gs = text.rfind(pre[0], 0, start)
        ge = text.index("#endif", end) + len("#endif")
        return gs, ge
    return start, end


def lift_types(text, first, needed):
    """Move the declarations of the types in `needed` that sit after offset `first` (inside function blocks) up to `first`, with the
    types they use: the TU's definitions go there and must see them. Returns (text, [names moved], [names it could not find])."""
    moved, missing, lifted = [], [], []
    queue = list(needed)
    seen = set()
    idx = TypeIndex(text)
    while queue:
        n = queue.pop(0)
        if n in seen or n in TYPE_WORDS:
            continue
        seen.add(n)
        d = type_decl(text, n, idx)
        if d is None:
            continue
        if d[0] < first:
            continue
        body = text[d[0]:d[1]]
        lifted.append((d[0], d[1], n))
        queue += [w for w in re.findall(r"\b[A-Za-z_]\w*\b", body) if w != n and w not in TYPE_WORDS]
    if not lifted:
        return text, [], []
    lifted = sorted(set(lifted))
    # a type that another one names goes first (by value or by pointer, C needs the name declared); the file's order otherwise
    names = {n for _, _, n in lifted}
    deps = {n: {w for w in re.findall(r"\b[A-Za-z_]\w*\b", text[a:b]) if w in names and w != n} for a, b, n in lifted}
    order, done = [], set()
    while len(order) < len(lifted):
        nxt = next((x for x in lifted if x[2] not in done and deps[x[2]] <= done), None) or next(x for x in lifted if x[2] not in done)
        order.append(nxt)
        done.add(nxt[2])
    pieces = [text[a:b] for a, b, _ in order]
    out, pos = [], 0
    for a, b, _ in lifted:
        if a < pos:
            continue
        out.append(text[pos:a])
        pos = b
    out.append(text[pos:])
    text = "".join(out)
    k = text.find("/* fzgx:begin")
    k = first if k < 0 else min(first, k)
    return text[:k] + "\n".join(pieces) + "\n" + text[k:], [n for _, _, n in lifted], missing


MACRO_HEADERS = ("fzgx_endian.h", "mmu_addr.h")


def ensure_macro_includes(text):
    """Add the include of a macro-only header the text uses and does not include (FZGX_BE32_WORD of an imported `.data` initialiser, r670
    spline_d: MWCC then stops at `illegal constant expression`). Under MWCC the macros are the identity, so no byte changes. Returns (text, [headers])."""
    added = []
    for h in MACRO_HEADERS:
        path = ROOT / "include" / h
        if not path.exists() or re.search(rf'^#include\s+"{re.escape(h)}"', text, re.M):
            continue
        names = [n for n in re.findall(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", path.read_text(), re.M) if not n.endswith("_H")]
        if not any(re.search(rf"\b{re.escape(n)}\b", text) for n in names):
            continue
        m = re.search(r'^#include\s+"types\.h"[ \t]*\n', text, re.M)
        k = m.end() if m else 0
        text = text[:k] + f'#include "{h}"\n' + text[k:]
        added.append(h)
    return text, added


def included_decls(text):
    """{name: type text} of every `extern T NAME[..];` that the text's `#include "..."` lines reach (include/, depth 4): a foreign object that a
    header already declares needs no declaration of its own (a second one with another type is a redeclaration error)."""
    out, seen = {}, set()
    ext = re.compile(r"^extern\s+((?:const\s+)?\w[\w\s]*?\s*\**)\s*\b(\w+)\b\s*(\[[^\]]*\])?;", re.M)

    def walk(src, depth):
        for inc in re.findall(r'^#include\s+"([^"]+)"', src, re.M):
            f = ROOT / "include" / inc
            if inc in seen or not f.is_file():
                continue
            seen.add(inc)
            body = f.read_text()
            for m in ext.finditer(body):
                out.setdefault(m.group(2), m.group(1).strip() + (m.group(3) or ""))
            if depth < 4:
                walk(body, depth + 1)
    walk(text, 0)
    return out


def rewrite(text, objs, defs, aliases, syms, static_helpers, module=None, views=None):
    notes = []
    junk = sorted((o for o in objs.values() if o.primer_only), key=lambda o: o.addr)
    if junk:
        owners = sorted({a.split("__fzgx_offset_")[0].split("__")[-1] for o in junk for a in o.aliases})
        notes.append(f"{len(junk)} interior view(s) only a layout primer touches are not objects (the owner's definition covers them): "
                     + ", ".join(o.name for o in junk[:8]) + (" ..." if len(junk) > 8 else "") + f" (inside {', '.join(owners[:4])})")
        objs = {k: o for k, o in objs.items() if not o.primer_only}
    # a type seen on an `extern` line of the file wins over the scaffold's (the code is written against it): one pass over the file
    file_ext = {}
    for m in re.finditer(r"^extern\s+((?:const\s+)?\w+(?:\s*\*+)?)\s*\b(\w+)\b\s*(\[[^\]]*\])?;", text, re.M):
        file_ext.setdefault(m.group(2), (m.group(1).strip(), m.group(3)))
    for o in objs.values():
        fe = file_ext.get(o.name)
        if fe and (o.type is None or o.type != fe[0]):
            if o.type is not None:
                notes.append(f"{o.name}: scaffold type {o.type} replaced by the file's extern type {fe[0]}")
            o.type = fe[0]
            if not o.arr and fe[1]:
                o.arr = fe[1]
        if o.type is None and o.extern_type:
            o.type, o.arr = o.extern_type
            notes.append(f"{o.name}: type {o.type}{o.arr} taken from a view declaration (no definition seen)")
    spans = sorted(((sp, keep) for sp, _, keep in defs), key=lambda x: x[0])
    out, pos = [], 0
    for (a, b), keep in spans:
        out.append(text[pos:a])
        if keep:
            out.append(keep)  # what the MWCC branch of an alias group held besides alias definitions
            notes.append(f"kept the non-alias text of an `#ifdef __MWERKS__` group at offset {a}: {keep.strip()[:60]!r}")
        pos = b
    out.append(text[pos:])
    text = "".join(out)
    text = PRIMER.sub("", text)
    names = {o.name for o in objs.values() if not o.foreign}
    text = re.sub(r"^extern\s+(?:const\s+)?\w+(?:\s*\*+)?\s*\b(\w+)\b\s*(?:\[[^\]]*\])?;[ \t]*\n",
                  lambda m: "" if m.group(1) in names else m.group(0), text, flags=re.M)
    # every alias to its object in ONE pass (one substitution per alias made the cost quadratic)
    amap = {}
    for alias in aliases:
        o = next((x for x in objs.values() if alias in x.aliases), None)
        if o is not None:
            amap[alias] = o
    if amap:
        def sub(m):
            o = amap.get(m.group(2))
            if o is None:
                return m.group(0)
            if views and m.group(2) in views:
                # a pool copy read through the retail object that holds its bytes (`&alias` is the same address, `alias[0]` its first byte)
                at = f"((u8 *){o.name} + {views[m.group(2)][1]:#x})"
                return at if (m.group(1) and not m.group(3)) else (m.group(1) or "") + at + (m.group(3) or "")
            return (m.group(1) or "") + (o.name if (m.group(3) and not o.arr) else o.name + (m.group(3) or ""))
        text = re.sub(r"(?<!&)(&[ \t]*)?\b([A-Za-z_]\w*)\b(\[0\])?", sub, text)
    if "FZGX_OWNER" not in text and "__fzgx_owner" not in text:
        text = text.replace('#include "fzgx_interior.h"\n', "", 1)
    if static_helpers:
        text = re.sub(r"^static inline ", "static ", text, flags=re.M)
    block = ["/* The objects of this TU, in retail order. MWCC lays zero initialised objects out in definition order",
             " * (uninitialised ones follow their first use), so every scalar carries `= 0`. */"]
    bad, imported, pre_lines, unverified = [], [], [], []
    imp = import_defs(module, [o.name for o in objs.values() if not o.foreign and o.definition(lambda t: True) is None]) if module else {}
    # the names the file already defines under their retail name, found once
    defined = {m.group(1) for m in re.finditer(
        r"^(?!extern\b|static\b|return\b|goto\b|else\b|case\b|typedef\b)[A-Za-z_][\w \t\*]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*(?:=|;)", text, re.M) if m.group(1) in names}
    tidx = TypeIndex(text)
    scalar = lambda t: scalar_type(t, tidx)
    # objects another TU owns (--extern): declared, never defined. A header that the text includes, or an `extern` line the file kept, declares
    # it already; otherwise one `extern` line carries the scaffold's type (or an unsized byte array when the scaffold knew none)
    hdecl = included_decls(text) if any(o.foreign for o in objs.values()) else {}
    kept = {m.group(1) for m in re.finditer(r"^extern\s+[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*;", text, re.M)}
    externs = []
    for o in sorted((o for o in objs.values() if o.foreign), key=lambda o: ((".rodata", ".data", ".bss").index(o.sec), o.addr)):
        if o.name in hdecl or o.name in kept:
            notes.append(f"{o.name}: another TU owns it ({o.foreign}); declared already by {'a header' if o.name in hdecl else 'the file'}, left alone")
            continue
        ty = re.sub(r"\bstatic\s+", "", o.type or "u8").strip()
        arr = o.arr if o.type else "[]"
        externs.append(f"extern {ty}{'' if ty.endswith('*') else ' '}{o.name}{arr};")
        notes.append(f"{o.name}: another TU owns it ({o.foreign}); `extern {ty} {o.name}{arr};` instead of a definition")
    for o in sorted(objs.values(), key=lambda o: ((".rodata", ".data", ".bss").index(o.sec), o.addr)):
        if o.foreign:
            continue
        if o.name in defined:
            notes.append(f"{o.name}: the file already defines it under its retail name (kept in place, its order decides)")
            continue
        d = o.definition(scalar)
        if d is None and o.name in imp:
            d, inc = imp[o.name]
            d = d.rstrip("\n")
            # the importer's `extern` list names every object its initialisers mention: the ones this TU defines are declared by their
            # definitions (a second declaration with the importer's type is a redeclaration error)
            own = lambda i: (re.match(r"extern\s+[\w\s\*]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*;", i) or [None, None])[1] in names
            pre_lines += [i for i in inc if i not in pre_lines and i not in text and not own(i)]
            imported.append(o.name)
            if o.sec == ".bss" and "=" not in d:
                bad.append(o.name)  # an uninitialised aggregate: MWCC orders it by first use, the byte comparison decides
        elif d is not None and o.sec == ".bss" and "=" not in d:
            bad.append(o.name)  # an uninitialised aggregate or struct: first-use order
            if o.interior and (o.arr or not scalar(o.type or "")):
                unverified.append(o.name)
        if d is None:
            bad.append(o.name)
            d = f"/* TODO {o.sec} array/aggregate {o.name}: no definition order available for it */"
        block.append(d)
    if unverified:
        notes.append(f"{len(unverified)} array/struct definition(s) sit INSIDE a larger dtk symbol and are emitted unverified (a view of an earlier "
                     "definition would overlap it: `--check` measures the compiled extents and turns such an object into a view): " + ", ".join(unverified[:6]))
    notes.append(f"{len(imported)} aggregate definitions taken from the data imports (rel_import_defs.py): " + ", ".join(imported[:8]) + (" ..." if len(imported) > 8 else "")) if imported else None
    # the block goes where the prologue's types are all known: right before the first function block, with the declarations of the types
    # its definitions name that the function blocks carry (lifted up: the definitions are one block in retail order)
    k = text.find("/* fzgx:begin")
    first = k if k >= 0 else len(text)
    words = {w for o in objs.values() for w in re.findall(r"\b[A-Za-z_]\w*\b", (o.type or "") + o.arr) if w not in TYPE_WORDS and w not in SCALAR}
    words |= {w for d in block for w in re.findall(r"\b[A-Za-z_]\w*\b", d.split("=")[0]) if w not in TYPE_WORDS and w not in SCALAR and w not in names}
    if k >= 0 and words:
        text, moved, _ = lift_types(text, k, sorted(words))
        if moved:
            notes.append("type declarations moved up before the objects' block (they were inside function blocks): " + ", ".join(moved[:8]))
        k = text.find("/* fzgx:begin")
    if k >= 0:
        text = text[:k] + "".join(i + "\n" for i in pre_lines) + "".join(e + "\n" for e in externs) + "\n".join(block) + "\n\n" + text[k:]
    else:
        m = re.match(r"(?:(?:#include[^\n]*|extern[^\n]*|)\n)*", text)
        end = m.end()
        text = text[:end] + ("\n" if not text[:end].endswith("\n\n") else "") + "".join(i + "\n" for i in pre_lines) + "".join(e + "\n" for e in externs) + "\n".join(block) + "\n\n" + text[end:].lstrip("\n")
    text = re.sub(r"\n{3,}", "\n\n", text)
    text, added = ensure_macro_includes(text)
    if added:
        notes.append("included " + ", ".join(added) + " (the text uses its macros: the definitions come before the blocks' own includes)")
    return text, notes, bad


POOLSTR = re.compile(r'^static\s+const\s+char\s+(\w*fzgx_pool_strings_\w+)\s*\[[^\]]*\]\s*=\s*((?:"(?:[^"\\\n]|\\.)*"\s*)+);[ \t]*(?:/\*.*?\*/)?[ \t]*\n', re.M)


def pool_strings(text):
    """The per-function string copies (`static const char fn_X_fzgx_pool_strings_lbl_<m>_rodata_<ADDR>_<OFF>[N] = "...";`) go back to the
    string literals they stand for: each use becomes the literal, the definition goes. Under MWCC the literal is pooled at its first use,
    which is where retail has it; a copy named after a .rodata address needs `#pragma readonly_strings on` at the top of the TU (strings
    otherwise go to .data). Returns (text, [names])."""
    found = {m.group(1): " ".join(m.group(2).split()) for m in POOLSTR.finditer(text)}
    if not found:
        return text, []
    text = POOLSTR.sub("", text)
    text = re.sub(r"\b(\w*fzgx_pool_strings_\w+)\b", lambda m: found.get(m.group(1), m.group(0)), text)
    if any("_rodata_" in n for n in found) and not re.search(r"#pragma\s+readonly_strings\s+on", text):
        inc = list(re.finditer(r'^#include[^\n]*\n', text, re.M))
        k = inc[-1].end() if inc else 0
        text = text[:k] + "#pragma readonly_strings on\n" + text[k:]
    return text, sorted(found)


def overlapped_views(objs, elf):
    """[(inner Obj, outer Obj)]: an interior object whose retail address lies inside the COMPILED extent of an earlier definition is a view
    of it, not an object (a `u32[1536]` at 3C4D8 reaches 3C4DC). Unlike a dtk symbol that hides several adjacent objects (6D620 is four
    `ScreenFx` arrays: the first one ends before 6D680), only the compiled sizes tell them apart."""
    sizes = {sy["name"]: sy["size"] for sy in elf.symbols() if sy["size"] and sy["name"]}
    out, by_sec = [], {}
    for o in objs.values():
        if not o.primer_only:
            by_sec.setdefault(o.sec, []).append(o)
    for lst in by_sec.values():
        cur = None
        for o in sorted(lst, key=lambda o: o.addr):
            if cur is not None and o.interior and o.addr < cur.addr + sizes.get(cur.name, 0):
                out.append((o, cur))
                continue
            if o.name in sizes and (cur is None or o.addr + sizes[o.name] > cur.addr + sizes.get(cur.name, 0)):
                cur = o
    return out


def size_fixes(p, module, objs, elf):
    """[(Obj, new element count, retail size, compiled size)] for the single-dimension arrays whose compiled size differs from the retail
    symbol's (the scaffold copy was sized in bytes or by another view): the element size is the compiled size over the count."""
    syms = p.symbols(module)
    sizes = {}
    for sy in elf.symbols():
        if sy["size"] and sy["name"]:
            sizes[sy["name"]] = sy["size"]
    out = []
    for o in objs.values():
        want = syms[o.name].size if o.name in syms else 0
        have = sizes.get(o.name)
        if not want or not have or have == want:
            continue
        m = re.fullmatch(r"\[(0x[0-9A-Fa-f]+|\d+)\]", o.arr or "")
        if m:
            n = int(m.group(1), 0)
            if n and have % n == 0 and want % (have // n) == 0:
                out.append((o, want // (have // n), want, have))
                continue
        out.append((o, None, want, have))
    return out


def mark_foreign(objs, views, module, tu, auto, forced, own):
    """Set `Obj.foreign` on the objects another TU owns (`tuboundary.Ownership`; `forced` names more, `own` names the exceptions). An interior
    object of a foreign symbol (an address inside it, not a symbol of its own) is not declared: its aliases become views of the holder."""
    sys.path.insert(0, str(ROOT / "tools"))
    from fzgx import tuboundary
    from fzgx.project import Project
    ow = tuboundary.Ownership(Project(), module, tu)
    kept = []
    for key, o in sorted(objs.items(), key=lambda kv: kv[1].addr):
        if o.name in own:
            continue
        if o.name in forced:
            o.foreign = "named by --extern-sym"
        elif auto:
            verdict, why = ow.classify(o.sec, o.addr)
            if verdict == "foreign" or (verdict == "foreign?" and not o.real_use):
                o.foreign = why
            elif verdict == "foreign?":
                kept.append(f"{o.name}: {why}, but this TU's code names it (retail reaches it off a cluster base): defined here (--extern-sym {o.name} to declare it)")
        if not o.foreign or not o.interior:
            continue
        h = ow.holder(o.sec, o.addr)
        if h is None or h.addr == o.addr:
            continue
        outer = objs.get((o.sec, h.addr))
        if outer is None:
            outer = Obj(h.name, o.sec, h.addr, o.mod)
            outer.foreign = o.foreign
            objs[(o.sec, h.addr)] = outer
        for al in o.aliases:
            views[al] = (outer, o.addr - h.addr)
            outer.aliases.add(al)
        del objs[key]
    return kept


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--symbols")
    ap.add_argument("--file", help="read this text instead of src/<tu> (tests)")
    ap.add_argument("--out")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--static-helpers", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--extern", action="store_true",
                    help="declare `extern` (never define) the objects another TU owns: a split of another TU's unit, another TU's tus.json `.data` window, "
                         "or only other TUs' functions read it / shared and outside this TU's span (tuboundary.Ownership); an interior address of such an "
                         "object becomes a view of it")
    ap.add_argument("--extern-sym", default="", metavar="A,B", help="more objects to declare extern (implies --extern for them)")
    ap.add_argument("--own", default="", metavar="A,B", help="objects --extern would call foreign that this TU defines anyway")
    ap.add_argument("--headers", help="generated headers to compare the types against (default include/rel/<module>)")
    a = ap.parse_args()
    path = Path(a.file) if a.file else ROOT / "src" / a.tu
    module = a.tu.split("/")[1]
    original = text = path.read_text()
    # older generations spell the copies `fn_X__fn_X_NAME` and `fn_X_fzgx_obj_NAME`: bring them to `fn_X__NAME` / `fn_X__fzgx_obj_NAME`
    text = re.sub(r"\b(fn_\d+_[0-9A-Fa-f]+)__\1_(?=\w)", r"\1__", text)
    text = re.sub(r"\b(fn_\d+_[0-9A-Fa-f]+)_fzgx_(obj|pad)_", r"\1__fzgx_\2_", text)
    syms = load_symbols(a.symbols or ROOT / "config/GFZE01" / module / "symbols.txt")
    text, strings = pool_strings(text)
    objs, defs, aliases, unsupported, views = analyse(text, syms, module)
    if a.extern or a.extern_sym:
        kept_own = mark_foreign(objs, views, module, a.tu, auto=a.extern, forced={n for n in a.extern_sym.split(",") if n}, own={n for n in a.own.split(",") if n})
    new, notes, bad = rewrite(text, objs, defs, aliases, syms, a.static_helpers, module, views)
    if strings:
        notes.append(f"{len(strings)} pool string copies went back to literals: " + ", ".join(strings[:4]) + (" ..." if len(strings) > 4 else ""))
    for o in sorted(objs.values(), key=lambda o: (o.sec, o.addr)):
        print(f"{o.sec:7} {o.addr:#09x} {o.name:24} {(o.type or '?')}{o.arr} <- {', '.join(sorted(o.aliases))}", file=sys.stderr)
    for n in notes + (kept_own if (a.extern or a.extern_sym) else []):
        print("note:", n, file=sys.stderr)
    hdir = Path(a.headers) if a.headers else ROOT / "include/rel" / module
    mismatched = {}  # object -> (header declaration, new type, [headers])
    # one pass per header (a regex search per object and header made interview.c's 9,000 objects minutes long)
    decls = {}  # name -> [(header, declaration text)]
    ext_re = re.compile(r"^extern\s+(?:const\s+)?(\w[\w\s]*?\s*\**)\s*\b(\w+)\b\s*(\[[^\]]*\])?;", re.M)
    obj_re = re.compile(r"^extern\s+(Obj_\w+)\s+(\w+);", re.M)
    for h in sorted(hdir.glob("*.h")):
        ht = h.read_text()
        first = {}  # the first plain `extern T NAME[..];` of the header wins, then an `extern Obj_X NAME;` whose typedef is there
        for m in ext_re.finditer(ht):
            first.setdefault(m.group(2), m.group(1).strip() + (m.group(3) or ""))
        for m in obj_re.finditer(ht):
            if m.group(2) not in first and re.search(rf"^typedef struct \{{.*?\}} {re.escape(m.group(1))};", ht, re.M | re.S):
                first[m.group(2)] = m.group(1)
        for n, d in first.items():
            decls.setdefault(n, []).append((h.name, d))
    for o in sorted(objs.values(), key=lambda o: o.addr):
        mine = (o.type or "").replace("static ", "").strip() + o.arr
        if not mine or o.foreign:
            continue  # no definition emitted for it (listed under MANUAL)
        for hname, decl in decls.get(o.name, []):
            if decl.replace(" ", "") != mine.replace(" ", ""):
                mismatched.setdefault(o.name, (decl, mine, []))[2].append(hname)
    todo = []
    for name, (decl, mine, headers) in mismatched.items():
        print(f"header: {', '.join(headers)} declare {name} as `{decl}`, now defined as `{mine}`", file=sys.stderr)
    if mismatched:
        names = " ".join(f"--only {n}" for n in list(mismatched)[:3])
        todo.append(f"{len(mismatched)} header type(s) disagree with the definitions now emitted ({', '.join(list(mismatched)[:5])}{'...' if len(mismatched) > 5 else ''}): "
                    f"either the definition takes the header's type, or set each in config/GFZE01/{module}/typedefs.json (`\"NAME\": {{\"type\": \"T\"}}`) "
                    f"and run `fzgx headers --module {module} --tu {a.tu.split('/', 2)[2]} {names} --write` inside `flock .fzgx/portable/headers.lock`, then unitcheck every includer")
    if unsupported:
        print("MANUAL (unsupported scaffolding):", ", ".join(unsupported), file=sys.stderr)
        todo.append("scaffolding the rewrite cannot place: " + ", ".join(unsupported[:8])
                    + " (`fzgx_pool_gap_*`: a retail object the TU never names, define it as `lbl_<m>_<section>_<ADDR>` with the size symbols.txt gives; "
                    "`fzgx_pool_rodata_*`/`_data_*`/`_table_*`/`_color*`: literals and tables the functions' own constants regenerate once the TU is one unit, "
                    "else define each under its retail name)")
    if bad:
        unplaced = [n for n in bad if re.search(rf"/\* TODO \S+ array/aggregate {re.escape(n)}:", new)]
        ordered = [n for n in bad if n not in unplaced]
        if ordered:
            print("ORDER (uninitialised .bss definitions, placed by first use):", ", ".join(ordered), file=sys.stderr)
            todo.append("uninitialised .bss definitions are emitted in retail address order but MWCC places them by FIRST USE: " + ", ".join(ordered[:8])
                        + (" ..." if len(ordered) > 8 else "") + "; measure with `python3 tools/consolidate/rel_bss_order.py " + a.tu
                        + " --file OUT.c` (it adds the placeholder only when the device total goes down)")
        if unplaced:
            print("MANUAL (aggregate in .bss/.data has no definition-order spelling):", ", ".join(unplaced), file=sys.stderr)
            todo.append("an aggregate in .data/.rodata has no definition here (its type or initialiser is unknown; a `.data` object needs its bytes): place "
                        + ", ".join(unplaced[:8]) + " by hand (rel_import_defs.py can write the definition from the data import or the retail bytes)")
    left = sorted(set(re.findall(r"\b\w*__fzgx_\w+\b", new)))
    if left:
        print("scaffolding still in the text:", ", ".join(left[:12]), file=sys.stderr)
        todo.append("scaffolding still in the text (unrecognised alias forms): " + ", ".join(left[:8]) + ": map each to its retail object by hand")
    vdecl = [n.split(":")[0] for n in notes if "taken from a view declaration" in n]
    if vdecl:
        todo.append(f"{len(vdecl)} object(s) get their type from a view declaration only, no definition was seen ({', '.join(vdecl[:5])}{'...' if len(vdecl) > 5 else ''}): "
                    "check each type (an `u8[]` placeholder is not an object layout) against the retail size in symbols.txt")
    def emit():  # after --check: its array-length fixes rewrite `new`
        if a.apply:
            path.write_text(new)
        elif a.out:
            Path(a.out).write_text(new)
        else:
            sys.stdout.writelines(difflib.unified_diff(original.splitlines(True), new.splitlines(True), f"a/src/{a.tu}", f"b/src/{a.tu}"))

    if not a.check:
        emit()
    if a.check:
        sys.path.insert(0, str(ROOT / "tools"))
        sys.path.insert(0, str(ROOT / "tools/consolidate"))
        import rel_hoist
        from fzgx import poolfix, tutrial
        from fzgx.project import Project
        p = Project()
        obj, msg = tutrial.compile_tu(p, a.tu, text=new)
        for _ in range(3):  # an array sized in bytes (PasteSlot[0x81C0]): the retail size and the compiled one give the element count
            if not obj:
                break
            inner = overlapped_views(objs, poolfix.Elf(obj.read_bytes()))
            if inner:
                for o, outer in inner:
                    for al in o.aliases:
                        views[al] = (outer, o.addr - outer.addr)
                        outer.aliases.add(al)
                    del objs[(o.sec, o.addr)]
                    notes.append(f"{o.name}: lies inside the compiled {outer.name} ({outer.addr:#x}..): a view of it (`((u8 *){outer.name} + {o.addr - outer.addr:#x})`), not an object")
                new, notes2, bad = rewrite(text, objs, defs, aliases, syms, a.static_helpers, module, views)
                notes += [n for n in notes2 if n not in notes]
                obj, msg = tutrial.compile_tu(p, a.tu, text=new)
                continue
            fixes = size_fixes(p, module, objs, poolfix.Elf(obj.read_bytes()))
            todo_sizes = [f for f in fixes if f[1] is None]
            fixable = [f for f in fixes if f[1] is not None]
            if not fixable:
                break
            for o, n, want, have in fixable:
                notes.append(f"{o.name}: defined {have:#x} B, retail has {want:#x} B: array length {o.arr} -> [{n:#x}]")
                o.arr = f"[{n:#x}]"
            new, notes2, bad = rewrite(text, objs, defs, aliases, syms, a.static_helpers, module, views)
            notes += [n for n in notes2 if n not in notes]
            obj, msg = tutrial.compile_tu(p, a.tu, text=new)
        if obj:
            for o, n, want, have in [f for f in size_fixes(p, module, objs, poolfix.Elf(obj.read_bytes())) if f[1] is None]:
                todo.append(f"{o.name}: defined {have:#x} B but retail's symbol is {want:#x} B (symbols.txt): fix the type or the length by hand")
        emit()
        from fzgx import tuboundary
        # the TU map's cut first: a tail (head) that belongs to the neighbour is why its scaffolding exists at all (r660: motasglist_b | load)
        bounds = ["boundary (tools/fzgx/tuboundary.py): " + h for h in tuboundary.neighbour_sharing(p, module, only=Path(a.tu).name)]
        if not obj:
            todo.insert(0, "the rewritten TU does not compile (fix the manual items below first, then re-run --check):\n" + msg.strip()[-600:])
            todo[0:0] = bounds
            print(f"\nTO DO before rel_hoist.py ({len(todo)}):", file=sys.stderr)
            for n, item in enumerate(todo, 1):
                print(f" {n}. " + item.replace("\n", "\n    "), file=sys.stderr)
            sys.exit(1)
        e = poolfix.Elf(obj.read_bytes())
        for s in e.sections:
            if s["size"] and s["name"] in (".text", ".rodata", ".data", ".bss"):
                print(f"{s['name']:8} {s['size']:#x}", file=sys.stderr)
        for s in sorted((s for s in e.symbols() if 0 < s["shndx"] < len(e.sections) and e.sections[s["shndx"]]["name"] in (".data", ".bss", ".rodata") and s["name"] and not s["name"].startswith((".", "@"))),
                        key=lambda s: (e.sections[s["shndx"]]["name"], s["value"])):
            print(f"  {e.sections[s['shndx']]['name']:8} {s['value']:#06x} {s['size']:#x} {s['name']}", file=sys.stderr)
        try:
            found = rel_hoist.diagnose(p, a.tu, text=new)
        except ValueError as exc:
            found = [str(exc)]
        todo = bounds + todo + [f for f in found if not f.startswith("boundary: ")]
        print("", file=sys.stderr)
        if todo:
            print(f"TO DO before rel_hoist.py ({len(todo)}):", file=sys.stderr)
            for n, item in enumerate(todo, 1):
                print(f" {n}. " + item.replace("\n", "\n    "), file=sys.stderr)
        else:
            print(f"READY: the whole-TU object lands in retail; next `python3 tools/consolidate/rel_hoist.py {a.tu} --symbols --patch OUT.patch` "
                  f"(--apply to link) then tumatch --only {Path(a.tu).name}", file=sys.stderr)


if __name__ == "__main__":
    main()
