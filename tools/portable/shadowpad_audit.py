#!/usr/bin/env python3
"""Byte-prefix views that fix a pointer member at its retail offset over an object the host lays out wider (the M-150 class, 48, r740).

M-150 (console, race): `fn_1_A2E5C` read `data = fn_1_86854(...)->unk_3A0` through `typedef struct { u8 unk_0[0x3A0]; void *unk_3A0; }
SoundObject`, a PRIVATE view that sound.c declared as the result of `fn_1_86854`, whose definition returns `Car *`. On retail the pointer
is `Car::unk_3A0` at 0x3A0; on the host `Car` holds 8-byte pointers before it and the member sits at 0x410: the view read 0x3A0, another
member (0 for a custom machine), and the code dereferenced it (data abort at +0x6C0 from NULL). Every other audit saw a consistent view:
  viewshift / sibview compare views that are laid over one RECORD or two records that agree on >= 3 members: a view of one member is
              neither (and sibview's `--fan` drops `@fn_1_86854:ret`, the accessor of every Car, as generic);
  rawbase / rawoff look at raw offsets over an untyped base, there are none here (the access is by member name `unk_3A0`);
  padview / namedoff compare a record with its own layout.
The class is a property of the VIEW: the byte prefix pins the member to its retail offset, which only holds when the object behind the
view is created through that same view (or through a host type that puts the member at the same host offset).

What this audit does. libclang parses every file twice (sibview_scan.per_file: aarch64 host, powerpc32 retail; the per-file results are
the sibview cache, a warm run takes about 15 s; the PAL/JP `*_regional.c` files are parsed with the GFZP01 defines) and the text of the
tree finds the views: a struct of src/ or of a hand-owned header of include/ whose member list holds a byte array of >= 0x20 bytes
(`u8/s8/char x[N]`) directly followed by a pointer member (a `*` declarator, a function pointer, `uptr`/`sptr`) or by a scalar member.
For each view V (retail offset P of the member, host offset Vh from the parse) the function-interface links of the whole tree are walked
(sibview's: casts between records, and the slots `@fn:j` parameter / `@fn:ret` result of every declaration of a function in every file):
the records joined to V are the objects the view may be laid over. A slot that more than --fan records join (`@fn_1_46B4:1`, a heap free)
is walked through only at its first step and its rows are `generic`; `@fn_1_86854:ret`, the accessor of M-150, joins one record.
  proved    a joined record R, one flow or one slot away, has a leaf of the same kind and size starting at retail P and ANOTHER host
            offset than V (SoundObject.unk_3A0: 0x3A0 against Car.unk_3A0 0x410). A joined record of its own layout (not a byte-prefix
            view) that agrees and is nearer wins: the row is `same`
  likely    the same, up to four hops through slots with a moderate fan; a scalar view only through slots joined by <= SCALAR_FAN records
            and through records of >= 0x40 bytes (SoundData.unk_6C0: 0x6C0 against StaticDispSet.records[2].index 0x700)
  generic   the evidence goes through a generic slot (low, read it)
  name      no link, but another record has the SAME member name at the same retail offset and another host offset
  shift     V itself moves on the host (a prefix that is not a multiple of 8: the pointer is aligned up, `field_394` 0x394 -> 0x398); right
            only over an object created through V, or through a record with the same host offset; no joined record said so
  sameview  the joined records that agree are themselves byte-prefix views (they agree because they were written alike, not because
            one of them is the object)
  open      none of the above: the object behind V is unknown to the scan (a raw block, a global, a table), read it
  info:     same (a record of its own layout agrees), nowiden (no record of the tree has a pointer at retail P and another host offset),
            unread (nothing accesses the member by name through this view: a prototype or cast type), unused (no file names the type),
            selected (the member list is chosen by FZGX_RETAIL_LAYOUT / __MWERKS__ inside the struct), retailonly (every use sits in a
            retail-only arm), aliased (the retail arm defines the view and the other arm names the type again: the M-150 fix
            `typedef Car SoundObject;`), triaged
severity  high = proved, med = likely / name / shift, low = generic / sameview / open, info = the rest.
PAL/JP fragments (r820, twin_triage): a row of a `*_regional.c` / `dir/regional/x_rN.c` whose USA twin file has a row for the same view and member
with the same prefix and declaration, triaged `safe`, and the same retail/host offsets where both rows have them, is triaged with the
twin's `why`.
Rows are triaged in tools/portable/shadowpad_triage.json ([{file, view, member, verdict, why}], `why` mandatory, `file` may be a glob; verdict
`safe` closes the row (info, `triaged`), `real` and `unknown` annotate it and keep it open: a real row leaves the report when the view is aliased
to the real type, the entry stays as the record of the proof). Keys are stable: `P-shadow|file|View.member` (view = the typedef or tag name,
`anon@<member>` when it has none; no line numbers).

  python3 tools/portable/shadowpad_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--json OUT] [--md OUT] [--no-triage] [--triage F]
         [--fan N] [--jobs N] [--raw OUT.pkl] [--from-raw IN.pkl] [--no-regional] [--check]

--only SUBSTR   report rows whose file, view or member contains SUBSTR
--all           also print the info rows (same, nowiden, unread, ...) and the triaged ones
--check         exit 1 when a row of severity high or med is open
--raw / --from-raw   keep / reuse the per-file results (sibview_audit.py --raw writes the same pickle): about 20 s. With --from-raw the explicit
                FILE.c arguments are parsed again and replace the entry of the same path; the text of the whole tree is still read for views
                (how the pre-M-150 sound.c was measured: `git show 3dd44ca4^:src/rel/main_rel/sound.c`, proved SoundObject.unk_3A0 host 0x410)
--no-regional   skip the PAL/JP fragments
Not seen: a view whose object arrives only through a `void *` variable or a table of untyped pointers (name/open rows are the hint), a
view nested in another record at a non-zero offset, a pointer or scalar that is not directly after the byte prefix, a union member.
"""
import collections
import fnmatch
import json
import multiprocessing
import os
import pickle
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

