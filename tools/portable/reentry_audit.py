#!/usr/bin/env python3
"""REL re-entry: module state that retail gets fresh at every entry and the host keeps (r600; request: pilotpoint `pp_fade`, `pp_reward`, `lbl_14_bss_18`).

Retail reads every module but main_rel from the disc and links it again at EACH entry: `fn_1_A96FC` (the mode table's load half, `fn_1_A5AA0`)
reads `fze.<name>.rel` into a fresh heap block, `OSLink` relocates it (bss zeroed), `_prolog` runs; the exit half (`fn_1_A97BC`/`fn_1_A5C98`) calls
`_epilog`, `OSUnlink` and frees the block. `movie` loads `movie_module` the same way (movie.c). The module's `.data` is therefore pristine and its
`.bss` zero at every entry. The port links every module into the executable and its `OSLink` only clears the bss BUFFER the game allocated:
the module's own `.data`/`.bss` objects keep what the previous entry left. A module that relies on the disc value of a variable it later changes
(`static f32 pp_fade = 1.0f;` faded down to 0.1 on the first run, a latch `pp_closed = 1`, a countdown `pp_timer`, a "current" index) starts the
second entry in the middle of its animation or skips a once-only step.

`staleobj_audit.py` S-first looks at the same gap but (a) never sees the disc value (the data units are not parsed, `rhs_kind` turns a float into
`other` and cuts constants to 12 characters), (b) counts any plain reload as a reset (`pp_timer = 119` under a branch is not one), (c) puts every
dispatch-table function into one bucket. This audit adds what is missing and ranks by the entry sequence:

  1. the objects of a REL module (every module but main_rel; `sample` is the boot stub, entered once) with their DISC value: the initialiser of the
     definition (the data unit or the in-TU definition: `1.0f`, `3720`, `{...}`, a symbol) and the section (config/GFZE01/<module>/symbols.txt,
     else non-zero initialiser = .data, else .bss = 0);
  2. the phases of a module's functions: P = the `_prolog` closure (direct calls inside the module), M = the closure of what `_prolog` stores in
     `lbl_1_bss_7167C` (mode init), S = scene init (what it stores in `lbl_1_bss_71684` + the `init` field of a dispatch-table row
     `{"name", init, main, exit}`), X = exit (`_epilog` closure, `lbl_1_bss_7168C`, the `exit` field), U = everything else (the per-frame update:
     `lbl_1_bss_71680`, `lbl_1_bss_71688`, the `main` field and what they call);
  3. literal right-hand sides normalised (`1.0f`, `0.06f`, `-1`, enum values), so a write is compared with the disc value.

An object is a row when the module (or another file) writes it (`=`, `++`, `+=`, `&obj` handed to a callee) and some function reads it. It is CLEAN
(no row) when a function of P or M writes it on every path before it reads it (`staleobj` Tree.initialiser: a definite write first, `memset(&obj)`), or
when every function that reads it writes it first. Otherwise:

  class D-first  the object is in `.data` (non-zero disc value)
  class B-first  the object is in `.bss` (disc value 0)
  class X-owner  (info) an object that config/GFZE01/<module>/symbols.txt places in a module, defined in a file outside src/rel/<module>/ (a header, another
                 module's file), which a port that groups sections by source path would not put in the module's snapshot
  rank HIGH    nothing of P/M sets it and (a function of P/M reads it before any write, or no write anywhere gives it back its disc value:
               the object is left dirty by the first entry for good)
       MED     some write gives it back its disc value (a conditional reload, a reset in a scene), only some scene inits set it, or its
               address escapes to a callee (`&obj`) and nothing visible sets it
       LOW     a definite write of the disc value in the exit closure (exit does not run on every path out of a mode), a balanced `++`/`--` pair,
               another view of the object writes it, a bare `&obj` take with no write, or a read-only-after-write pair in the same function
  `triaged`   a HIGH/MED row listed in tools/portable/reentry_triage.json ([{file (glob), fn?, cls?, detail? (substring), rank?, why}]).

  python3 tools/portable/reentry_audit.py [--only SUBSTR] [--module M] [--all] [--list] [--json OUT] [--md OUT] [--witness]
        [--triage F | --no-triage] [--no-scan-cache] [--jobs N] [--parse-only SUBSTR] [--raw OUT.pkl | --from-raw IN.pkl]

Output: one row per object: `key` = `class|file|fn|object` (no line numbers; fn = the first function that reads the object in the entry order),
`verdict` (high/medium/low/triaged), `reason`, `module`, `section`, `disc` (the disc value text), `writers`, `readers`, `phase` of each. `--witness`
exits 1 unless pilotpoint's known cases come out as measured on the tree (the regression of this tool). `--list` prints per module the object counts
and the objects defined outside the module's directory. The parse is the module directories only (code and data units); a module object cannot be
reached from main_rel or the DOL (retail's link is per module), so nothing else is parsed. Run with FZGX_SCAN_CACHE_DIR to keep the cache out of
the tree.

`--list` also counts per module the tentative definitions (no initialiser, not static: `u32 x;`, `__declspec(section ".data") T x;` with the port's empty
`__declspec`): the port compiles with -fcommon, so they are COMMON symbols, in no `.bss.*` input section: a per-module section range built from input-section names alone
misses them (compile the module's files with -fno-common, or collect `*(COMMON)` into the module's bss output section).

Cost: a cold parse of the 349 module files (code and data units) took about 30 minutes at --jobs 2 on a loaded machine (`sel/sel_b.c` 143 s, `customize/_prolog.c` and
`toolkit_b.c` the long poles); the scan cache (FZGX_SCAN_CACHE_DIR) makes a warm run and `--from-raw` a few seconds. Depends on staleobj_audit.py and heapbudget_audit.py.

Not seen (the limits): a store through a callback's parameter (`*handle = -1` in a function queued with `&handle`: sel's `lbl_10_data_578`, triaged); a state read by a scene other than
the one that sets it counts as set only in the scenes that do (`lbl_14_bss_C`: written by result_point, read by dest: on retail the first entry reads 0 there too); named statics are
checked by X-owner only through symbols.txt names; which scene runs first (a scene that sets an object another scene reads is `partial`, MED); a function reached only through a
function pointer other than the slots/tables above counts as update; member-wise disc values of aggregates (an aggregate member gets no
"returned to its disc value" test except 0 of a .bss object); a value copied into a local and written back; heap-resident state (pointers freed at
`_epilog` and reset there are LOW). The generic fix is on the port side (snapshot the module's writable sections once, restore them in OSLink);
this audit lists what that fix would change, ranked.
"""
import collections
import fnmatch
import json
import os
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

