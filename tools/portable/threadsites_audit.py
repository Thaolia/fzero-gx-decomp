#!/usr/bin/env python3
"""Life cycle of the OS threads of the game: who creates one, from where, and what bounds their number (r340).

The port gives every `OSCreateThread` a host thread. Retail runs on one CPU with a fixed set of OSThread objects: a creator
that runs at an unbounded rate (an ARQ, DVD, AI, VI, SI, alarm callback) is safe only because something keeps the number of
live threads down. `fn_1_106D30` (the ARQ callback of the starting gantry) is the example: a state word is tested (`!= 2`),
reset to 0 right before `OSCreateThread`, and only the thread (`fn_1_106CAC`) writes it back; the port made one detached
pthread per call and ran out of memory after about sixty. `imgaddr_audit.py` T-thread lists the `OSCreateThread` sites,
nothing modelled their frequency or their bound.

One libclang pass per translation unit (aarch64 host parse), then a tree-wide call graph built in `main`:

  sites      every call of OSCreateThread / OSResumeThread / OSCancelThread / OSJoinThread / OSExitThread / OSSuspendThread /
             OSDetachThread outside the OS library itself (src/dol/os/OSThread.c defines them): creator function and file,
             thread object (arg 0: a global, a field of a global, a local, a parameter), thread entry (arg 1 of OSCreateThread
             when it names a function), whether the call sits in a loop.
  callbacks  the roots of the call graph that the hardware or an SDK service runs at a rate the game does not control: a function
             designator passed to a parameter whose type name ends in Callback/Handler/Hook/Cb (ARQCallback, DVDCallback,
             AIDCallback, VIRetraceCallback, OSAlarmHandler, SIPollingHandler...), also through a function parameter that
             a wrapper forwards to one (fixed point), and a function assigned to a member named *callback*/*cb*/*handler*.
             A site is `callback-reachable` when its creator is a root or reachable from one through direct calls (the chain is
             printed). Not followed: calls through function pointers and tables.
  bound      what limits the threads alive at one time, from the creator's conditions (those enclosing the site and the early
             exits before it) and the writes of the thread entry and its callees (three levels):
               full     a variable is tested in the creator and written in the creator (a once flag or a reference count,
                        reset by the thread entry as in `fn_1_106D30`, or by a teardown), or the creator tests
                        `OSIsThreadTerminated/Suspended/OSGetThreadState` of the object;
               partial  a variable the thread entry writes is only tested in the creator, or only written there (a flag set and never
                        tested, or tested and never set here);
               none     nothing the thread entry writes limits the creator.

Ranks (HIGH = proved, MED = likely, LOW = coincidence):
  proved       OSCreateThread in a callback-reachable creator with bound none: an unbounded number of host threads.
  likely       OSCreateThread callback-reachable with a partial bound, or in a loop with bound none (no callback reached).
  triaged      listed in tools/portable/threadsites_triage.json ([{file, fn?, api?, why}], `why` mandatory).
  coincidence  every other site (fully bounded, init time, Resume/Cancel/Join/Exit/Suspend of an existing object).
Keys are stable (`api|file|fn|object|entry`, no line numbers).

  python3 tools/portable/threadsites_audit.py [--only SUBSTR] [--all] [--jobs N] [--json OUT] [--md OUT]
        [--triage F | --no-triage] [--no-scan-cache] [--rev REV]

`--all` lists the coincidence rows too (the table of every thread site). Not handled: a thread created through a function
pointer or a table, a bound kept in another function (a counter in the caller), a thread entry reached only by pointer.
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
    rev = opt("--rev")
    if not rev or os.environ.get("THREADSITES_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="threadsites_rev_")).resolve()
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
    env = dict(os.environ, THREADSITES_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "threadsites_triage.json")]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402
from idxunder_audit import exits, kids, op_of, ref_key, refs_of, text  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
sys.setrecursionlimit(20000)

THREAD_APIS = {"OSCreateThread", "OSResumeThread", "OSCancelThread", "OSJoinThread", "OSExitThread", "OSSuspendThread",
               "OSDetachThread"}
STATE_TESTS = {"OSIsThreadTerminated", "OSIsThreadSuspended", "OSGetThreadState"}
CBTYPE = re.compile(r"(Callback|Handler|Hook|Cb)$")
CBMEMBER = re.compile(r"callback|(^|_)cb($|_)|handler", re.I)
CLASSES = [("ARQ", r"ARQ"), ("DVD", r"DVD"), ("AI/AX", r"^AI|^AX|^AID"), ("VI", r"^VI|Retrace"), ("SI/PAD", r"^SI|^PAD"),
           ("alarm", r"Alarm"), ("CARD", r"CARD"), ("GX", r"^GX"), ("EXI/DSP", r"^EXI|^DSP")]
EXCLUDE_FILES = {"src/dol/os/OSThread.c"}      # the library that implements the thread calls


def norm(s):
    return re.sub(r"\s+", "", s)


def is_fnptr(t):
    c = t.get_canonical()
    return c.kind == TK.POINTER and c.get_pointee().get_canonical().kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO)


def fn_designator(e):
    """name of the function an expression designates (through casts and `&`), or ('parm', index) for a function-pointer
    parameter of the enclosing function, else None"""
    for _ in range(8):
        e = strip(e)
        if e is None:
            return None
        if e.kind == K.CSTYLE_CAST_EXPR:
            ks = kids(e)
            e = ks[-1] if ks else None
        elif e.kind == K.UNARY_OPERATOR and next((t.spelling for t in e.get_tokens()), "") == "&":
            ks = kids(e)
            e = ks[0] if ks else None
        else:
            break
    if e is None:
        return None
    if e.kind == K.DECL_REF_EXPR and e.referenced is not None:
        if e.referenced.kind == K.FUNCTION_DECL:
            return ("fn", e.spelling)
        if e.referenced.kind == K.PARM_DECL and is_fnptr(e.referenced.type):
            return ("parm", e.spelling)
    return None


def wkey(e):
    """the variable or member an lvalue writes (the first named reference inside it), as ref_key"""
    for n in e.walk_preorder():
        if n.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            k = ref_key(n)
            if k:
                return k
    return None


def obj_of(e):
    """(text, kind) of a thread object expression"""
    e0 = e
    for _ in range(8):
        e = strip(e)
        if e is None:
            break
        if e.kind == K.CSTYLE_CAST_EXPR:
            ks = kids(e)
            e = ks[-1] if ks else None
        elif e.kind == K.UNARY_OPERATOR and next((t.spelling for t in e.get_tokens()), "") == "&":
            ks = kids(e)
            e = ks[0] if ks else None
        else:
            break
    if e is None:
        return text(e0, 60), "other"
    root = None
    for n in e.walk_preorder():
        if n.kind == K.DECL_REF_EXPR and n.referenced is not None and n.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
            root = n.referenced
            break
    if root is None:
        return text(e, 60), "other"
    if root.kind == K.PARM_DECL:
        kind = "param"
    elif root.semantic_parent is not None and root.semantic_parent.kind == K.FUNCTION_DECL:
        kind = "local"
    else:
        kind = "global"
    if e.kind == K.MEMBER_REF_EXPR and kind == "global":
        kind = "global field"
    return text(e, 60), kind


def per_file(tu, path):
    res = dict(funcs={}, calls=[], roots=[], errors=sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error))
    for top in tu.cursor.get_children():
        if top.kind != K.FUNCTION_DECL or not top.is_definition():
            continue
        f = top.location.file
        fp = C.rel(f.name) if f else None
        if fp is None or not (fp.startswith("src/") or fp.startswith("include/")):
            continue
        if fp.startswith("include/") and C.generated_header(fp):
            continue
        body = next((c for c in top.get_children() if c.kind == K.COMPOUND_STMT), None)
        if body is None:
            continue
        name = top.spelling
        parms = [p.spelling for p in top.get_arguments()]
        info = res["funcs"].setdefault(name, dict(file=fp, line=top.location.line, calls=set(), writes=set(), sites=[]))

        def site(n, api, guards, loop):
            args = list(n.get_arguments())
            ot, ok = obj_of(args[0]) if args else ("", "other")
            entry = None
            if api == "OSCreateThread" and len(args) > 1:
                d = fn_designator(args[1])
                entry = d[1] if d and d[0] == "fn" else None
            st = {x for x in guards if x.startswith("ts:")}
            info["sites"].append(dict(api=api, line=n.location.line, obj=ot, objkind=ok, entry=entry,
                                      guards=sorted(x for x in guards if not x.startswith("ts:")),
                                      state=norm(ot) in {x[3:] for x in st}, loop=loop))

        def call(n, guards, loop):
            callee = n.spelling
            ref = n.referenced
            if not callee:
                return
            info["calls"].add(callee)
            if callee in THREAD_APIS:
                site(n, callee, guards, loop)
                return
            ptypes = [a.type for a in ref.get_arguments()] if ref is not None and ref.kind == K.FUNCTION_DECL else []
            for i, a in enumerate(n.get_arguments()):
                d = fn_designator(a)
                if d is None:
                    continue
                tname = ptypes[i].spelling if i < len(ptypes) else ""
                fnp = i < len(ptypes) and is_fnptr(ptypes[i])
                res["calls"].append(dict(caller=name, callee=callee, idx=i, desc=list(d), tname=tname, fnptr=fnp,
                                         parm=(parms.index(d[1]) if d[0] == "parm" and d[1] in parms else -1),
                                         file=fp, line=n.location.line))

        def cond_keys(c):
            ks = set(refs_of(c))
            for n in c.walk_preorder():
                if n.kind == K.CALL_EXPR and n.spelling in STATE_TESTS:
                    a = list(n.get_arguments())
                    if a:
                        ks.add("ts:" + norm(obj_of(a[0])[0]))
            return ks

        def walk(n, guards, loop):
            k = n.kind
            if k == K.CALL_EXPR:
                call(n, guards, loop)
            elif k == K.BINARY_OPERATOR:
                o = op_of(n)
                b = kids(n)
                if o in ("Assign", "AddAssign", "SubAssign", "OrAssign", "AndAssign", "XorAssign") and len(b) == 2:
                    wk = wkey(b[0])
                    if wk:
                        info["writes"].add(wk)
                    lhs = strip(b[0])
                    d = fn_designator(b[1])
                    if o == "Assign" and d and d[0] == "fn" and lhs is not None and lhs.kind == K.MEMBER_REF_EXPR \
                            and CBMEMBER.search(lhs.spelling):
                        res["roots"].append(dict(fn=d[1], via="member " + lhs.spelling, file=fp, line=n.location.line))
            elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
                b = kids(n)
                if b:
                    wk = wkey(b[0])
                    if wk:
                        info["writes"].add(wk)
            elif k == K.UNARY_OPERATOR:
                toks = [t.spelling for t in n.get_tokens()]
                if toks and ("++" in (toks[0], toks[-1]) or "--" in (toks[0], toks[-1])):
                    b = kids(n)
                    wk = wkey(b[0]) if b else None
                    if wk:
                        info["writes"].add(wk)
            ks = kids(n)
            if k in (K.IF_STMT, K.CONDITIONAL_OPERATOR) and ks:
                walk(ks[0], guards, loop)
                g = guards | cond_keys(ks[0])
                for c in ks[1:]:
                    walk(c, g, loop)
            elif k in (K.WHILE_STMT, K.SWITCH_STMT) and ks:
                walk(ks[0], guards, loop)
                g = guards | cond_keys(ks[0])
                for c in ks[1:]:
                    walk(c, g, loop or k == K.WHILE_STMT)
            elif k == K.DO_STMT and ks:
                g = guards | cond_keys(ks[-1])
                for c in ks:
                    walk(c, g, True)
            elif k == K.FOR_STMT and ks:
                g = set(guards)
                for c in ks[:-1]:
                    g |= cond_keys(c)
                    walk(c, guards, loop)
                walk(ks[-1], frozenset(g), True)
            elif k == K.BINARY_OPERATOR and op_of(n) in ("LAnd", "LOr") and len(ks) == 2:
                walk(ks[0], guards, loop)
                walk(ks[1], guards | cond_keys(ks[0]), loop)
            elif k == K.COMPOUND_STMT:
                cur = guards
                for c in ks:
                    walk(c, cur, loop)
                    if c.kind == K.IF_STMT:
                        ik = kids(c)
                        if len(ik) >= 2 and (exits(ik[1]) or (len(ik) == 3 and exits(ik[2]))):
                            cur = cur | cond_keys(ik[0])
                        elif any(x.kind == K.GOTO_STMT for x in c.walk_preorder()):
                            # `if (a) { if (b) goto work; } return; work: create();`: the label is reached only through
                            # the conditions on the way to the goto
                            for x in c.walk_preorder():
                                if x.kind == K.IF_STMT and kids(x):
                                    cur = cur | cond_keys(kids(x)[0])
            else:
                for c in ks:
                    walk(c, guards, loop)

        walk(body, frozenset(), False)
    return res


def reach(calls, roots, wrappers):
    """-> {function: (root, via, parent)} for every function reachable from a root through direct calls"""
    seen = {}
    queue = collections.deque()
    for r in roots:
        if r["fn"] not in seen:
            seen[r["fn"]] = (r["fn"], r["via"], None)
            queue.append(r["fn"])
    while queue:
        f = queue.popleft()
        for g in calls.get(f, ()):
            if g not in seen:
                seen[g] = (seen[f][0], seen[f][1], f)
                queue.append(g)
    return seen


def closure(calls, start, depth=3):
    out, front = {start}, {start}
    for _ in range(depth):
        nxt = set()
        for f in front:
            nxt |= calls.get(f, set())
        front = nxt - out
        out |= nxt
    return out


def klass(via):
    for name, rx in CLASSES:
        if re.search(rx, via):
            return name
    return "callback"


def chain(seen, fn):
    out = []
    while fn is not None and len(out) < 8:
        out.append(fn)
        fn = seen[fn][2]
    return list(reversed(out))


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = explicit or source_files([], data=True)       # explicit files: a partial call graph, for a quick look
    results = list(scan(files, per_file, label="files", cache=True))
    errors = sum(r["errors"] for r in results)
    funcs, callsites, roots = {}, [], []
    for r in results:
        for n, i in r["funcs"].items():
            o = funcs.get(n)
            if o is None:
                funcs[n] = i
            else:                                  # an inline function seen in several translation units
                o["calls"] |= i["calls"]
                o["writes"] |= i["writes"]
                if not o["sites"]:
                    o["sites"] = i["sites"]
        callsites += r["calls"]
        roots += r["roots"]
    calls = {n: i["calls"] for n, i in funcs.items()}
    # registration: a callee's parameter whose type name says callback, then every function that forwards its own
    # function-pointer parameter to one (fixed point)
    reg = collections.defaultdict(set)
    for c in callsites:
        if c["fnptr"] and CBTYPE.search(c["tname"]) or (c["fnptr"] and CBMEMBER.search(c["tname"])):
            reg[c["callee"]].add(c["idx"])
    changed = True
    while changed:
        changed = False
        for c in callsites:
            if c["desc"][0] == "parm" and c["idx"] in reg.get(c["callee"], ()) and c["parm"] >= 0 \
                    and c["parm"] not in reg[c["caller"]]:
                reg[c["caller"]].add(c["parm"])
                changed = True
    for c in callsites:
        if c["desc"][0] == "fn" and c["idx"] in reg.get(c["callee"], ()):
            roots.append(dict(fn=c["desc"][1], via=c["callee"], file=c["file"], line=c["line"]))
    seen = reach(calls, roots, reg)
    rows = []
    for fname, i in funcs.items():
        if i["file"] in EXCLUDE_FILES:
            continue
        for s in i["sites"]:
            cb = seen.get(fname)
            full = part = False
            if s["api"] == "OSCreateThread" and s["entry"] and s["entry"] in funcs:
                wentry = set()
                for g in closure(calls, s["entry"]):
                    wentry |= funcs[g]["writes"] if g in funcs else set()
                guards = set(s["guards"])
                # tested and written in the creator: a once flag or a reference count (`if (init_level == 0) { ...create...;
                # init_level++; }`), reset by the thread (fn_1_106D30) or by a teardown function
                full = bool(guards & i["writes"]) or s["state"]
                part = bool(guards & wentry) or bool(i["writes"] & wentry)
            elif s["api"] == "OSCreateThread":
                full = s["state"]
            bound = "full" if full else "partial" if part else "none"
            if s["api"] != "OSCreateThread":
                rank, why = "coincidence", "%s of an existing object" % s["api"]
            elif cb and bound == "none":
                rank, why = "proved", "created from a callback with nothing limiting the live threads"
            elif cb and bound == "partial":
                rank, why = "likely", "created from a callback; a variable the thread writes is tested or set here, not both"
            elif cb:
                rank, why = "coincidence", "created from a callback, bounded by a variable (or a thread-state test)"
            elif s["loop"] and bound == "none":
                rank, why = "likely", "created in a loop with nothing limiting the live threads"
            else:
                rank, why = "coincidence", "not callback-reachable (init time or bounded)"
            key = "%s|%s|%s|%s|%s" % (s["api"], i["file"], fname, s["obj"], s["entry"] or "")
            via = ""
            if cb:
                via = "%s: %s" % (klass(cb[1]), " -> ".join(chain(seen, fname)) + " (registered via %s)" % cb[1])
            rows.append(dict(check="T-" + s["api"][2:].replace("Thread", "").lower(), rank=rank, file=i["file"],
                             line=s["line"], fn=fname, api=s["api"], obj=s["obj"], objkind=s["objkind"], entry=s["entry"],
                             cb=bool(cb), cbclass=klass(cb[1]) if cb else "", via=cb[1] if cb else "", chain=chain(seen, fname) if cb else [],
                             bound=bound, loop=s["loop"], key=key, count=1,
                             msg="%s(%s) in %s: %s; callback-reachable: %s; bound: %s%s"
                                 % (s["api"], s["obj"], fname, why, via or "no", bound,
                                    (", entry %s" % s["entry"]) if s["entry"] else "")))
    merged = {}
    for r in rows:
        o = merged.get(r["key"])
        if o is None:
            merged[r["key"]] = r
        else:
            o["count"] += 1
    rows = list(merged.values())
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r["obj"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "threadsites_triage.json"))
    for r in rows:
        for t in triage:
            if fnmatch.fnmatch(r["file"], t["file"]) and t.get("fn", r["fn"]) == r["fn"] \
                    and t.get("api", r["api"]) == r["api"] and r["rank"] in ("proved", "likely"):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["api"] != "OSCreateThread", r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %-17s %s:%d %s: obj %s [%s] entry %s; cb %s; bound %s%s" % (
                r["rank"], r["api"], r["file"], r["line"], r["fn"], r["obj"], r["objkind"], r["entry"] or "-",
                (r["cbclass"] + ": " + " -> ".join(r["chain"]) + " (registered via " + r["via"] + ")") if r["cb"] else "no",
                r["bound"],
                " (x%d)" % r["count"] if r["count"] > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")))
    print("%d thread sites, %d callback roots (%d registering functions), %d functions reachable from a callback, "
          "libclang error diagnostics %d" % (len(rows), len(roots), len(reg), len(seen), errors))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows},
                                                  indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# threadsites_audit (tools/portable/threadsites_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        md += ["", "| rank | api | file:line | creator | object | entry | callback-reachable | bound |", "|---|---|---|---|---|---|---|---|"]
        md += ["| %s | %s | %s:%d | %s | %s | %s | %s | %s |" % (
            r["rank"], r["api"], r["file"], r["line"], r["fn"], r["obj"].replace("|", "\\|"), r["entry"] or "",
            (r["cbclass"] + ": " + " -> ".join(r["chain"])) if r["cb"] else "no", r["bound"]) for r in rows]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("threadsites_triage: every entry needs a `why`: %r" % (r,))
    return out


if __name__ == "__main__":
    main()