import _clang as C  # noqa: E402
import portflags  # noqa: E402
import sibview_scan  # noqa: E402
import viewshift_audit as V  # noqa: E402

ROOT = C.ROOT
FAN = 25
SCALAR_FAN = 10   # a scalar view is a row only through slots joined by at most this many records once it is more than two hops away
MINPAD = 0x20
TRIAGE = HERE / "shadowpad_triage.json"
SEV = {"proved": "high", "likely": "med", "retailonly": "info", "selected": "info", "nowiden": "info", "unused": "info", "unread": "info", "generic": "low", "sameview": "low", "name": "med", "shift": "med", "open": "low", "same": "info", "aliased": "info", "triaged": "info"}
RANKORDER = {"proved": 0, "likely": 1, "name": 2, "shift": 3, "generic": 4, "sameview": 5, "open": 6, "triaged": 7, "same": 8, "retailonly": 9, "unused": 9, "unread": 9, "nowiden": 9, "selected": 9, "aliased": 10}
BYTE_T = r"(?:u8|s8|char|unsigned\s+char|signed\s+char|u_char)"
PTR_T = re.compile(r"\*|\buptr\b|\bsptr\b")


# ---------------------------------------------------------------------------------------------------------------------------------
# text: the views and the preprocessor branch they sit in
# ---------------------------------------------------------------------------------------------------------------------------------
_STRIP = {}
_COND = {}
_TOK = {}
_ACCESSED = []


def strip_comments(t):
    """memoised by the text object: the passes below ask for the same file once per view"""
    k = id(t)
    hit = _STRIP.get(k)
    if hit is not None and hit[0] is t:
        return hit[1]
    s = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", "", m.group(0)), t, flags=re.S)
    s = re.sub(r"//[^\n]*", "", s)
    _STRIP[k] = (t, s)
    return s


def tokens(t):
    """{identifier: count} of the comment-stripped text, memoised"""
    s = strip_comments(t)
    hit = _TOK.get(id(t))
    if hit is None or hit[0] is not t:
        c = collections.Counter(re.findall(r"[A-Za-z_]\w*", s))
        hit = _TOK[id(t)] = (t, c)
    return hit[1]


def accessed_members(texts):
    """every name that follows `.` or `->` somewhere in the scan, built once"""
    if not _ACCESSED:
        names = set()
        for tx in texts.values():
            names.update(re.findall(r"(?:->|\.)\s*([A-Za-z_]\w*)", strip_comments(tx)))
        _ACCESSED.append(names)
    return _ACCESSED[0]