for _p in (HERE, Path.cwd() / "tools/portable"):      # runs from the scratchpad against the repository's helpers too
    if (_p / "_clang.py").exists():
        sys.path.insert(0, str(_p))
        break

import _clang as C  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402
import heapbudget_audit as HB  # noqa: E402
import staleobj_audit as S  # noqa: E402

ROOT = C.ROOT
RANKS = ("HIGH", "MED", "triaged", "LOW")
RANKORDER = {r: i for i, r in enumerate(RANKS)}
VERDICT = {"HIGH": "high", "MED": "medium", "triaged": "triaged", "LOW": "low"}
A_KEY, A_KIND, A_USE, A_DEPTH, A_LOOP, A_GUARD, A_ORDER, A_LINE, A_RHS, A_LAZY, A_BR, A_BLK = S.A_KEY, S.A_KIND, S.A_USE, S.A_DEPTH, S.A_LOOP, \
    S.A_GUARD, S.A_ORDER, S.A_LINE, S.A_RHS, S.A_LAZY, S.A_BR, S.A_BLK
SKIP_MODULES = {"main_rel", "sample", "dol", None}       # main_rel: linked once at boot (fn_8000591C); sample: the boot stub (OSLinkFixed once)
SLOTS = {"7C": "M", "80": "U", "84": "S", "88": "U", "8C": "X"}   # lbl_1_bss_716xx: what main_rel's mode/sub-mode tables call
PHASE_ORDER = {"P": 0, "M": 1, "S": 2, "U": 3, "X": 4}
ZERO_TOK = re.compile(r"^(?:0|0x0+|0\.0*f?|0\.0*[eE][-+]?\d+f?)[uUlLfF]*$")
sys.setrecursionlimit(20000)


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


# --- the walker: literal right-hand sides, function-pointer stores --------------------------------------------------------------
SLOT_STORES = {}          # (file, function) -> [(slot object, function name)]: filled in the worker that parses the file


