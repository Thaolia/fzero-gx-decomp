#!/usr/bin/env python3
"""castpast_audit.py: a PAL compile file that views, indexes or offsets a host data object past the end of the host definition (M-174, round 20).

  python3 tools/portable/castpast_audit.py [--version GFZP01] [--module M] [--only SUBSTR] [--jobs N] [--all] [--json OUT] [--triage F | --no-triage]
                                           [--no-fallback] [--text FILE --as REL.c] [--rev REV] [--defs-cache F] [--rows-of JSON]
  python3 tools/portable/castpast_audit.py --selftest

M-174: `fn_1_49410` (font_regional.c) took the font state defaults through `struct fn_1_49410_lbl_1_rodata_FD0` (0x124 bytes) laid over `extern u8 lbl_1_rodata_FD0[]`.
Retail reads FD0 + 0xF0..0x120 and finds the objects 10C0, 10D4 and 10E0 there (PAL's FD0 is 0xF0 bytes); the host defines them apart, so the colour
{0,0,0x7A,0x44} (the next object's 1000.0f) came out where the USA build draws white. `palextent_audit.py` compares a host SIZE with the retail extent and sees the
host definition (0xF0) equal to PAL's object: the read past it was nobody's row.

What it reads (the host arms of every PAL compile file: docs/pal_ownership_GFZP01.json `files` plus the arm files, `palextent_audit.host_text`, comments blanked) for
each name that a PAL compile file or a USA fallback member DEFINES on the host (`palextent_audit.host_definitions` / `pick_definition`: the size nm gives it):
  cast    `(T *)NAME`, `(T *)&NAME`, `(*(T *)&NAME)`, with sizeof(T) measured by the port's compiler (a probe table appended to the file, `palextent_audit.probe_sizes`).
          The members the view is used for are followed: `(*(T *)&NAME).m`, `((T *)NAME)->m` and a local pointer bound to the view (`q = &(*(T *)&NAME); q->m`):
          when every use of the pointer names a member, the end is the furthest `offsetof(T, m) + sizeof(m)`, else (the pointer is passed on, dereferenced, or
          not used) sizeof(T). M-174 is the local-pointer form.
  offset  `NAME__fzgx_offset_HEX`, `NAME__fzgx_owner + k`, `(u8 *)NAME + k`, `((u8 *)NAME) + k` with a constant k (end = k + 1), except at the offsets where the host
          defines a separate `NAME__fzgx_offset_HEX` object (`palextent_audit.piece_index`).
  index   `NAME[k]` with a constant k: end = (k + 1) * sizeof(NAME[0]).
A row is a (file, function, name, kind) whose furthest end is above the host object (the pieces of the retail object that the host cuts apart count as host: `palextent_audit`'s
`eff`). Rank (high first, because a retail read of the neighbour does not make the host's link put the same neighbour there):
  high   the host definition is a PAL definition (a file of docs/pal_ownership `files`) or a USA fallback member: the PAL link keeps it as an object of its own, and what lies
         past its end is whatever the host linker placed there (M-174: FD0 f32[60], 0xF0 bytes, read to 0x124)
  med    the host definition is an `arm` file (a USA unit compiled with PAL's defines): its neighbours are the USA unit's own objects, laid out by one compile, not by the PAL data
  low    the read stays within PAL's retail object (end <= retail extent): the host object is smaller than retail (palextent_audit's host-smaller row, the user side of it) and
         the retail neighbours are not read
`retail` in a row is the end against PAL's extent (`palextent_audit.retail_extent`): `past-retail` when the retail code reads the same neighbour (it does in M-174: the
fix is not "retail is smaller", it is "the host objects are not adjacent").
A row is OPEN until `castpast_known.json` `triage` holds an entry with its `file`, `fn` (the function), `key` (`NAME|KIND`) and `verdict` harmless / fixed / held and `why` (the
arithmetic: what is read, up to which offset, against which size, and why the bytes past the object are not used or are the same on retail). Exit 1 when an open high
or med row is shown, 0 otherwise (low rows and triaged ones print with --all).

--text FILE --as REL.c scans FILE as if it were src/REL.c (a pre-fix text from `git show REV:path`); --rev REV reads the TEXT of every PAL compile file from that
git revision (`git show REV:src/FILE`); the host definitions (sizes), the ownership table and the headers are the live tree's, so it is meant for a revision whose
data units are the live ones (round 20: `--rev 85cdaeea --module main_rel --only rel/main_rel/font_regional.c --no-triage` gives the M-174 row in 7 s, exit 1). A whole-tree run (host compiles cached by linkcheck.py's cache, one probe compile per file with hits) takes minutes.
`--selftest`: inline cases for every kind and rank, and the pre-fix text of font_regional.c (`git show 85cdaeea:src/rel/main_rel/font_regional.c`): a high row at `fn_1_49410`
/ `lbl_1_rodata_FD0` (cast, local-pointer form), none on the current text. Exit 1 when a case fails.
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
if __name__ == "__main__":
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__])

import palextent_audit as pa  # noqa: E402

ROOT = HERE.parents[1]
KNOWN = HERE / "castpast_known.json"
TOOL_VERSION = 1
NUM = pa.NUM
SIZE1 = {"void", "u8", "s8", "char", "unsigned char", "signed char", "const u8", "const char", "const void", "const s8", "const unsigned char"}
RANKS = ("high", "med", "low")


# --- text -------------------------------------------------------------------------------------------------------------------------------------------------

def blank_comments(text):
    """the text with every comment replaced by spaces (newlines kept: line numbers stay)"""
    def blank(m):
        return re.sub(r"[^\n]", " ", m[0])
    return re.sub(r"/\*.*?\*/|//[^\n]*", blank, text, flags=re.S)


def preprocess(text, flags, tmp):
    """(expanded text, [source line of each expanded line]) of the host preprocessing of `text` (the port's flags: macros expanded, the arms the host does not take gone, headers
    dropped): the uses are scanned as the host compiler sees them, so a view that a macro replaces by a member name (TITLE_POOL(p, m)) is not a view"""
    src = Path(tmp) / "pp_in.c"
    src.write_text(text)
    r = subprocess.run("%sgcc -E %s %s" % (DEVKIT, flags, src), shell=True, cwd=ROOT, capture_output=True, text=True, errors="replace")
    if r.returncode != 0:
        return None, None
    out, lines, cur, ln = [], [], False, 0
    for raw in r.stdout.split("\n"):
        m = LINEMARK.match(raw)
        if m:
            cur, ln = m[2].endswith("pp_in.c"), int(m[1])
            continue
        if cur:
            out.append(raw)
            lines.append(ln)
        ln += 1
    return "\n".join(out), lines


DEVKIT = pa.DEVKIT
LINEMARK = re.compile(r'^# (\d+) "([^"]*)"')


UNEVALUATED = re.compile(r"\b(?:__typeof__|__typeof|typeof|sizeof|__alignof__|_Alignof|__builtin_offsetof)\s*\(")


def blank_unevaluated(text):
    """`__typeof__(...)`, `sizeof(...)` and the like with their operand blanked (newlines kept): nothing in them is evaluated, so a pointer named there reads no byte
    (FZGX_RUN_ADDR(access, real) types the access and uses the address of the real object)"""
    out, i = [], 0
    for m in UNEVALUATED.finditer(text):
        if m.start() < i:
            continue
        depth, j = 1, m.end()
        while j < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[j], 0)
            j += 1
        out.append(text[i:m.end()])
        out.append(re.sub(r"[^\n]", " ", text[m.end():j - 1]))
        out.append(")")
        i = j
    out.append(text[i:])
    return "".join(out)


def line_of(text, pos, linemap=None):
    n = text.count("\n", 0, pos)
    return linemap[n] if linemap and n < len(linemap) else n + 1


class Functions:
    """function spans of a text: a function starts at a column-0 line that holds `name(` and no `;` (or is one line, `name(...) { ... }`) and ends at the next column-0 `}`"""
    HEAD = re.compile(r"^(?!#|}|/\*|\s)[^;=\n]*?\b(\w+)\s*\([^;]*$")
    SINGLE = re.compile(r"^(?!#|\s)[^;=\n]*?\b(\w+)\s*\([^;{]*\)\s*\{.*\}\s*$")
    NOT_FN = ("if", "while", "for", "switch", "sizeof", "defined", "__declspec", "__attribute__")

    def __init__(self, text):
        self.spans = []
        self.lines = text.split("\n")
        self.starts, pos = [], 0
        for ln in self.lines:
            self.starts.append(pos)
            pos += len(ln) + 1
        start = None
        for i, ln in enumerate(self.lines):
            if start is None:
                m = self.SINGLE.match(ln)
                if m and m[1] not in self.NOT_FN:
                    self.spans.append((i + 1, i + 1, m[1]))
                    continue
                m = self.HEAD.match(ln)
                if m and m[1] not in self.NOT_FN:
                    start = (i, m[1])
            if start is not None and ln.startswith("}"):
                self.spans.append((start[0] + 1, i + 1, start[1]))
                start = None

    def at(self, line):
        for a, b, n in self.spans:
            if a <= line <= b:
                return n, a, b
        return "<file scope>", 1, len(self.lines)

    def end_pos(self, line):
        return self.starts[line] if line < len(self.starts) else sum(len(x) + 1 for x in self.lines)


# --- hits ---------------------------------------------------------------------------------------------------------------------------------------------------

CAST = re.compile(r"\(\s*((?:(?:const|struct|union|enum)\s+)*[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*?)\s*\*\s*\)\s*(&?)\s*([A-Za-z_]\w*)\b(?!\s*(?:\[|->|\.))")
OFF_PATS = [
    (re.compile(r"(?<![\w])([A-Za-z_]\w*?)__fzgx_offset_([0-9A-Fa-f]+)\b"), lambda m: int(m[2], 16), "__fzgx_offset", 1, None),
    (re.compile(r"(?<![\w])([A-Za-z_]\w*)__fzgx_owner\s*\+\s*%s" % NUM), lambda m: int(m[2], 0), "__fzgx_owner +", 1, None),
    (re.compile(r"\(\s*(?:u8|char|s8|void)\s*\*\s*\)\s*(&?)\s*([A-Za-z_]\w*)\s*\+\s*%s" % NUM), lambda m: int(m[3], 0), "(u8 *)x + off", 2, 1),
    (re.compile(r"\(\s*\(\s*(?:u8|char|s8)\s*\*\s*\)\s*(&?)\s*([A-Za-z_]\w*)\s*\)\s*\+\s*%s" % NUM), lambda m: int(m[3], 0), "((u8 *)x) + off", 2, 1),
]
INDEX = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*\[\s*%s\s*\]" % NUM)
MEMBER_AFTER = re.compile(r"^[\s)]*(?:->|\.)\s*([A-Za-z_]\w*)")
BIND_BEFORE = re.compile(r"(\w+)\s*=\s*[&*()\s]*$")
STMT_SPLIT = re.compile(r"[;{}]")


def scan_text(file, text, names, version="GFZP01", flags=None):
    """[hit] of one file: dict(kind, name, line, fn, expr, ...) for every cast / offset / constant index of a name in `names`; the sizes are filled by `measure`.
    With `flags` the text is preprocessed for the host (`preprocess`), else the host arms are picked by `palextent_audit.host_text` and macros stay unexpanded."""
    linemap = None
    if flags:
        with tempfile.TemporaryDirectory() as tmp:
            ht, linemap = preprocess(text, flags, tmp)
        if ht is None:
            return None
    else:
        ht = blank_comments(pa.host_text(text, version))
    ht = blank_unevaluated(ht)
    present = names & set(re.findall(r"[A-Za-z_]\w*", ht))
    owner_present = {n for n in names if (n + "__fzgx_") in ht}
    if not present and not owner_present:
        return []
    fns = Functions(ht)
    hits = []
    # a name the file itself defines `static` is another object than the global of the same name that the host link keeps (SIBios.c: `static SIPacket Packet[4]`)
    local = {n for n in present if re.search(r"(?<![\w])static\b[^;{}()]*(?<![\w.>])%s\s*(?:\[|;|=|,)" % re.escape(n), ht)}
    present = present - local
    owner_present = owner_present - local

    def pos_lines(pos):
        e = ht.count("\n", 0, pos) + 1
        return e, (linemap[e - 1] if linemap and e - 1 < len(linemap) else e)

    for m in CAST.finditer(ht):
        name, typ, amp = m[3], re.sub(r"\s+", " ", m[1]).strip(), bool(m[2])
        if name not in present or typ in SIZE1 or typ in ("return", "sizeof", "if", "while"):
            continue
        eline, line = pos_lines(m.start())
        fn, a, b = fns.at(eline)
        after = ht[m.end():m.end() + 80]
        before = ht[max(0, m.start() - 160):m.start()]
        before = STMT_SPLIT.split(before)[-1]
        member = MEMBER_AFTER.match(after)
        bind = BIND_BEFORE.search(re.sub(r"\(\s*[A-Za-z_][\w\s]*?\*+\s*\)", "", before))    # the outer casts of `p = &(*(T *)&(*(U *)&x))` do not hide the binding
        h = {"kind": "cast", "amp": amp, "name": name, "type": typ, "line": line, "fn": fn, "expr": re.sub(r"\s+", " ", m[0]).strip(), "members": [], "whole": False}
        if member:
            h["members"].append(member[1])
        elif bind:
            var = bind[1]
            body = ht[m.start() - len(before):fns.end_pos(b)] if fn != "<file scope>" else after
            uses = list(re.finditer(r"(?<![\w.>])%s\b" % re.escape(var), body))
            bare = 0
            for u in uses[1:]:                     # the first is the binding itself
                if re.search(r"\(\s*void\s*\)\s*$", body[:u.start()]) and re.match(r"\s*;", body[u.end():u.end() + 4]):
                    uses = [x for x in uses if x is not u]      # `(void) p;` reads nothing
                    continue
                mm = re.match(r"\s*->\s*([A-Za-z_]\w*)", body[u.end():u.end() + 60])
                if mm:
                    h["members"].append(mm[1])
                else:
                    bare += 1
            h["whole"] = bare > 0 or not h["members"]
            h["unused"] = len(uses) <= 1 and bare == 0      # bound and never used (a macro replaced every use by a member name): nothing is read through it
            h["var"] = var
        elif re.search(r"&\s*\(\s*\*\s*$", before):
            continue          # `&(*(T *)&x)` is the address of x again: the bytes are read through whatever the address is then used for
        else:
            h["whole"] = True
        hits.append(h)
    for rx, val, how, ng, ag in OFF_PATS:
        for m in rx.finditer(ht):
            name = m[ng]
            if name not in present and name not in owner_present:
                continue
            eline, line = pos_lines(m.start())
            if how == "__fzgx_offset" and m[0] in names:
                continue      # the host defines an object of exactly this name (a piece of the retail object): the name is not a view
            h = {"kind": "offset", "amp": True if ag is None else bool(m[ag]), "name": name, "line": line, "fn": fns.at(eline)[0],
                 "expr": re.sub(r"\s+", " ", m[0]).strip(), "off": val(m), "how": how}
            fn, a, b = fns.at(eline)
            before = STMT_SPLIT.split(ht[max(0, m.start() - 160):m.start()])[-1]
            bind = BIND_BEFORE.search(re.sub(r"\(\s*[A-Za-z_][\w\s]*?\*+\s*\)", "", before))
            if bind and fn != "<file scope>":
                # `p = (u8 *)&x + K;`: the address of x + K; what is read is what p is used for (`(void) p`, FZGX_RUN(p[..], real) and sizeof are not reads;
                # `p[const]` is a read at K + const)
                tail = ht[m.end():fns.end_pos(b)]
                var, ends, other = bind[1], [], 0
                for u in re.finditer(r"(?<![\w.>])%s\b" % re.escape(var), tail):
                    if re.search(r"\(\s*void\s*\)\s*\(?\s*$", tail[:u.start()]):
                        continue
                    ci = re.match(r"\s*\)?\s*\[\s*(-?0x[0-9A-Fa-f]+|-?\d+)\s*\]", tail[u.end():u.end() + 24])
                    if ci:
                        ends.append(h["off"] + int(ci[1], 0) + 1)
                    else:
                        other += 1
                if other == 0:
                    if not ends:
                        continue
                    h["off_end"], h["how"] = max(ends), h["how"] + " (bound pointer, constant indexes only)"
            hits.append(h)
    for m in INDEX.finditer(ht):
        name = m[1]
        if name not in present:
            continue
        head = ht[ht.rfind("\n", 0, m.start()) + 1:m.start()].rstrip()
        stmt = STMT_SPLIT.split(ht[max(0, m.start() - 400):m.start()])[-1]
        if re.match(r"\s*(?:extern|static)\b", stmt):
            continue      # a later declarator of `extern u8 a[4], b[8];`
        if re.search(r"[\w*]$", head) and not re.search(r"\b(?:return|else|case|sizeof|do)$", head):
            continue      # `extern f32 arr[4];`, `__declspec(...) const u8 arr[52] = {...}`: a declaration or definition (a type before the name), not a use
        eline, line = pos_lines(m.start())
        k = int(m[2], 0)
        hits.append({"kind": "index", "amp": False, "name": name, "line": line, "fn": fns.at(eline)[0], "expr": re.sub(r"\s+", " ", m[0]).strip(), "k": k})
    return hits


def measure(file, text, hits, flags, version, srcdir, tmp):
    """fill `end` of every hit: sizeof(T) / member ends / element size, measured as the file's own text compiles for the host (one probe table per file)"""
    views, slot = [], {}

    def want(key, off, typ):
        if key not in slot:
            slot[key] = len(views)
            views.append(("m", "o", off, typ, True))
        return slot[key]
    for h in hits:
        h["_ptr"] = want(("p", h["name"]), "__builtin_types_compatible_p(__typeof__(%s), __typeof__(&%s[0]))" % (h["name"], h["name"]), "char *")
        if h["kind"] == "cast":
            h["_whole"] = want(("t", h["type"]), "0", h["type"] + " *")
            h["_mem"] = [(m, want(("m", h["type"], m), "__builtin_offsetof(%s, %s)" % (h["type"], m), "__typeof__(((%s *)0)->%s) *" % (h["type"], m))) for m in h["members"]]
        elif h["kind"] == "index":
            h["_elem"] = want(("e", h["name"]), "0", "__typeof__(%s[0]) *" % h["name"])
    res = pa.probe_sizes(views, text, flags, ROOT, tmp) if views else {}
    for h in hits:
        p = res.get(h["_ptr"])
        # NAME[0] valid and its type is not NAME's: an array (decays to its address: a view of the object); the same type: a pointer variable;
        # NAME[0] invalid: a scalar / record. `(T *)NAME` / `(u8 *)NAME + k` without `&` converts a pointer's or a scalar's VALUE (not a view of the variable);
        # with `&` it views the variable itself, whatever it is.
        h["state"] = "pointer" if p and p[0] == 1 else "array" if p else "object"
        h["pointer"] = not (h["amp"] or h["state"] == "array") and h["kind"] != "index" or (h["kind"] == "index" and h["state"] != "array")
        if h["pointer"]:
            h["end"], h["via"] = None, "value of a " + h["state"]
            continue
        if h.get("unused"):
            h["end"], h["via"] = None, "unused"
            continue
        if h["kind"] == "cast":
            whole = res.get(h["_whole"])
            h["sizeof"] = whole[1] if whole else None
            ends = []
            for m, i in h["_mem"]:
                r = res.get(i)
                if r:
                    ends.append(r[0] + r[1])
            if h["members"] and not h["whole"] and len(ends) == len(h["members"]):
                h["end"], h["via"] = max(ends), "members " + ",".join(sorted(set(h["members"])))
            else:
                h["end"], h["via"] = h["sizeof"], "sizeof(%s)" % h["type"]
        elif h["kind"] == "offset":
            h["end"], h["via"] = h.get("off_end", h["off"] + 1), h["how"]
        else:
            e = res.get(h["_elem"])
            h["end"] = (h["k"] + 1) * e[1] if e else None
            h["via"] = "(%d + 1) * sizeof(%s[0]) = %s" % (h["k"], h["name"], h["end"])
    return hits


