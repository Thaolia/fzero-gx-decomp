#!/usr/bin/env python3
"""An index whose only bound is the width of its type, into a table of fewer entries, with a "none" marker stored in the source field (class 60, round 10).

M-158 (console, replay of a Grand Prix with a custom car): `sound.c` `fn_1_A0978` runs every frame over the 4 sound slots and does

    id = slot->unk_1;                                   /* u8; fn_1_A0680 / fn_1_A116C store 0xFF for "no car" */
    pair = &recent[id];  pair->b++;                      /* recent[] and idle[] are SoundPair[30] */

A slot that plays no car's sound has `unk_1 == 0xFF`, so the write lands 255 * 2 bytes past a 30-entry table. Retail writes over its own
neighbours and nobody notices; on the host the neighbour is the replay buffer's pointer (`lbl_1_bss_7EFD8 + 0x47`) and the byte that took 0 -> 3
crashed the replay screen five times. Its sibling `fn_1_A3A1C` (`id = row->id; lbl_1_bss_6F31C.counters[id]`) had the same defect. Nothing saw
it: no constant reaches the index (`idxext`), no negative or none-marker flows through a call (`sentinel`, `uidx`), the table is reached through a
macro cast, and the guard the retail code lacks is the one that was missing.

Rule (libclang, the port's AArch64 parse, every source of the tree):
  sink    an `A[e]` where A is an array of N entries (any declared array, through casts and macros) and `e` is a MEMBER of an unsigned 8- or
          16-bit type (`slot->unk_1`), or a local that the function assigns only from such members (and from literals): the value domain is
          0..255 (0..65535), and N is smaller;
  guard   the function compares that local (or that member) with anything (`< <= > >= == !=`) or switches on it: flow-insensitive, like the
          `sentinel` audit: any test in the function is a guard (the row is `guarded`, info);
  seed    the all-ones marker (0xFF, 0xFFFF, `-1`) stored into a member of the same field (the same declaration, or the same name and width in the
          same file: the scaffolding views of one retail object each declare their own record): the "none" the sink never sees on retail.
Ranks: high = a seed >= N reaches the sink's field and nothing guards the index; med = the seed is in a field of ANOTHER record of the file at the
same byte offset and width (the scaffolding views of one object name the field differently: `unk_1` / `id`); low = no seed (the domain is only bounded by the type: a byte
that is a count, a flag or an id that is always small; listed with --all, never by auditall); guarded = info.

Not seen: a seed that is not a literal (a value read from a data file, `memset(.., 0xFF, ..)`, a table initialiser), an index that goes through a
call (`f(id)` returning it), a pointer walk `*(A + id)`, a member of an unsigned type wider than 16 bits, a signed byte (`s8` reaches -128).

  python3 tools/portable/idxdomain_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--scope SUBSTR[,SUBSTR]] [--no-triage] [--jobs N] [--json OUT] [--no-scan-cache] [--regional]
  idxdomain_triage.json: [{file, fn (regex), table (optional), why}], `why` mandatory; a triaged row is info
  --scope   NARROW parse (a witness over the files of a request; seeds and sinks of other files are not seen)
Witness: idxdomain-M158 (`d9a66023~1`: sound.c, `fn_1_A0978` and `fn_1_A3A1C`, fixed by d9a66023 and cfb377b0).
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
TRIAGE = HERE / "idxdomain_triage.json"
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402
from tblextent_audit import literal, peel, walk  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
COMPARE = {"LT", "GT", "LE", "GE", "EQ", "NE"}
NARROW = {TK.UCHAR: 8, TK.USHORT: 16}


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def binop(c):
    try:
        return c.binary_operator.name
    except Exception:  # noqa: BLE001
        return None


def narrow_member(c):
    """(field usr, field name, bits) when `c` (through casts) is a member access of an unsigned 8- or 16-bit field."""
    c = peel(c)
    if c is None or c.kind != K.MEMBER_REF_EXPR or c.referenced is None:
        return None
    bits = NARROW.get(c.referenced.type.get_canonical().kind)
    if not bits:
        return None
    try:
        off = c.referenced.get_field_offsetof() // 8
    except Exception:  # noqa: BLE001
        off = -1
    return (c.referenced.get_usr(), c.referenced.spelling, bits, off)


def local_key(c):
    """A stable key of the local variable `c` (through casts) names, else None."""
    c = peel(c)
    if c is None or c.kind != K.DECL_REF_EXPR or c.referenced is None or c.referenced.kind != K.VAR_DECL:
        return None
    d = c.referenced
    if d.semantic_parent is None or d.semantic_parent.kind != K.FUNCTION_DECL:
        return None
    return (d.spelling, d.location.line, d.location.column)


def array_extent(base):
    """N of the array the subscript's base is, through the decay cast and parentheses, else None."""
    c = base
    for _ in range(8):
        t = c.type.get_canonical()
        if t.kind == TK.CONSTANTARRAY:
            return t.get_array_size()
        kids = [k for k in c.get_children() if k.kind != K.TYPE_REF]
        if c.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR, K.CSTYLE_CAST_EXPR) and len(kids) == 1:
            c = kids[0]
            continue
        break
    return None