def literal(e):
    """the numeric value of a literal expression (int, float, char, enum constant, optional minus and casts), else None"""
    e = strip(e)
    sign = 1
    for _ in range(8):
        if e is None:
            return None
        if e.kind == K.CSTYLE_CAST_EXPR:
            ks = S.kids(e)
            e = strip(ks[-1]) if ks else None
            continue
        if e.kind == K.UNARY_OPERATOR and S.unop(e)[0] in ("-", "+"):
            ks = S.kids(e)
            if S.unop(e)[0] == "-":
                sign = -sign
            e = strip(ks[0]) if ks else None
            continue
        break
    if e is None:
        return None
    if e.kind == K.INTEGER_LITERAL:
        for t in e.get_tokens():
            try:
                return sign * int(t.spelling.rstrip("uUlL"), 0)
            except ValueError:
                continue
    if e.kind == K.FLOATING_LITERAL:
        for t in e.get_tokens():
            try:
                return sign * float(t.spelling.rstrip("fFlL"))
            except ValueError:
                continue
    if e.kind == K.CHARACTER_LITERAL:
        for t in e.get_tokens():
            if t.spelling.startswith("'"):
                try:
                    return sign * ord(eval(t.spelling))      # noqa: S307 - a character literal of the game's own source
                except Exception:   # noqa: BLE001
                    return None
    if e.kind == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == K.ENUM_CONSTANT_DECL:
        return sign * e.referenced.enum_value
    return None


def fmt(v):
    if isinstance(v, float) and v == int(v) and abs(v) < 1e15:
        v = float(v)
    return repr(v)


class RWalker(S.Walker):
    def rhs_kind(self, e, key):
        v = literal(e)
        if v is not None:
            return "null" if v == 0 else "const=" + fmt(v)
        return super().rhs_kind(e, key)

    def expr(self, n, use="val"):
        if n is not None and n.kind == K.BINARY_OPERATOR and S.op_of(n) == "Assign":
            ks = S.kids(n)
            if len(ks) == 2:
                lk = self.lkey(ks[0])
                r = strip(ks[1])
                for _ in range(6):
                    if r is not None and r.kind == K.CSTYLE_CAST_EXPR:
                        cs = S.kids(r)
                        r = strip(cs[-1]) if cs else None
                    else:
                        break
                if lk and r is not None and r.kind == K.DECL_REF_EXPR and r.referenced is not None and r.referenced.kind == K.FUNCTION_DECL:
                    SLOT_STORES.setdefault((self.path, self.fn), []).append((re.split(r"[.\[+]", lk)[0], r.referenced.spelling))
        return super().expr(n, use)


S.Walker = RWalker        # S.per_file builds its walkers by this name


# --- objects: disc values, dispatch tables ----------------------------------------------------------------------------------------
def sanit(path):
    return re.sub(r"\W", "_", path)


def init_info(decl):
    """(kind, text, value): kind zero|scalar|symbol|aggregate; text = the initialiser (cut); value = the number of a scalar"""
    toks = [t.spelling for t in decl.get_tokens()]
    depth, eq = 0, None
    for i, t in enumerate(toks):
        if t in "([{":
            depth += 1
        elif t in ")]}":
            depth -= 1
        elif t == "=" and depth == 0:
            eq = i
            break
    if eq is None:
        return "zero", "", 0
    body = toks[eq + 1:]
    text = " ".join(body)
    agg = bool(body) and body[0] == "{"
    nums, syms = [], False
    for t in body:
        if t[0] == '"' or t[0] == "'" and False:
            syms = True
        elif re.match(r"^[A-Za-z_]\w*$", t):
            if t not in S.TYPE_WORDS:
                syms = True
        elif re.match(r"^(?:0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][-+]?\d+)?|\.\d+)[uUlLfF]*$", t):
            nums.append(t)
    if syms:
        return ("aggregate" if agg else "symbol"), text[:100], None
    if all(ZERO_TOK.match(t) for t in nums):
        return "zero", text[:100], 0
    val = None
    if not agg and len(nums) == 1:
        t = nums[0]
        try:
            val = int(t.rstrip("uUlL"), 0) if re.match(r"^(0[xX][0-9a-fA-F]+|\d+)[uUlL]*$", t) else float(t.rstrip("fFlL"))
        except ValueError:
            val = None
        if val is not None and "-" in body:
            val = -val
    return ("aggregate" if agg else "scalar"), text[:100], val


def fn_ref(c):
    c = strip(c)
    for _ in range(6):
        if c is not None and c.kind == K.CSTYLE_CAST_EXPR:
            ks = S.kids(c)
            c = strip(ks[-1]) if ks else None
        else:
            break
    if c is not None and c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.FUNCTION_DECL:
        return c.referenced.spelling
    return None