# --- rows ---------------------------------------------------------------------------------------------------------------------------------------------------

def rank_of(role):
    return "high" if role in ("pal", "fallback") else "med"


def definition_for(name, defs, own, module):
    """the host definition the PAL link gives `name` in a file of `module`: one of the module's own, else one of the DOL (`main`: its objects are visible to every module);
    a REL name such as `lbl_3_data_0` exists once per module"""
    cands = [d for d in defs.get(name, []) if d["module"] in (module, "main")]
    if not cands:
        return None
    own_mod = [d for d in cands if d["module"] == module] or cands
    return pa.pick_definition(name, own_mod, own)[0]


def modules_of_def(defs, row):
    return next((d["module"] for d in defs.get(row["name"], []) if d["file"] == row["defined_in"]), "main")


def rows_of(hits, defs, own, pieces, table=None, dtk=None, shift=None, modules=None):
    """group the hits into rows (file, function, name, kind) and judge them against the host definition the PAL link keeps"""
    groups = collections.OrderedDict()
    for h in hits:
        if h.get("end") is None:
            continue
        groups.setdefault((h["file"], h["fn"], h["name"], h["kind"]), []).append(h)
    rows = []
    for (file, fn, name, kind), hs in groups.items():
        owner = name
        d = definition_for(owner, defs, own, (modules or {}).get(file)) if modules else pa.pick_definition(owner, defs[owner], own)[0]
        if d is None:
            continue
        cut = pieces.get(owner) or pieces.get(owner.split("__")[-1], {})
        host = d["size"]
        piece_end = max([off + pa.pick_definition(pn, defs[pn], own)[0]["size"] for off, pn in cut.items()] + [0])
        eff = max(host, piece_end)
        hs = [x for x in hs if not (x["kind"] == "offset" and x["off"] in cut) and x["end"] > eff]
        if not hs:
            continue
        top = max(hs, key=lambda x: x["end"])
        role = "arm" if d.get("arm") else d["role"]
        retail = None
        if table is not None:
            ret = pa.retail_extent(owner, d["module"], table, dtk, {"aliases": {}}, shift)
            retail = ret["size"] if ret else None
        rank = rank_of(role)
        if rank != "high" and retail is not None and top["end"] <= retail:
            rank = "low"       # the host arm object is smaller than retail's: palextent's host-smaller row, the retail neighbours are not read
        rows.append({"file": file, "fn": fn, "name": name, "kind": kind, "key": "%s|%s" % (name, kind), "rank": rank, "role": role, "host": host, "host_pieces_end": piece_end or None,
                     "end": top["end"], "line": top["line"], "expr": top["expr"], "via": top["via"], "retail": retail,
                     "past_retail": (retail is not None and top["end"] > retail), "defined_in": d["file"], "n": len(hs)})
    return rows