def cond_stack(t):
    """for every offset of the text the stack of enclosing #if conditions: [(kind, expr, branch)], branch 0 = the #if arm, 1 = #else
    (`#elif` is an else arm with its own expression). Returns a function offset -> stack."""
    events = []
    stack = []
    for m in re.finditer(r"^[ \t]*#[ \t]*(ifdef|ifndef|if|elif|else|endif)\b([^\n]*)", t, flags=re.M):
        k, e = m.group(1), m.group(2).strip()
        if k in ("if", "ifdef", "ifndef"):
            stack.append([k, e, 0])
        elif k in ("else", "elif") and stack:
            stack[-1] = [stack[-1][0], stack[-1][1] if k == "else" else stack[-1][1] + " || " + e, 1]
        elif k == "endif" and stack:
            stack.pop()
        events.append((m.start(), [tuple(s) for s in stack]))
    starts = [e[0] for e in events]

    def at(off):
        import bisect
        i = bisect.bisect_right(starts, off) - 1
        return events[i][1] if i >= 0 else []
    return at


def arm_kind(stack):
    """'retail' when the offset is only compiled under MWCC / the retail layout, 'host' when only elsewhere, '' otherwise"""
    for kind, expr, branch in stack:
        mw = re.search(r"__MWERKS__|FZGX_RETAIL_LAYOUT", expr) is not None
        if not mw:
            continue
        neg = (kind == "ifndef") or bool(re.match(r"^\s*!", expr)) or bool(re.match(r"^\s*!\s*defined", expr))
        retail_arm = (branch == 0) != neg
        return "retail" if retail_arm else "host"
    return ""


def members(body):
    out, dep, cur = [], 0, ""
    for ch in body:
        if ch in "{(":
            dep += 1
        elif ch in "})":
            dep -= 1
        if ch == ";" and dep == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    return out


def find_views(path, text):
    """[(line, tag, aliases, pad member, prefix, pointer decl, pointer name, arm)] of one file"""
    t = strip_comments(text)
    at = _COND.get(id(text))
    if at is None:
        at = _COND[id(text)] = cond_stack(t)
    out = []
    for m in re.finditer(r"\bstruct\b\s*(\w*)\s*\{", t):
        i, d = m.end(), 1
        while i < len(t) and d:
            d += (t[i] == "{") - (t[i] == "}")
            i += 1
        body = t[m.end():i - 1]
        a = re.match(r"\s*([\w\s,*]*);", t[i:])
        aliases = [x.strip().lstrip("*").strip() for x in a.group(1).split(",") if x.strip()] if a else []
        mem = [re.sub(r"\s+", " ", x) for x in members(body)]
        for k, mm in enumerate(mem[:-1]):
            pm = re.match(r"^" + BYTE_T + r"\s+(\w+)\s*\[\s*([0-9A-Fa-fxX]+)\s*\]$", mm)
            if not pm:
                continue
            try:
                n = int(pm.group(2), 0)
            except ValueError:
                continue
            nx = mem[k + 1]
            if n < MINPAD:
                continue
            scalar = not PTR_T.search(nx)
            if scalar and (re.match(r"^(?:struct|union|enum)\b", nx) or not re.match(r"^(?:const\s+|volatile\s+)*(?:[us](?:8|16|32|64)|f32|f64|int|short|long|float|double|unsigned\s+\w+|signed\s+\w+)\s+\w+(?:\s*\[[^\]]*\])*$", nx)):
                continue
            nm = re.search(r"\(\s*\*\s*(\w+)", nx) or re.search(r"(\w+)\s*(?:\[[^\]]*\])*\s*$", nx)
            if nm is None:
                continue
            line = t[:m.start()].count("\n") + 1
            sel = re.search(r"^[ \t]*#[ \t]*(?:if|ifdef|ifndef|elif)\b[^\n]*(?:FZGX_RETAIL_LAYOUT|__MWERKS__)", t[m.end():i], flags=re.M) is not None
            out.append(dict(file=path, line=line, tag=m.group(1), selected=sel, scalar=scalar, aliases=[x for x in aliases if re.match(r"^\w+$", x)],
                            pad=pm.group(1), prefix=n, decl=nx, member=nm.group(1), arm=arm_kind(at(m.start())),
                            struct_start=m.start()))
    return out


def source_list(explicit):
    if explicit:
        return explicit
    out = []
    for base in ("src", "include"):
        for p in sorted((ROOT / base).rglob("*")):
            if p.suffix not in (".c", ".h"):
                continue
            r = str(p.relative_to(ROOT))
            if r.startswith("include/rel/") or "/data/" in r:
                continue        # generated headers; data units hold no views
            out.append(r)
    return out