def extras(tu, path):
    """objects of the file (key as `staleobj` names them) with their disc values; dispatch-table rows (init, main, exit)"""
    objs, tables = {}, []
    rp = C.rel(path) or path

    def add(key, d, f, static_fn=None):
        if d.type.is_const_qualified():
            return
        kind, text, val = init_info(d)
        t = d.type.get_canonical()
        objs[key] = dict(name=d.spelling, file=f, line=d.location.line, kind=kind, init=text, val=val, size=t.get_size() if t.kind != ci.TypeKind.INVALID else 0,
                         arr=t.kind in S.ARRAYS, ptr=t.kind == ci.TypeKind.POINTER, fnstatic=static_fn)

    for top in tu.cursor.get_children():
        loc = top.location
        f = C.rel(loc.file.name) if loc.file else None
        if not S.in_src(f):
            continue
        if top.kind == K.VAR_DECL and (top.is_definition() or top.storage_class != ci.StorageClass.EXTERN) and f.startswith("src/"):
            name = S.canon(top.spelling)
            key = "%s@%s" % (name, sanit(f)) if top.linkage == ci.LinkageKind.INTERNAL else name
            add(key, top, f)
            for x in top.walk_preorder():
                if x.kind == K.INIT_LIST_EXPR:
                    fns = [fn_ref(c) for c in S.kids(x)]
                    fns = [n for n in fns if n]
                    if len(fns) >= 2:
                        tables.append((f, fns[0], fns[1], fns[2] if len(fns) > 2 else None))
        elif top.kind == K.FUNCTION_DECL and top.is_definition() and f.startswith("src/") and "fzgx_" not in top.spelling:
            for x in top.walk_preorder():
                if x.kind == K.VAR_DECL and x.storage_class == ci.StorageClass.STATIC and x.semantic_parent is not None \
                        and x.semantic_parent.kind != K.TRANSLATION_UNIT:
                    add("%s.%s@%s" % (top.spelling, S.canon(x.spelling), sanit(f)), x, f, top.spelling)
    return objs, tables


def per_file(tu, path):
    res = S.per_file(tu, path)
    for fn in res["funcs"]:
        fn["slots"] = SLOT_STORES.pop((fn["file"], fn["name"]), [])
    res["objs"], res["tables"] = extras(tu, path)
    return res


# --- the evaluation ---------------------------------------------------------------------------------------------------------
def root_of(key):
    m = re.match(r"^(?:[A-Za-z_]\w*\.[A-Za-z_]\w*@\w+|[A-Za-z_]\w*(?:@\w+)?)", key)
    return m.group(0) if m else re.split(r"[.\[+]", key)[0]


def short(x):
    return re.sub(r"@[A-Za-z0-9_]+", "", x)


def read_symbols():
    """name -> '.data'|'.bss' of config/GFZE01/<module>/symbols.txt (REL modules)"""
    sec = {}
    for p in sorted((ROOT / "config/GFZE01").glob("*/symbols.txt")):
        for ln in p.read_text(errors="replace").splitlines():
            m = re.match(r"^(\S+) = (\.\w+):0x[0-9A-Fa-f]+;.*type:object", ln)
            if m:
                sec.setdefault((p.parent.name, m.group(1)), m.group(2))
    return sec


class Phases:
    def __init__(self, tree):
        self.tree = tree
        self.idx = tree.idx()
        self.byfile = collections.defaultdict(list)
        self.tabs = collections.defaultdict(list)
        self._done = {}

    def of(self, mod):
        if mod in self._done:
            return self._done[mod]
        t, idx = self.tree, self.idx
        mf = [f for f in t.funcs if f["mod"] == mod]
        names = collections.defaultdict(list)
        for f in mf:
            names[f["name"]].append(f)
        roots = {"P": list(names.get("_prolog", [])), "M": [], "S": [], "U": [], "X": list(names.get("_epilog", []))}
        for f in mf:
            for slot, fnname in f.get("slots", []):
                m = re.match(r"^lbl_1_bss_716([0-9A-F]{2})$", slot)
                if m and m.group(1) in SLOTS:
                    roots[SLOTS[m.group(1)]] += names.get(fnname, [])
        for (tf, i, m_, e) in t.tables:
            if S.module_of(tf) != mod:
                continue
            roots["S"] += names.get(i, [])
            roots["U"] += names.get(m_, [])
            roots["X"] += names.get(e, []) if e else []
        def clos_of(roots_):
            seen, todo = {}, list(roots_)
            while todo:
                f = todo.pop()
                if f["id"] in seen:
                    continue
                seen[f["id"]] = f
                todo += [idx[i] for i in t.callees(f) if i in idx and idx[i]["mod"] == mod]
            return seen

        phase, closure = {}, {}
        for ph in ("P", "M", "S", "X", "U"):
            todo = list(roots[ph])
            while todo:
                f = todo.pop()
                if f["id"] in closure.setdefault(ph, {}):
                    continue
                closure[ph][f["id"]] = f
                todo += [idx[i] for i in t.callees(f) if i in idx and idx[i]["mod"] == mod]
        for ph in ("P", "M", "S", "X", "U"):      # priority: the earliest phase wins; exit before update for what only the exit calls
            for fid in closure.get(ph, {}):
                phase.setdefault(fid, ph)
        for f in mf:
            phase.setdefault(f["id"], "U")
        scenes = []                                  # per table row: (init closure, every function of the row)
        for (tf, i, m_, e) in sorted(t.tables, key=lambda x: tuple(str(y) for y in x)):
            if S.module_of(tf) != mod:
                continue
            ini = clos_of(names.get(i, []))
            allf = dict(ini)
            for n in (m_, e):
                if n:
                    allf.update(clos_of(names.get(n, [])))
            if ini or allf:
                scenes.append((ini, allf))
        self._done[mod] = (phase, closure, scenes)
        return self._done[mod]