class Retail:
    """PAL's symbols.txt by address: which named retail objects lie in [address of NAME, address + end)"""

    def __init__(self, version):
        self.by_sec = collections.defaultdict(list)
        self.by_name = {}
        base = ROOT / "config" / version
        for f in [base / "symbols.txt"] + sorted(base.glob("*/symbols.txt")):
            module = "main" if f.parent == base else f.parent.name
            if not f.exists():
                continue
            for line in f.read_text().splitlines():
                m = pa.LINE.match(line)
                if m:
                    self.by_sec[(module, m["sec"])].append((int(m["addr"], 16), m["name"]))
                    self.by_name.setdefault((module, m["name"]), (m["sec"], int(m["addr"], 16)))
        for v in self.by_sec.values():
            v.sort()

    def spans(self, module, name, end):
        """(names of the PAL objects whose address is in [name's, name's + end)), None when PAL's symbols do not list the name"""
        e = self.by_name.get((module, name)) or self.by_name.get(("main", name))
        if e is None:
            return None
        sec, addr = e
        mod = module if (module, name) in self.by_name else "main"
        return [n for a, n in self.by_sec[(mod, sec)] if addr <= a < addr + end]


def load_known():
    k = json.loads(KNOWN.read_text()) if KNOWN.exists() else {}
    k.setdefault("triage", [])
    return k