def only_retail_uses(text, view):
    """every use of the view's name in its file, outside its own definition, sits in a retail-only arm (`#ifdef __MWERKS__` function
    bodies of the DOL libraries: the host body is typed)"""
    names = [n for n in view["aliases"] + [view["tag"]] if n]
    if not names:
        return False
    t = strip_comments(text)
    at = _COND.get(id(text))
    if at is None:
        at = _COND[id(text)] = cond_stack(t)
    depth, i = 0, view["struct_start"]
    while i < len(t):
        depth += (t[i] == "{") - (t[i] == "}")
        i += 1
        if depth == 0 and t[i - 1] == "}":
            break
    end = (t.find(";", i) + 1) or i
    uses = 0
    for m in re.finditer(r"\b(?:" + "|".join(re.escape(n) for n in names) + r")\b", t):
        if view["struct_start"] <= m.start() < end:
            continue            # its own definition (and the `} Name;` that closes it)
        uses += 1
        if arm_kind(at(m.start())) != "retail":
            return False
    return uses > 0


def unused_view(texts, view):
    """no file of the scan names the view's type outside its own definition (a leftover declaration)"""
    names = [n for n in view["aliases"] + [view["tag"]] if n]
    if not names:
        return False
    own = strip_comments(texts[view["file"]])
    i, depth = view["struct_start"], 0
    while i < len(own):
        depth += (own[i] == "{") - (own[i] == "}")
        i += 1
        if depth == 0 and own[i - 1] == "}":
            break
    end = (own.find(";", i) + 1) or i
    inside = collections.Counter(re.findall(r"[A-Za-z_]\w*", own[view["struct_start"]:end]))
    for n in names:
        total = sum(tokens(tx).get(n, 0) for tx in texts.values())
        if total - inside.get(n, 0) > 0:
            return False
    return True


def host_branch_aliases(text, view):
    """the `#else` arm of the branch the view sits in names the view's type again (`typedef Car SoundObject;`)"""
    names = [n for n in view["aliases"] + [view["tag"]] if n]
    if not names:
        return False
    t = strip_comments(text)
    tail = t[view["struct_start"]:]
    m = re.search(r"^[ \t]*#[ \t]*(?:else|elif)\b", tail, flags=re.M)
    if m is None:
        return False
    arm = tail[m.end():]
    e = re.search(r"^[ \t]*#[ \t]*endif\b", arm, flags=re.M)
    arm = arm[:e.start()] if e else arm
    return any(re.search(r"\b" + re.escape(n) + r"\b", arm) for n in names)


# ---------------------------------------------------------------------------------------------------------------------------------
# libclang results: records, links, flows
# ---------------------------------------------------------------------------------------------------------------------------------
def jobs_for(files, port):
    """the jobs of sibview_audit.main, flag for flag and in its order (the scan cache entry is keyed by them: another order parses the whole tree
    again); only a `*_regional.c` file differs, it is parsed with the GFZP01 defines"""
    jobs = []
    for f in files:
        p = ROOT / f
        if not p.exists() or p.suffix != ".c":
            continue
        ver = "GFZP01" if f.endswith("_regional.c") else "GFZE01"
        common = portflags.clang_front(port) + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"),
                                                "-I", str(port / "build/probe/include"), *portflags.version_defines(ver),
                                                "-ferror-limit=0", "-w"]
        inc = ["-I", str(p.parent)]
        jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc))
    return jobs