def disc_match(obj, sec, rhs):
    """does a write `rhs` (normalised) give the object back its disc value? True/False/None (unknown)"""
    if obj is None:
        return None
    if obj["kind"] == "zero" or sec == ".bss":
        return rhs == "null"
    if obj["kind"] == "scalar" and obj["val"] is not None:
        if obj["val"] == 0:
            return rhs == "null"
        return rhs == "const=" + fmt(obj["val"]) or (isinstance(obj["val"], float) and rhs == "const=" + fmt(float(obj["val"])))
    return None


def evaluate(tree, objs, secs):
    ph = Phases(tree)
    idx = tree.idx()
    mods = sorted({f["mod"] for f in tree.funcs if f["mod"] not in SKIP_MODULES})
    byroot = collections.defaultdict(list)
    for key in tree.acc:
        byroot[root_of(key)].append(key)
    rows, stats = {}, collections.defaultdict(collections.Counter)

    def objinfo(root, key):
        o = objs.get(root)
        if o is None and key in objs:
            o = objs[key]
        return o

    for root, keys in sorted(byroot.items()):
        mod = tree.module_of_key(keys[0]) if "@" in keys[0] or True else None
        if mod in SKIP_MODULES or mod not in mods:
            continue
        obj = objs.get(root)
        if obj is None:
            continue                                    # not a definition of this tree (an extern of main_rel/the DOL)
        phase, closure, scenes = ph.of(mod)
        name = short(root)
        nm = re.sub(r"@.*", "", root)
        sec = secs.get((mod, nm)) or (".data" if obj["kind"] in ("scalar", "symbol", "aggregate") else ".bss")
        # every access of every member/element/view key of the object
        accs = [(f, a) for k in keys for f, a in tree.acc[k]]
        writes = [(f, a) for f, a in accs if a[A_KIND] in ("w", "rmw")]
        taken = [(f, a) for f, a in accs if a[A_KIND] == "a"]
        reads = [(f, a) for f, a in accs if a[A_KIND] == "r"]
        stats[mod]["objects"] += 1
        stats[mod][sec] += 1
        if obj["kind"] == "zero" and obj["init"] == "" and "@" not in root and not obj["fnstatic"]:
            stats[mod]["common"] += 1             # a tentative definition: COMMON under the port's -fcommon, in no `.bss.*` input section
        if not reads or not (writes or taken):
            continue
        stats[mod]["mutated+read"] += 1
        pm = [f for f in {f["id"]: f for f, a in accs}.values()]
        strict = [f for f in pm if phase.get(f["id"]) in ("P", "M") and any(tree.initialiser(f, k) for k in keys)]
        if strict:
            stats[mod]["clean"] += 1
            continue
        readers = {f["id"]: f for f, a in reads}
        # every function that reads the object writes it first: a per-call temporary, not state
        if readers and all(any(tree.initialiser(f, k) for k in keys) for f in readers.values()):
            stats[mod]["clean"] += 1
            continue
        scene = [f for f in pm if phase.get(f["id"]) == "S" and any(tree.initialiser(f, k) for k in keys)]
        # a scene (table row) whose init closure sets the object on every path covers the readers that belong only to such scenes
        good = [i for i, (ini, allf) in enumerate(scenes) if any(tree.initialiser(f, k) for f in ini.values() for k in keys)]
        if good and readers:
            def covered(f):
                rows_ = [i for i, (ini, allf) in enumerate(scenes) if f["id"] in allf]
                return bool(rows_) and all(i in good for i in rows_)
            if all(covered(f) for f in readers.values()):
                stats[mod]["clean"] += 1
                stats[mod]["clean-scene"] += 1
                continue
        # first read before a write in the entry sequence
        readfirst = None
        for f in sorted(pm, key=lambda g: (PHASE_ORDER.get(phase.get(g["id"], "U"), 3), g["name"])):
            if phase.get(f["id"]) not in ("P", "M", "S"):
                continue
            for k in keys:
                al = tree.fkeys(f).get(k)
                if al and al[0][A_KIND] == "r" and not tree.initialiser(f, k):
                    readfirst = (f, al[0], phase[f["id"]])
                    break
            if readfirst:
                break
        # restoring writes
        rest_any, rest_exit, rest_cond = [], [], []
        for f, a in writes:
            if a[A_KIND] == "w" and not a[A_RHS].startswith("self") and disc_match(obj, sec, a[A_RHS]):
                rest_any.append((f, a))
                if phase.get(f["id"]) == "X" and a[A_DEPTH] == 0 and not a[A_LOOP] and not a[A_BR]:
                    rest_exit.append((f, a))
                elif a[A_DEPTH] or a[A_BR]:
                    rest_cond.append((f, a))
        rm = [a for f, a in writes if a[A_KIND] == "rmw" or a[A_RHS].startswith("self")]
        assigned = [a for f, a in writes if a[A_KIND] == "w" and not a[A_RHS].startswith("self")]
        dirs = {a[A_RHS][:5] for a in rm}
        balanced = rm and not assigned and "self+" in dirs and "self-" in dirs
        view_w = any(a[A_KIND] in ("w", "rmw", "a") for p in S.parents(keys[0]) for f, a in tree.acc.get(p, []))
        member = any(re.search(r"[.\[]", k[len(root):]) for k in keys)
        uses = sorted({a[A_USE] for f, a in reads if a[A_USE]})
        ptrval = obj["ptr"] or any(a[A_USE] == "ptr" for f, a in reads) or any(a[A_RHS] in ("addr", "alloc") for f, a in writes)
        bare_ptr = any(a[A_USE] in ("ptr", "arg") and not a[A_GUARD] for f, a in reads)
        wdesc = ", ".join(sorted({"%s%s" % (f["name"], "" if a[A_RHS] in ("other", "addr") else "=" + a[A_RHS].replace("const=", "")) for f, a in writes})[:4])
        init_w = [(f, a) for f, a in writes if a[A_KIND] == "w" and not a[A_RHS].startswith("self") and phase.get(f["id"]) in ("P", "M", "S")]
        pm_w = [f for f, a in init_w if phase.get(f["id"]) in ("P", "M")]
        if not writes:
            rank = "LOW"
            why = "no visible write; its address is handed to a callee (`&%s`: a format string, a buffer), nothing shows it is mutated" % name
        elif readfirst and readfirst[2] in ("P", "M"):
            rank = "HIGH"
            why = "read in the %s sequence (%s) before any write, nothing of the init path sets it" % (
                {"P": "_prolog", "M": "mode init"}[readfirst[2]], readfirst[0]["name"])
        elif rest_exit and not rest_cond:
            rank = "LOW"
            why = "only the exit closure (%s) writes the disc value back: exit does not run on every path out of a mode" % rest_exit[0][0]["name"]
        elif balanced:
            rank = "LOW"
            why = "balanced ++/-- counter (%s): back to its disc value when every increment is paired" % wdesc
        elif view_w:
            rank = "LOW"
            why = "another view of the object writes or clears it (%s)" % ", ".join(S.parents(keys[0])[:2])
        elif (pm_w or init_w or scene) and ptrval and bare_ptr:
            rank = "HIGH"
            why = "an address kept in the module (heaps are re-created at each mode switch) that the entry path sets only on some paths (%s); the previous entry's value dangles and is used with no test of it" % (
                ", ".join(sorted({f["name"] for f, a in init_w} | {f["name"] for f in scene})[:3]))
        elif pm_w:
            rank = "MED"
            why = "_prolog/mode init writes it only on some paths (%s), not on every one" % ", ".join(sorted({f["name"] for f in pm_w})[:3])
        elif init_w or scene:
            rank = "MED"
            why = "only scene inits write it (%s); a scene that does not reads the previous entry's value" % ", ".join(sorted({f["name"] for f, a in init_w} | {f["name"] for f in scene})[:3])
        elif rest_any:
            rank = "MED"
            why = "nothing of the entry path writes it; %s write of the disc value (%s) returns it only on that path" % (
                "a conditional" if rest_cond else "an update-half", rest_any[0][0]["name"])
        elif taken and not assigned:
            rank = "MED"
            why = "address passed to a callee that may write it; no visible write sets it at entry"
        else:
            rank = "HIGH"
            why = "no function of the entry path (_prolog, mode init, scene init) writes it, only the update half does (%s), and nothing gives it back its disc value%s" % (
                wdesc, " (member-wise disc value not evaluated)" if member and obj["kind"] == "aggregate" else "")
        # the row names the first function that reads it in the entry order
        order = sorted(readers.values(), key=lambda g: (PHASE_ORDER.get(phase.get(g["id"], "U"), 3), g["name"]))
        rf = readfirst[0] if readfirst else order[0]
        line = min((a[A_LINE] for f, a in reads if f["id"] == rf["id"]), default=0)
        cls = "D-first" if sec == ".data" else "B-first"
        key = "%s|%s|%s|%s" % (cls, rf["file"], rf["name"], name)
        if key in rows:
            continue
        rows[key] = dict(cls=cls, rank=rank, verdict=VERDICT[rank], reason=why, file=rf["file"], line=line, fn=rf["name"], detail=name, key=key,
                         module=mod, section=sec, disc=("0" if obj["kind"] == "zero" else obj["init"]), disc_kind=obj["kind"],
                         defined_in=obj["file"], defined_line=obj["line"], size=obj["size"], uses=uses, member=member,
                         writers=sorted({f["name"] for f, a in writes})[:8], readers=sorted(readers_n(readers))[:8],
                         phases={f["name"]: phase.get(f["id"], "U") for f in list({f["id"]: f for f, a in accs}.values())[:12]})
        stats[mod][rank] += 1
    return rows, stats