def triage_of(known, row):
    for t in known["triage"]:
        if t["file"] == row["file"] and t["fn"] == row["fn"] and t["key"] in (row["key"], row["name"] + "|" + row["kind"]):
            return t
    return None


def flags_of(version):
    return subprocess.run([sys.executable, str(HERE / "portflags.py"), "--shell", "--version", version], capture_output=True, text=True, check=True).stdout.strip()


def scan_files(files, texts, names, version, flags, jobs):
    """hits of every (file, text): scan, then one probe compile per file with hits"""
    import concurrent.futures

    def one(item):
        f, text = item
        srcdir = (ROOT / "src" / f).parent
        fl = "%s -I include -I src -I build/%s/include -I %s" % (flags, version, srcdir)
        hs = scan_text(f, text, names, version, fl)
        if hs is None:
            return f, None
        for h in hs:
            h["file"] = f
        if not hs:
            return f, []
        with tempfile.TemporaryDirectory() as tmp:
            measure(f, text, hs, fl, version, srcdir, tmp)
        return f, hs
    out, failed = [], []
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for f, hs in ex.map(one, [(f, texts[f]) for f in files]):
            if hs is None:
                failed.append(f)
            else:
                out += hs
    return out, failed


def tree_texts(files, rev):
    out = {}
    for f in files:
        if rev:
            r = subprocess.run(["git", "-C", str(ROOT), "show", "%s:src/%s" % (rev, f)], capture_output=True, text=True, errors="replace")
            if r.returncode != 0:
                continue
            out[f] = r.stdout
        elif (ROOT / "src" / f).exists():
            out[f] = (ROOT / "src" / f).read_text(errors="replace")
    return out