def scan(jobs, njobs):
    if njobs <= 1 or len(jobs) <= 1:
        it, pool = map(sibview_scan.per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(sibview_scan.per_file, jobs, chunksize=2)
    out = []
    try:
        for r in it:
            if r.get("error"):
                print("extract error %s: %s" % (r["path"], r["error"]), file=sys.stderr)
                continue
            out.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    return out


class World:
    def __init__(self, results):
        self.recs, self.flows, self.acc, _raws, _ptrt = V.load(results)
        self.adj = collections.defaultdict(set)
        for r in results:
            for a, b in r.get("links", ()):
                self.adj[a].add(b)
                self.adj[b].add(a)
        for (vrid, trid), sites in self.flows.items():
            if vrid in self.recs and trid in self.recs and any(s[0] == 0 and s[1] == 0 for s in sites):
                self.adj[vrid].add(trid)
                self.adj[trid].add(vrid)
        self.fan = {n: sum(1 for x in s if x in self.recs) for n, s in self.adj.items() if n.startswith("@")}
        self.byfile = collections.defaultdict(list)
        self.byname = collections.defaultdict(list)
        for r in self.recs.values():
            self.byfile[r.file].append(r)

    def find(self, v):
        """the records of the parse that are the view v (same file, the tag/alias name or the line of its `struct`)"""
        names = {n for n in v["aliases"] + [v["tag"]] if n}
        out = [r for r in self.byfile.get(v["file"], []) if r.name in names or r.name.endswith("::" + v["tag"])]
        if not out:
            out = [r for r in self.byfile.get(v["file"], []) if r.line and abs(r.line - v["line"]) <= 1 and r.rsize >= v["prefix"]]
        return [r for r in out if r.rsize >= v["prefix"]]

    def reach(self, rid, fan, limit=4):
        """{record id: (hops, chain)} of the records joined to rid by flows and slots. A slot that more than `fan` records join is a
        generic accessor (`fn_1_46B4:1`, a heap free): its records are reported (the accessor of a widely used record is the
        dangerous case, M-150) but it is not walked through, or every record of the tree would be one hop from every other"""
        seen = {rid: (0, [rid])}
        frontier = [rid]
        for d in range(1, limit + 1):
            nxt = []
            for x in frontier:
                if x.startswith("@") and self.fan.get(x, 0) > fan and d > 2:
                    continue
                for y in self.adj.get(x, ()):
                    if y in seen:
                        continue
                    if x != rid and x.startswith("@") and self.fan.get(x, 0) > fan:
                        # reached through a generic slot: report, do not expand
                        seen[y] = (d, seen[x][1] + [y])
                        continue
                    seen[y] = (d, seen[x][1] + [y])
                    nxt.append(y)
            frontier = nxt
        return {k: v for k, v in seen.items() if k in self.recs and k != rid}


def prefix_record(rec):
    """the record starts with a byte array of >= MINPAD: a retail view with a name, not a layout of its own"""
    return any(r and r[0] == 0 and r[2] == "b" and r[1] >= MINPAD for _p, r, _h in rec.leaves)


def viewlike(rec, P):
    """the record is itself a byte-prefix view at P: the bytes right before the leaf at P are a byte array of >= MINPAD (it agrees with the
    view because it was written to, not because it is the object)"""
    for p, r, h in rec.leaves:
        if r and r[2] == "b" and r[1] >= MINPAD and r[0] + r[1] == P:
            return True
    return False


def leaf_of(rec, member):
    """(retail, host) leaf triples of the pointer member of a view record: the member itself or its first element"""
    for p, r, h in rec.leaves:
        if p == member or p.startswith(member + "[") or p.startswith(member + "."):
            return p, r, h
    return None


def scalar_row(world, v, recs, fan, row):
    if v["arm"] == "retail" or not recs:
        return None
    rec = recs[0]
    lf = leaf_of(rec, v["member"])
    if lf is None or lf[1] is None or lf[2] is None:
        return None
    _p, rr, hh = lf
    P, Vh = rr[0], hh[0]
    ev, anchors = [], []
    for rid, (hops, chain) in world.reach(rec.rid, fan).items():
        r2 = world.recs[rid]
        x = r2.rleaf(P)
        if x is not None and x[0] == P and x[4] is not None and x[1] == rr[1] and x[2] == rr[2] and x[4][0] == Vh and not prefix_record(r2):
            anchors.append(hops)
        if x is None or x[0] != P or x[4] is None or x[1] != rr[1] or x[2] != rr[2] or x[4][0] == Vh:
            continue
        slots = [world.fan.get(c, 0) for c in chain if c.startswith("@")]
        if prefix_record(r2) or any(f > fan for f in slots) or (hops > 2 and any(f > SCALAR_FAN for f in slots)):
            continue
        if any(c in world.recs and world.recs[c].rsize < MINPAD * 2 for c in chain[1:-1]):
            continue        # a chain through a small record (Vec3) joins unrelated objects
        ev.append(dict(rec=r2.name, rfile=r2.file, member=x[3], retail=x[0], host=x[4][0], hops=hops, generic=False,
                       chain=[c if c.startswith("@") else c.split(":")[-1] for c in chain]))
    if not ev or not world.acc.get((rec.rid, V.top(lf[0]))):
        return None         # nothing links it, or nothing reads the member through this view
    ev.sort(key=lambda e: (e["hops"], e["rec"]))
    if anchors and min(anchors) <= ev[0]["hops"]:
        return None         # a joined record of its own layout agrees with the view at least as near
    row.update(retail=P, host=Vh, size_retail=rr[1], size_host=hh[1], rid=rec.rid, evidence=ev, same=[], alts=[], scalar=True,
               rank="proved" if ev[0]["hops"] <= 2 else "likely")
    return row


def evaluate(world, views, fan, texts):
    rows = []
    for v in views:
        view = v["aliases"][0] if v["aliases"] else (v["tag"] or "anon@" + v["member"])
        row = dict(file=v["file"], line=v["line"], view=view, member=v["member"], prefix=v["prefix"], arm=v["arm"], decl=v["decl"])
        recs = world.find(v)
        if v["scalar"]:
            # prefix + a scalar member: a row only when a linked record puts the same kind of member at retail P and another host offset
            # (the second view of fn_1_A2E5C: `u8 unk_0[0x6C0]; s16 unk_6C0` over the machine's three part records)
            r = scalar_row(world, v, recs, fan, row)
            if r is not None:
                rows.append(r)
            continue
        if v["arm"] == "retail" and host_branch_aliases(texts[v["file"]], v):
            row.update(rank="aliased", why_tool="the other arm names the type again (host alias of the real type)")
            rows.append(row)
            continue
        if v["arm"] == "retail":
            row.update(rank="retailonly", why_tool="only compiled under MWCC / the retail layout: the host never sees the view")
            rows.append(row)
            continue
        if v["selected"]:
            row.update(rank="selected", why_tool="the member list itself is chosen by FZGX_RETAIL_LAYOUT / __MWERKS__ inside the struct")
            rows.append(row)
            continue
        if unused_view(texts, v):
            row.update(rank="unused", why_tool="no file names the view's type outside its definition")
            rows.append(row)
            continue
        if v["arm"] == "" and only_retail_uses(texts[v["file"]], v):
            row.update(rank="retailonly", why_tool="every use of the view is in a MWCC-only arm")
            rows.append(row)
            continue
        if not recs and v["member"] not in accessed_members(texts):
            row.update(rank="unread", why_tool="no `.member` / `->member` of that name in the scan: the member is declared and never accessed")
            rows.append(row)
            continue
        if not recs:
            row.update(rank="open", why_tool="no record in the parse (nothing casts to it or passes it)", evidence=[])
            rows.append(row)
            continue
        rec = recs[0]
        lf = leaf_of(rec, v["member"])
        if lf is None or lf[1] is None or lf[2] is None:
            row.update(rank="open", why_tool="member has no retail/host leaf (layout-selected or a union)")
            rows.append(row)
            continue
        _p, rr, hh = lf
        if not world.acc.get((rec.rid, V.top(lf[0]))):
            row.update(rank="unread", why_tool="no code reads, writes or takes the address of the member through this view", retail=rr[0], host=hh[0])
            rows.append(row)
            continue
        P, Vh = rr[0], hh[0]
        row.update(retail=P, host=Vh, size_retail=rr[1], size_host=hh[1], rid=rec.rid)
        ev, same = [], []
        for rid, (hops, chain) in world.reach(rec.rid, fan).items():
            r2 = world.recs[rid]
            x = r2.rleaf(P)
            if x is None or x[0] != P or x[4] is None or x[1] != rr[1] or x[2] not in ("p", "i"):
                continue
            if x[4][0] != Vh:
                ev.append(dict(rec=r2.name, rfile=r2.file, member=x[3], retail=x[0], host=x[4][0], hops=hops,
                               generic=any(c.startswith("@") and world.fan.get(c, 0) > fan for c in chain),
                               chain=[c if c.startswith("@") else c.split(":")[-1] for c in chain]))
            else:
                same.append(dict(rec=r2.name, rfile=r2.file, member=x[3], host=x[4][0], hops=hops, view=viewlike(r2, P)))
        ev.sort(key=lambda e: (e["hops"], e["rec"]))
        row["alts"] = alt_records(world, P, Vh, rr[1], rec.rid)
        row["evidence"] = ev
        row["same"] = same
        anchors = [s for s in same if not s["view"]]
        if ev and anchors and min(s["hops"] for s in anchors) < ev[0]["hops"]:
            # a nearer joined record agrees with the view: the farther disagreement is a chain through a shared function, not the object
            row["rank"] = "same"
            row["far_evidence"] = ev[:2]
        elif ev:
            solid = [e for e in ev if not e["generic"]]
            if solid:
                row["rank"] = "proved" if solid[0]["hops"] <= 2 else "likely"
            else:
                row["rank"] = "generic"
        elif anchors:
            row["rank"] = "same"
        elif same:
            row["rank"] = "sameview"
        elif P != Vh:
            row["rank"] = "shift"
        else:
            row["rank"] = "name"
            row["name_hits"] = name_hits(world, v["member"], P, Vh, rec.rid)
            if not row["name_hits"]:
                row["rank"] = "open"
        if row["rank"] in ("open", "name", "shift", "sameview", "generic") and not row["alts"]:
            row["rank"] = "nowiden"
        rows.append(row)
    return rows


def alt_records(world, P, Vh, size, own):
    """records of the tree that put a pointer (or a 4-byte integer) at retail P and another offset on the host: the objects the view
    could be laid over if it reached one through a `void *`. Empty: every such record agrees with the view, whatever the object is"""
    out = {}
    for rid, r in world.recs.items():
        if rid == own:
            continue
        x = r.rleaf(P)
        if x is None or x[0] != P or x[4] is None or x[1] != size or x[4][0] == Vh:
            continue
        if not (x[2] == "p" or (x[2] == "i" and x[4][1] == 8)) or prefix_record(r) or viewlike(r, P):
            continue        # not a pointer on the host, or a view itself (it agrees with a view by construction, it is not the object)
        out.setdefault(r.name, "%s.%s host 0x%X (%s)" % (r.name, x[3], x[4][0], r.file))
    return sorted(out.values())


def name_hits(world, member, P, Vh, own):
    out = []
    for rid, r in world.recs.items():
        if rid == own:
            continue
        for p, rr, hh in r.leaves:
            if p == member and rr and hh and rr[0] == P and hh[0] != Vh and rr[2] in ("p", "i"):
                out.append("%s.%s retail 0x%X host 0x%X (%s)" % (r.name, p, rr[0], hh[0], r.file))
                break
    return sorted(out)[:6]


def as_list(x):
    return x if isinstance(x, list) else [x]


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for t in out:
        if not t.get("why") or not t.get("file") or t.get("verdict") not in ("safe", "real", "unknown"):
            raise SystemExit("shadowpad_triage: every entry needs `file`, `why` and a verdict safe|real|unknown: %r" % (t,))
    return out


def triage_of(row, triage):
    for t in triage:
        if not fnmatch.fnmatch(row["file"], t["file"]):
            continue
        if t.get("view") and row["view"] not in as_list(t["view"]):
            continue
        if t.get("member") and row["member"] not in as_list(t["member"]):
            continue
        return t
    return None


REGIONAL_RE = re.compile(r"(?:_(?:pal|jp)\w*?)?(?:_r\d+)?_regional\.c$|/regional/(\w+?)(?:_r\d+)?\.c$")


def usa_twin(path):
    """The USA file a PAL/JP fragment is cut from: `x_palNN_regional.c` -> `x.c`, `dir/regional/x_rN.c` -> `dir/x.c`."""
    m = REGIONAL_RE.search(path)
    if not m:
        return None
    if m.group(1):
        return path[:m.start()] + "/" + m.group(1) + ".c"
    return path[:m.start()] + ".c"


def twin_triage(rows):
    """r820: a PAL/JP fragment is cut from the USA text, so a view it copies keeps the verdict of its USA row when that row is
    triaged `safe` for the same view and member, the declarations agree (byte prefix and member declaration), and the retail/host
    offsets the audit measured agree wherever both rows have them (a fragment that no record of its parse links to has none). The
    `why` of the USA entry (object, owner, callers) then holds for the fragment's functions, which are the PAL variants of the USA
    ones."""
    safe = {(r["file"], r["view"], r["member"], r.get("prefix"), r.get("decl")): r
            for r in rows if r["rank"] == "triaged" and r.get("verdict") == "safe"}
    for r in rows:
        if r["rank"] == "triaged" or r["sev"] == "info":
            continue
        u = usa_twin(r["file"])
        t = u and safe.get((u, r["view"], r["member"], r.get("prefix"), r.get("decl")))
        if t and all(r.get(k) in (None, t.get(k)) or t.get(k) is None for k in ("retail", "host")):
            r["verdict"], r["why"] = "safe", "PAL/JP text of %s, same view and declarations (and retail/host offsets where measured): %s" % (u, t["why"])
            r["was"], r["rank"], r["sev"] = r["rank"], "triaged", SEV["triaged"]


def key_of(r):
    return "P-shadow|%s|%s.%s" % (r["file"], r["view"], r["member"])


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")     # not resolved: the flags (and the cache key) must equal sibview_audit.main's
    valued = {"--only", "--jobs", "--json", "--md", "--triage", "--port", "--fan", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    fan = int(opt("--fan", FAN))
    explicit = [str(Path(a).resolve().relative_to(ROOT)) if Path(a).is_absolute() else a for a in explicit]
    files = source_list([] if opt("--from-raw") else explicit)     # with --from-raw the explicit files are parsed again, the whole tree is still read
    if "--no-regional" in sys.argv:
        files = [f for f in files if not f.endswith("_regional.c")]
    texts, views = {}, []
    for f in files:
        try:
            texts[f] = (ROOT / f).read_text("utf-8", "replace")
        except OSError:
            continue
        views += find_views(f, texts[f])
    results = []
    if opt("--from-raw"):
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
        redo = {f for f in explicit}
        results = [r for r in results if r["path"] not in redo]
        scan_files = [f for f in files if f in redo or (f.endswith("_regional.c") and f not in {r["path"] for r in results})]
    else:
        scan_files = sorted({f for f in C.source_files([], data=True)} | {f for f in files if f.endswith("_regional.c")}) \
            if not explicit else files
        if "--no-regional" in sys.argv:
            scan_files = [f for f in scan_files if not f.endswith("_regional.c")]
    results += scan(jobs_for(scan_files, port), int(opt("--jobs", os.cpu_count() or 1)))
    if opt("--raw"):
        Path(opt("--raw")).write_bytes(pickle.dumps(results))
    world = World(results)
    rows = evaluate(world, views, fan, texts)
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", TRIAGE))
    for r in rows:
        r["key"] = key_of(r)
        t = triage_of(r, triage)
        if t:
            r["verdict"], r["why"] = t["verdict"], t["why"]
            if t["verdict"] == "safe":
                r["was"], r["rank"] = r["rank"], "triaged"
        r["sev"] = SEV[r["rank"]]
    twin_triage(rows)
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["view"] or only in r["member"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["file"], r["view"], r["member"]))
    show_all = "--all" in sys.argv or only
    for r in rows:
        if not (show_all or r["sev"] in ("high", "med", "low")):
            continue
        extra = ""
        if r.get("evidence"):
            e = r["evidence"][0]
            extra = " | %s.%s retail 0x%X host 0x%X (%d hops: %s)" % (e["rec"], e["member"], e["retail"], e["host"], e["hops"], " > ".join(e["chain"]))
        elif r.get("name_hits"):
            extra = " | name: " + "; ".join(r["name_hits"][:2])
        elif r.get("why_tool"):
            extra = " | " + r["why_tool"]
        loc = "retail 0x%X host 0x%X" % (r["retail"], r["host"]) if "retail" in r else "-"
        print("%-4s %-8s %s:%d %s.%s [%s]%s%s" % (r["sev"].upper(), r["rank"], r["file"], r["line"], r["view"], r["member"], loc, extra,
                                                   (" | " + r.get("verdict", "") + ": " + r["why"]) if r.get("why") else ""))
    cnt = collections.Counter(r["rank"] for r in rows)
    print("views %d: %s" % (len(rows), ", ".join("%s %d" % (k, cnt[k]) for k in sorted(cnt, key=RANKORDER.get))))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# shadowpad_audit (tools/portable/shadowpad_audit.py)", ""]
        md += ["- %s: %d" % (k, cnt[k]) for k in sorted(cnt, key=RANKORDER.get)]
        md += ["", "| sev | rank | view | member | retail | host | evidence |", "|---|---|---|---|---|---|---|"]
        for r in rows:
            e = r.get("evidence") or []
            md.append("| %s | %s | %s:%s | %s | %s | %s | %s |" % (
                r["sev"], r["rank"], r["file"], r["view"], r["member"], hex(r["retail"]) if "retail" in r else "",
                hex(r["host"]) if "host" in r else "", ("%s.%s host 0x%X" % (e[0]["rec"], e[0]["member"], e[0]["host"])) if e else ""))
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    if "--check" in sys.argv and any(r["sev"] in ("high", "med") for r in rows):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