def readers_n(readers):
    return [f["name"] for f in readers.values()]


# --- objects defined outside their module's directory -----------------------------------------------------------------------------
def foreign_defs():
    """objects `config/GFZE01/<module>/symbols.txt` places in a REL module whose definition is in a file outside src/rel/<module>/: a port that
    groups the module's writable sections by source path would not snapshot them (the name may carry another module's id: `lbl_4_data_62A38`
    is interview's). Not covered: a definition written over several lines, one inside a `#if` branch the parse does not take"""
    owner = {}
    for p in sorted((ROOT / "config/GFZE01").glob("*/symbols.txt")):
        if p.parent.name in SKIP_MODULES:
            continue
        for ln in p.read_text(errors="replace").splitlines():
            m = re.match(r"^(\S+) = \.(?:data|bss|sdata|sbss):0x[0-9A-Fa-f]+;.*type:object", ln)
            if m:
                owner.setdefault(m.group(1), set()).add(p.parent.name)
    out = []
    rx = re.compile(r"^(?!extern\b|typedef\b|return\b)(?![ \t#/*}])[^;(){}=\n]*?\b(?P<name>[A-Za-z_]\w*)\b[ \t]*(?:\[[^\]\n]*\][ \t]*)*(?:=|;)", re.M)
    strip_re = re.compile(r"__declspec\([^)\n]*\)|__attribute__\s*\(\([^;{}=]*?\)\)")
    files = sorted(list((ROOT / "src").rglob("*.c")) + list((ROOT / "include").rglob("*.h")))
    for p in files:
        rel = str(p.relative_to(ROOT))
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue
        if not any(n in text for n in ("lbl_", "pp_")) and not any(s in text for s in ("= {", " = ")):
            continue
        text = strip_re.sub("", text)
        for m in rx.finditer(text):
            mods = owner.get(m.group("name"))
            if not mods or len(mods) != 1:
                continue
            mod = next(iter(mods))
            if rel.startswith("src/rel/%s/" % mod) or rel.startswith("include/rel/%s/" % mod):
                continue
            out.append(dict(cls="X-owner", rank="LOW", verdict="info", file=rel, fn="-", detail=m.group("name"), module=mod,
                            line=text[:m.start()].count("\n") + 1, key="X-owner|%s|-|%s" % (rel, m.group("name")),
                            reason="symbols.txt puts it in module %s but it is defined in %s: a snapshot grouped by source path would miss it" % (mod, rel)))
    return out


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("reentry_triage: every entry needs a `why`: %r" % (r,))
    return out