def run(a):
    own = json.loads((ROOT / a.ownership).read_text())
    known = load_known()
    if a.defs_cache and Path(a.defs_cache).exists():
        import pickle
        defs, failed, arm = pickle.loads(Path(a.defs_cache).read_bytes())
    else:
        defs, failed, arm = pa.host_definitions(a.version, own, a.jobs, fallback=not a.no_fallback, module=a.module)
        if a.defs_cache:
            import pickle
            Path(a.defs_cache).write_bytes(pickle.dumps((defs, failed, arm)))
    pal_files = [f["file"] for f in own["files"] if f["kind"] != "asm" and (ROOT / "src" / f["file"]).exists() and (not a.module or f["module"] == a.module)] + [f["file"] for f in arm]
    pal_files = [f for f in pal_files if not a.only or a.only in f]
    if a.rows_of:
        keep = {r["file"] for r in json.loads(Path(a.rows_of).read_text())["rows"]}
        pal_files = [f for f in pal_files if f in keep]
    texts = tree_texts(pal_files, a.rev)
    if a.text:
        texts[a.as_file] = Path(a.text).read_text(errors="replace")
        if a.as_file not in pal_files:
            pal_files.append(a.as_file)
    names = set(defs)
    flags = flags_of(a.version)
    hits, pp_failed = scan_files(pal_files, texts, names, a.version, flags, a.jobs)
    failed = failed + ["pp:" + f for f in pp_failed]
    pieces = pa.piece_index(defs)
    table, dtk, shift = pa.PalTable(a.version), None, None
    pb = a.pal_build or (str(pa.find_pal_build(ROOT, a.version)) if pa.find_pal_build(ROOT, a.version) else None)
    if pb:
        dtk = pa.DtkObjects(pb)
        shift = pa.Shift()
    modules = {f["file"]: f["module"] for f in own["files"]}
    modules.update({f["file"]: f["module"] for f in arm})
    rows = rows_of(hits, defs, own, pieces, table, dtk, shift, modules)
    retail = Retail(a.version)
    for r in rows:
        sp = retail.spans(modules_of_def(defs, r), r["name"], r["end"])
        r["spans"] = None if sp is None else len(sp)
        r["span_names"] = None if sp is None else sp[:12]
    for r in rows:
        r["triage"] = triage_of(known, r)
    return rows, hits, failed, len(pal_files), len(names)