def text_of(c):
    """`obj.member` of the table: the names of the variable and member references under the base, outermost last."""
    names = [n.referenced.spelling for n in [c, *walk(c)] if n.kind in (K.MEMBER_REF_EXPR, K.DECL_REF_EXPR) and n.referenced is not None
             and n.referenced.kind in (K.FIELD_DECL, K.VAR_DECL)]
    return ".".join(reversed(names)) or c.spelling


def scan_function(fn, path):
    """Sinks and guards of one function: [{fn, line, table, n, members, guarded}] and the seeds [(usr, name, bits, value)]."""
    sources, unknown, guards, sinks, seeds = {}, set(), set(), [], []

    def add_source(key, expr):
        m = narrow_member(expr)
        if m:
            sources.setdefault(key, set()).add(m)
            return
        e = peel(expr)
        if e is not None and e.kind == K.INTEGER_LITERAL:
            return
        unknown.add(key)

    nodes = list(walk(fn))
    for n in nodes:
        k = n.kind
        if k == K.VAR_DECL and n.semantic_parent is not None and n.semantic_parent.kind == K.FUNCTION_DECL:
            kids = [x for x in n.get_children() if x.kind != K.TYPE_REF]
            if kids:
                add_source((n.spelling, n.location.line, n.location.column), kids[-1])
        elif k == K.BINARY_OPERATOR:
            op = binop(n)
            kids = list(n.get_children())
            if len(kids) != 2:
                continue
            if op == "Assign":
                lk = local_key(kids[0])
                if lk:
                    add_source(lk, kids[1])
                lm = narrow_member(kids[0])
                if lm:
                    v = literal(kids[1])
                    if v is not None and (v & ((1 << lm[2]) - 1)) == (1 << lm[2]) - 1:      # the all-ones "none" marker (0xFF, 0xFFFF, -1)
                        seeds.append((lm[0], lm[1], lm[2], lm[3], v & ((1 << lm[2]) - 1)))
            elif op in COMPARE:
                for side in kids:
                    lk = local_key(side)
                    if lk:
                        guards.add(lk)
                    m = narrow_member(side)
                    if m:
                        guards.add(m[0])
            elif op and op.endswith("Assign"):
                lk = local_key(kids[0])
                if lk:
                    unknown.add(lk)
        elif k == K.UNARY_OPERATOR:
            kids = list(n.get_children())
            lk = local_key(kids[0]) if kids else None
            if lk and any(t.spelling in ("++", "--") for t in n.get_tokens()):
                unknown.add(lk)
        elif k == K.SWITCH_STMT:
            kids = list(n.get_children())
            lk = local_key(kids[0]) if kids else None
            if lk:
                guards.add(lk)
            m = narrow_member(kids[0]) if kids else None
            if m:
                guards.add(m[0])
    for n in nodes:
        if n.kind != K.ARRAY_SUBSCRIPT_EXPR:
            continue
        kids = list(n.get_children())
        if len(kids) != 2:
            continue
        size = array_extent(kids[0])
        if not size or size >= 256 or n.location.file is None:
            continue
        idx = kids[1]
        lk = local_key(idx)
        members = None
        guard_keys = set()
        if lk:
            if lk in unknown or not sources.get(lk):
                continue
            members = sources[lk]
            guard_keys = {lk} | {m[0] for m in members}
        else:
            m = narrow_member(idx)
            if m:
                members = {m}
                guard_keys = {m[0]}
        if not members:
            continue
        bits = min(m[2] for m in members)
        if size >= (1 << bits):
            continue
        sinks.append(dict(fn=fn.spelling, line=n.location.line, table=text_of(kids[0]), n=size, bits=bits,
                          members=sorted((m[0], m[1], m[2], m[3]) for m in members), guarded=bool(guard_keys & guards)))
    return sinks, seeds