WITNESS = {   # pilotpoint rows measured on the tree: object -> lowest rank allowed
    "pp_fade": "HIGH", "pp_reward": "HIGH", "lbl_14_bss_18": "HIGH",
    "pp_timer": "MED", "pp_title_fade": "MED", "pp_closed": "MED", "pp_frame": "MED"}


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--triage", "--raw", "--from-raw", "--module", "--port", "--parse-only"}
    alloc, free = HB.discover(ROOT)
    S.ALLOC.update(alloc)
    S.FREE.update(free)
    S.FREE_IDX.update(free)
    mods_dirs = sorted(p.name for p in (ROOT / "src/rel").iterdir() if p.is_dir() and p.name not in SKIP_MODULES)
    if opt("--module"):
        mods_dirs = [m for m in mods_dirs if m == opt("--module")]
    files = [f for f in source_files([], data=True) if any(f.startswith("src/rel/%s/" % m) for m in mods_dirs) and "_regional" not in f]
    if opt("--parse-only"):                       # a witness on one file: rows of an object written elsewhere are lost
        files = [f for f in files if opt("--parse-only") in f]
    salt = repr((sorted(S.ALLOC), sorted(S.FREE)))
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        results = list(scan(files, per_file, label="files", cache=True, salt=salt))
    if opt("--raw"):
        import pickle
        Path(opt("--raw")).write_bytes(pickle.dumps(results, protocol=pickle.HIGHEST_PROTOCOL))
    errors = sum(r["errors"] for r in results)
    tree = S.Tree(results)
    tree.tables = set()
    objs = {}
    for r in results:
        for k, v in r["objs"].items():
            objs.setdefault(k, v)
        for t in r["tables"]:
            tree.tables.add(t)
    secs = read_symbols()
    rows, stats = evaluate(tree, objs, secs)
    rows = list(rows.values())
    foreign = foreign_defs()
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r["detail"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "reentry_triage.json"))
    for r in rows:
        for t in triage:
            if r["rank"] in ("HIGH", "MED") and fnmatch.fnmatch(r["file"], t["file"]) \
                    and r["fn"] in (lambda f: f if isinstance(f, list) else [f])(t.get("fn", r["fn"])) \
                    and t.get("cls", r["cls"]) == r["cls"] and (not t.get("detail") or any(d in r["detail"] for d in ([t["detail"]] if isinstance(t["detail"], str) else t["detail"]))) \
                    and RANKORDER[r["rank"]] >= RANKORDER[t.get("rank", "HIGH")]:
                r["reason"] += " | triaged: " + t["why"]
                r["rank"] = "triaged"
                r["verdict"] = "triaged"
                break
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["module"], r["cls"], r["file"], r["fn"], r["detail"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = RANKS if "--all" in sys.argv else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-7s %s:%d %s [%s %s disc=%s]: %s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["detail"], r["section"],
                                                             r["disc"][:24], r["reason"]))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANKS))
    print("modules %s, files %d, libclang error diagnostics %d, functions %d, locations %d, foreign definitions %d"
          % (",".join(mods_dirs), len(files), errors, len(tree.funcs), len(tree.acc), len(foreign)))
    if "--list" in sys.argv:
        print("\nper module (objects = definitions seen, mutated+read = written or address-taken and read, clean = set at entry):")
        for m in sorted(stats):
            t = stats[m]
            print("  %-12s objects %5d (.data %4d .bss %4d, tentative/COMMON %4d)  mutated+read %4d  clean %4d  HIGH %3d  MED %3d  LOW %3d"
                  % (m, t["objects"], t[".data"], t[".bss"], t["common"], t["mutated+read"], t["clean"], t["HIGH"], t["MED"], t["LOW"]))
        print("\nobjects of a module's symbols.txt defined in a file outside the module's directory:")
        for r in foreign:
            print("  %s %s (module %s)" % (r["file"], r["detail"], r["module"]))
    status = 0
    if "--witness" in sys.argv:
        got = {r["detail"]: r for r in rows if r["module"] == "pilotpoint"}
        for name, low in WITNESS.items():
            r = got.get(name)
            ok = r is not None and RANKORDER[r["rank"]] <= RANKORDER[low] or (r is not None and r["rank"] == "triaged")
            print("witness %-16s %-6s (>= %s) %s" % (name, r["rank"] if r else "MISSING", low, "ok" if ok else "FAIL"))
            status |= 0 if ok else 1
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "stats": {m: dict(v) for m, v in stats.items()},
                                                   "findings": rows, "foreign": foreign}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# reentry_audit (tools/portable/reentry_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANKS]
        for rk in ("HIGH", "MED", "triaged"):
            md += ["", "## " + rk, "", "| module | file | function | object | section | disc | why |", "|---|---|---|---|---|---|---|"]
            md += ["| %s | %s | %s | %s | %s | %s | %s |" % (r["module"], r["file"], r["fn"], r["detail"], r["section"], r["disc"][:24].replace("|", "\\|"),
                                                          r["reason"].replace("|", "\\|")) for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    sys.exit(status)


if __name__ == "__main__":
    main()