def report(a, rows, nfiles, nnames, failed):
    counts = collections.Counter((r["rank"], "triaged" if r["triage"] else "open") for r in rows)
    print("castpast_audit: %d PAL compile files, %d host data names, %d rows (%s)" % (nfiles, nnames, len(rows),
          ", ".join("%s %d open + %d triaged" % (k, counts[(k, "open")], counts[(k, "triaged")]) for k in RANKS)))
    for f in failed:
        print("  does not compile: %s" % f)
    shown = 0
    for r in sorted(rows, key=lambda r: (RANKS.index(r["rank"]), r["file"], r["line"])):
        if r["triage"] and not a.all:
            continue
        if r["rank"] == "low" and not a.all:
            continue
        shown += 1
        print("%-4s %s:%d %s %s (%s): reads to +0x%X of host 0x%X%s%s [%s; %s%s]%s" % (
            r["rank"], r["file"], r["line"], r["fn"], r["name"], r["kind"], r["end"], r["host"],
            "" if r["retail"] is None else " (retail 0x%X%s)" % (r["retail"], ", past retail too" if r["past_retail"] else ""),
            "" if not r["host_pieces_end"] else " pieces to 0x%X" % r["host_pieces_end"], r["role"], r["via"], ", %d use(s), spans %s PAL object(s)" % (r["n"], r.get("spans")),
            "" if not r["triage"] else " TRIAGED %s" % r["triage"]["verdict"]))
    gate = [r for r in rows if r["rank"] in ("high", "med") and r["triage"] is None]
    print("castpast_audit: %d open high/med row(s)" % len(gate))
    return gate


# --- selftest ---------------------------------------------------------------------------------------------------------------------------------------------