def file_scan(tu, path):
    path = C.rel(path) or path
    sinks, seeds = [], []
    for c in tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition() or not c.location.file or C.rel(c.location.file.name) != path:
            continue
        s, e = scan_function(c, path)
        sinks += s
        seeds += e
    return dict(path=path, sinks=sinks, seeds=seeds)


def analyse(results):
    by_usr, by_file, by_off = {}, {}, {}
    for r in results:
        for usr, name, bits, off, v in r["seeds"]:
            by_usr[usr] = max(by_usr.get(usr, -1), v)
            k = (r["path"], name, bits)
            by_file[k] = max(by_file.get(k, -1), v)
            k = (r["path"], bits, off)
            by_off[k] = max(by_off.get(k, -1), v)
    triage = [] if "--no-triage" in sys.argv else (json.loads(TRIAGE.read_text()) if TRIAGE.exists() else [])
    rows = []
    for r in results:
        for s in r["sinks"]:
            seed, weak = -1, -1
            for usr, name, bits, off in s["members"]:
                seed = max(seed, by_usr.get(usr, -1), by_file.get((r["path"], name, bits), -1))
                weak = max(weak, by_off.get((r["path"], bits, off), -1))
            names = "/".join(sorted({m[1] for m in s["members"]}))
            tri = [e for e in triage if e["file"] == r["path"] and re.fullmatch(e.get("fn", ".*"), s["fn"]) and e.get("table") in (None, s["table"])]
            if tri:
                rank = "triaged"
            elif s["guarded"]:
                rank = "guarded"
            elif seed >= s["n"]:
                rank = "high"
            elif weak >= s["n"]:
                rank = "med"
            else:
                rank = "low"
            how = ("a literal %d is stored into that field" % seed if seed >= s["n"] else
                   "a literal %d is stored at the same offset and width of another record of the file" % weak if weak >= s["n"] else
                   "no marker stored: only the type bounds it")
            rows.append(dict(rank=rank, cls="I-domain", file=r["path"], line=s["line"], fn=s["fn"], table=s["table"], member=names,
                             n=s["n"], bits=s["bits"], seed=max(seed, weak), why=tri[0]["why"] if tri else "",
                             msg="`%s[..]` (%d entries) indexed by `%s` (u%d)" % (s["table"], s["n"], names, s["bits"]), detail=how))
    order = {"high": 0, "med": 1, "low": 2, "guarded": 3, "triaged": 4}
    rows.sort(key=lambda x: (order[x["rank"]], x["file"], x["line"]))
    return rows


def main():
    argv = sys.argv[1:]
    pos = _only.positional(sys.argv)
    only = _only.value(argv)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv), data=True)]
    if "--scope" in argv:
        subs = opt("--scope").split(",")
        files = [f for f in files if any(x in f for x in subs)]
        print("idxdomain_audit: --scope parses %d file(s) only: the rows of the whole tree may differ" % len(files), file=sys.stderr)
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    results = list(C.scan(files, file_scan, label="files", cache=True))
    rows = analyse(results)
    if only:
        rows = [r for r in rows if _only.keep(only, r["file"], r["fn"], r["table"])]
    for r in rows:
        if r["rank"] in ("high", "med") or "--all" in argv:
            print("[%s] %s %s:%d %s: %s (%s)" % (r["rank"].upper(), r["cls"], r["file"], r["line"], r["fn"], r["msg"], r["detail"]))
    print("%d row(s): %d high, %d med, %d low, %d guarded; %d file(s)" % (
        len(rows), sum(1 for r in rows if r["rank"] == "high"), sum(1 for r in rows if r["rank"] == "med"), sum(1 for r in rows if r["rank"] == "low"),
        sum(1 for r in rows if r["rank"] == "guarded"), len(results)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