def selftest():
    fails = 0

    def check(label, ok, detail=""):
        nonlocal fails
        print("%s %s%s" % ("ok  " if ok else "FAIL", label, "" if ok else "\n       " + str(detail)))
        fails += 0 if ok else 1

    flags = "-std=gnu11 -nostdinc -ffreestanding -w"
    synth = r"""
typedef unsigned char u8; typedef unsigned int u32; typedef float f32;
struct Wide { u8 pad[0x20]; u32 a; u32 b; };
extern u8 tiny[];
extern u8 small[];
extern u8 tbl[];
extern f32 arr[4];
extern u8 pieced[];
extern u8 fb[];
extern u8 armobj[];
extern u8 *ptrvar;
extern u32 addrvar;
extern u8 mac[];
extern u8 named[];
extern u8 nest[];
static u8 localobj[4];
#define POOL(p, m) (mac_member_##m)
extern u32 mac_member_a;
extern u8 named__fzgx_offset_20[];
extern u8 named__fzgx_offset_40[];
void take(void *);
void f_view(void) { struct Wide *q = &(*(struct Wide *)&tiny); q->pad[0] = 1; q->a = 2; }
void f_inside(void) { struct Wide *q = &(*(struct Wide *)&small); q->pad[0] = 1; q->a = 2; }
void f_direct(void) { (*(struct Wide *)&tiny).b = 3; (*(struct Wide *)&small).b = 3; }
void f_pass(void) { struct Wide *q = (struct Wide *)tbl; take(q); }
void f_pass_bad(void) { struct Wide *q = (struct Wide *)tiny; take(q); }
void f_pass_ok(void) { struct Wide *q = (struct Wide *)small; take(q); }
void f_off(void) { take((u8 *)tbl + 0x30); take((u8 *)tbl + 0x4); }
void f_idx(void) { f32 x = arr[3]; f32 y = arr[5]; }
void f_piece(void) { take((u8 *)pieced + 0x10); take((u8 *)pieced + 0x20); }
void f_fb(void) { take((u8 *)fb + 0x100); }
void f_arm(void) { take((u8 *)armobj + 0x100); }
void f_macro(void) { struct Wide *w = (struct Wide *)mac; u32 x = POOL(w, a); }
void f_named(void) { take(&named__fzgx_offset_20); take((u8 *)&named__fzgx_offset_40); }
void f_nested(void) { struct Wide *q = &(*(struct Wide *)&(*((struct Wide *)&nest))); }
void f_nested_used(void) { struct Wide *q = &(*(struct Wide *)&(*((struct Wide *)&nest))); q->b = 1; }
void f_typeof(void) { struct Wide *q = &(*(struct Wide *)&tiny); u32 x = (__typeof__(q->b))small[1] + sizeof(q->a); }
void f_void(void) { struct Wide *q = &(*(struct Wide *)&tiny); (void) q; }
void f_addr(void) { u32 v = (u32)&(*(struct Wide *)&tiny); take((void *)&(*(struct Wide *)&tiny)); }
void f_offbound(void) { u8 *t = (u8 *)&small + 0x1100; (void)(t); u8 *u = (u8 *)&small + 0x1100; u8 *w = (u8 *)&small + 0x20; u8 c = w[0x8]; u8 *x = (u8 *)&small + 0x1100; take(x); }
extern u8 da[4], db[8];
void f_static(void) { struct Wide *w = (struct Wide *)localobj; take(w); }
void f_val(void) { struct Wide *w = (struct Wide *)addrvar; struct Wide *v = &(*(struct Wide *)&ptrvar); take(w); take(v); }
void f_ptr(void) { take((u8 *)ptrvar + 0x300); struct Wide *w = (struct Wide *)ptrvar; take(w); }
void f_inactive(void) {
#ifdef __MWERKS__
    take((u8 *)tbl + 0x1000);
#endif
}
"""
    sizes = {"tiny": ("pal", 0x20, False), "small": ("pal", 0x30, False), "tbl": ("pal", 0x28, False), "arr": ("pal", 0x10, False), "pieced": ("pal", 0x10, False),
             "fb": ("fallback", 0x20, False), "armobj": ("pal", 0x20, True), "ptrvar": ("pal", 8, False), "mac": ("pal", 4, False), "named": ("pal", 0x10, False), "da": ("pal", 4, False), "db": ("pal", 8, False), "nest": ("pal", 4, False), "localobj": ("pal", 4, False), "addrvar": ("pal", 4, False)}
    defs = {n: [{"file": "synthetic_def.c", "module": "m", "role": r, "size": z, "idx": i, **({"arm": True} if arm else {})}] for i, (n, (r, z, arm)) in enumerate(sizes.items())}
    defs["named__fzgx_offset_20"] = [{"file": "synthetic_def.c", "module": "m", "role": "pal", "size": 8, "idx": 98}]
    defs["pieced__fzgx_offset_20"] = [{"file": "synthetic_def.c", "module": "m", "role": "pal", "size": 8, "idx": 99}]
    own = {"defs": {}, "owners": {}, "files": []}
    hits = scan_text("synthetic.c", synth, set(defs), "GFZP01", flags)
    for h in hits:
        h["file"] = "synthetic.c"
    with tempfile.TemporaryDirectory() as tmp:
        measure("synthetic.c", synth, hits, flags, "GFZP01", Path(tmp), tmp)
    rows = rows_of(hits, defs, own, pa.piece_index(defs))
    got = {(r["fn"], r["name"], r["kind"]): r for r in rows}
    r = got.get(("f_view", "tiny", "cast"))
    check("the local-pointer view (M-174's form) over a 0x20-byte object, members pad / a: end 0x24 > 0x20 is a high cast row", r is not None and r["rank"] == "high" and r["end"] == 0x24 and r["via"].startswith("members"), r)
    check("the same view over a 0x30-byte object touches 0x24 only: no row", ("f_inside", "small", "cast") not in got)
    r = got.get(("f_direct", "tiny", "cast"))
    check("a direct `(*(S *)&x).b` view ends at offsetof(b) + 4 = 0x28 > 0x20: high; the one over the 0x30 object is no row", r is not None and r["end"] == 0x28 and ("f_direct", "small", "cast") not in got, r)
    r = got.get(("f_pass_bad", "tiny", "cast"))
    check("a view passed on is the whole struct: sizeof 0x28 over a 0x20 object is a high row, over a 0x28 / 0x30 object no row",
          r is not None and r["end"] == 0x28 and ("f_pass", "tbl", "cast") not in got and ("f_pass_ok", "small", "cast") not in got, r)
    r = got.get(("f_off", "tbl", "offset"))
    check("a constant offset past the object is a high row (0x30 + 1), +4 is inside", r is not None and r["rank"] == "high" and r["end"] == 0x31, r)
    r = got.get(("f_idx", "arr", "index"))
    check("a constant index at N (arr[5] of a 0x10-byte f32 object: 24 bytes) is a high row, arr[3] is not", r is not None and r["end"] == 24 and r["rank"] == "high", r)
    r = got.get(("f_piece", "pieced", "offset"))
    check("an offset where the host defines a separate __fzgx_offset object (+0x20) is no row", r is None or r["end"] != 0x21, r)
    check("... the host pieces extend the object to 0x28: +0x10 is inside it, no row at all", ("f_piece", "pieced", "offset") not in got, got.get(("f_piece", "pieced", "offset")))
    r = got.get(("f_fb", "fb", "offset"))
    check("a USA fallback member past its end is high", r is not None and r["rank"] == "high", r)
    r = got.get(("f_arm", "armobj", "offset"))
    check("an arm-file definition past its end is med", r is not None and r["rank"] == "med", r)
    pv = [h for h in hits if h["name"] == "ptrvar" and h["fn"] == "f_ptr"]
    check("a name that is a pointer variable (`extern u8 *ptr;`, `(u8 *)ptr + 0x30`, `(S *)ptr`) is read through its value: no row", len(pv) == 2 and all(h["pointer"] and h.get("end") is None for h in pv)
          and not any(h["pointer"] for h in hits if h["name"] != "ptrvar" and h["fn"] != "f_val"), [(h["fn"], h["expr"], h.get("end")) for h in pv])
    check("a pointer bound to a view whose every use a macro replaced by a member name (TITLE_POOL(p, m)) reads nothing: no row (the host preprocessing is scanned)", ("f_macro", "mac", "cast") not in got and any(h["fn"] == "f_macro" for h in hits))
    check("a `NAME__fzgx_offset_HEX` that the host defines as an object is that object, not a view of NAME (+0x20 here); one it does not define is a view past it (+0x40)",
          ("f_named", "named", "offset") in got and got[("f_named", "named", "offset")]["end"] == 0x41, got.get(("f_named", "named", "offset")))
    check("a pointer bound through nested casts (`p = &(*(T *)&(*(U *)&x))`): unused, no row; used for one member, a row to offsetof + size",
          ("f_nested", "nest", "cast") not in got and got.get(("f_nested_used", "nest", "cast"), {}).get("end") == 0x28, got.get(("f_nested_used", "nest", "cast")))
    check("a pointer named only inside __typeof__ / sizeof (FZGX_RUN_ADDR(p->m, real)) reads nothing: no row", ("f_typeof", "tiny", "cast") not in got and any(h["fn"] == "f_typeof" for h in hits))
    check("`(void) p;` and `&(*(T *)&x)` (the address of x again) read nothing: no row", ("f_void", "tiny", "cast") not in got and ("f_addr", "tiny", "cast") not in got and any(h["fn"] == "f_void" for h in hits))
    r = got.get(("f_offbound", "small", "offset"))
    check("`p = (u8 *)&x + K` with p used only as (void)(p) or never: no row; with p[const] the read is K + const + 1 (0x29 inside 0x30: no row); p passed on keeps the row (0x1101)",
          r is not None and r["end"] == 0x1101, r)
    check("a later declarator of `extern u8 a[4], b[8];` is not an index use", not any(h["name"] in ("da", "db") for h in hits))
    check("a name the file defines `static` is another object than the global of that name (SIBios.c `static SIPacket Packet[4]`): no row", not any(h["name"] == "localobj" for h in hits))
    check("`(S *)addr` of a u32 variable converts its value (no row); `&(*(S *)&ptr)` views the 8-byte pointer cell (a row: sizeof 0x28 > 8)",
          ("f_val", "addrvar", "cast") not in got and got.get(("f_val", "ptrvar", "cast"), {}).get("end") == 0x28, got.get(("f_val", "ptrvar", "cast")))
    check("text the host does not compile (`#ifdef __MWERKS__`) is not read", not any("0x1000" in h["expr"] for h in hits))

    # the M-174 text: pre-fix font_regional.c, the PAL data file's own host definition
    pre = subprocess.run(["git", "-C", str(ROOT), "show", "85cdaeea:src/rel/main_rel/font_regional.c"], capture_output=True, text=True)
    data = "rel/main_rel/data/regional/lbl_1_rodata_F88_palonly.c"
    if pre.returncode != 0 or not (ROOT / "src" / data).exists():
        check("M-174 pre-fix text of font_regional.c (git show 85cdaeea) and the PAL data file are readable", False, pre.stderr.strip()[:200])
    else:
        import linkcheck as lc
        port = lc.port_dir(None)
        fl = lc.game_flags(port, "GFZP01", lc.ROOT)
        res, _ = lc.run_jobs([dict(cwd=str(lc.ROOT), src="src/" + data, flags=fl, key_path=data, tag="GFZP01", gcc_id=lc.gcc_identity())], 1, "selftest")
        sz = {n: z for n, t, z in res[data]["defs"] if t in pa.DATA_TYPES}
        names = {n for n in sz if n.startswith("lbl_1_rodata_")}
        defs = {n: [{"file": data, "module": "main_rel", "role": "pal", "size": sz[n], "idx": 3622}] for n in names}
        check("the PAL data file defines lbl_1_rodata_FD0 at 0xF0 bytes (the host object the fix keeps)", sz.get("lbl_1_rodata_FD0") == 0xF0, sz.get("lbl_1_rodata_FD0"))
        flags_p = flags_of("GFZP01")
        for label, text, want in (("pre-fix", pre.stdout, True), ("current", (ROOT / "src/rel/main_rel/font_regional.c").read_text(), False)):
            fl = "%s -I include -I src -I build/GFZP01/include -I %s" % (flags_p, ROOT / "src/rel/main_rel")
            hs = scan_text("rel/main_rel/font_regional.c", text, set(defs), "GFZP01", fl)
            for h in hs:
                h["file"] = "rel/main_rel/font_regional.c"
            with tempfile.TemporaryDirectory() as tmp:
                fl = "%s -I include -I src -I build/GFZP01/include -I %s" % (flags_p, ROOT / "src/rel/main_rel")
                measure("rel/main_rel/font_regional.c", text, hs, fl, "GFZP01", ROOT / "src/rel/main_rel", tmp)
            rows = rows_of(hs, defs, own, {})
            hit = [r for r in rows if r["fn"] == "fn_1_49410" and r["name"] == "lbl_1_rodata_FD0" and r["rank"] == "high"]
            check("%s font_regional.c: %s" % (label, "a high row at fn_1_49410 / lbl_1_rodata_FD0 (members to 0x124, host 0xF0)" if want else "no row for fn_1_49410 / lbl_1_rodata_FD0"),
                  bool(hit) == want and (not want or hit[0]["end"] == 0x124), [(r["fn"], r["name"], r["end"], r["via"]) for r in rows])
    print("castpast_audit selftest: %s" % ("FAIL (%d)" % fails if fails else "ok"))
    return 1 if fails else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--module")
    ap.add_argument("--only")
    ap.add_argument("--json")
    ap.add_argument("--pal-build")
    ap.add_argument("--ownership", default="docs/pal_ownership_GFZP01.json")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument("--all", action="store_true", help="print the low rows and the triaged ones")
    ap.add_argument("--no-fallback", action="store_true")
    ap.add_argument("--no-triage", action="store_true", help="ignore castpast_known.json (every row is open)")
    ap.add_argument("--text", help="scan this file as src/REL.c (needs --as)")
    ap.add_argument("--as", dest="as_file")
    ap.add_argument("--rev", help="read the PAL compile files from this git revision")
    ap.add_argument("--defs-cache", help="development aid: pickle of the host definitions (read when it exists, written otherwise; stale after any source change)")
    ap.add_argument("--rows-of", help="development aid: scan only the files that have a row in this --json output (a rerun after a tool change that only removes rows)")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if bool(a.text) != bool(a.as_file):
        ap.error("--text and --as go together")
    if a.no_triage:
        global KNOWN
        KNOWN = Path("/nonexistent")
    rows, hits, failed, nfiles, nnames = run(a)
    gate = report(a, rows, nfiles, nnames, failed)
    if a.json:
        Path(a.json).write_text(json.dumps({"tool_version": TOOL_VERSION, "version": a.version, "files": nfiles, "names": nnames, "rows": rows, "failed": failed}, indent=1, default=str))
    return 1 if gate else 0


if __name__ == "__main__":
    sys.exit(main())
