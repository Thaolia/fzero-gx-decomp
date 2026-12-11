#!/usr/bin/env python3
"""Image addresses kept in slots narrower than 64 bits (the r265 console-only class), ranked by sink.

On the console the NRO's .text/.data/.rodata/.bss and its string literals sit above 4 GiB (0x24xxxxxxxx,
0x5cxxxxxxxx); Ryujinx loads the image at 0x8500000. The heap and the OS arena are above 4 GiB on both, and the
arena is already cut to a 32-bit handle by FZGX_MMU_HANDLE (0x80000000 + offset). So a pointer to a static
object, a function or a literal that is stored in a u32/s32/int/u16 (a cast, an `s32` result, a `u32` member, a
`u32` parameter) and later used as a pointer works on Ryujinx and crashes (or does nothing) on the console;
a cut *heap* pointer fails on both. FZGX_MMU_HANDLE of a non-arena pointer is correct (the port keeps it in a
64-entry table: os_mmu.c g_handle[], handle = 0xFFFF0000 + index), but the table is finite.

This audit is a layer over trunc_audit.py (its facts and its fixpoint solver, the same `--raw` pickle):

  A  image-origin rows of trunc_audit (T-roundtrip, T-narrow), classified by SINK
       fnptr    the cut pointer is a function, or lands in a callback/func/entry/handler slot
       string   a literal or a name/str/text/msg/path/fmt/label slot
       handle   a model/texture/gma/image/tpl/skeleton/object handle slot (read back through FZGX_MMU_ADDR)
       task     the argument of a task registration (fn_1_3F8C: `void *arg`, `void *func`)
       thread   an OSCreateThread entry/parameter
       result   the result of a (possibly indirect) call kept in a narrow integer: an opaque handle
       table    a global/array slot or a struct member of unknown role
       hw       a DMA/ARAM/DSP/GX/EXI/DI register or mail word: a bus address, not a host pointer (never a defect)
     rank:
       proved       T-roundtrip, origin image, not `mixed`, <= 2 hops: the cut value is converted back to a pointer
       likely       any other image T-roundtrip, or an image T-narrow (MED) whose sink is a function pointer,
                    string, handle, task or thread slot
       coincidence  LOW rows, `hw` sinks, `mixed` registers, T-narrow into a table/result with no read-back
       triaged      cleared by hand (tools/portable/imgaddr_triage.json: [{file, fn, why}], why mandatory)
  H  FZGX_MMU_HANDLE census (libclang): every call of fzgx_platform_mmu_handle with the provenance of its
       argument: image object, function, literal, stack, call result, parameter/pointer of unknown origin
       (a local that was assigned `&static[i]` is `ptr`: the count of static objects is a lower bound).
       Rows: H-loop (an image/stack/unknown pointer inside a loop: a handle per iteration fills the table when
       the pointers differ), H-stack (a handle of a stack object: dangling after the frame), H-indexed
       (`&static[i]`: one table entry per distinct index). The summary prints the distinct image objects that
       take a table slot against the table size (64).
  T  thread/task census: every OSCreateThread call (entry, argument, stack object, stack size, priority) and
       every fn_1_3F8C registration whose function or argument is an integer-typed expression (an explicit
       `(void *)` cast is a pointer; an `(uptr)` cast or a u32 variable is an integer).

  python3 tools/portable/imgaddr_audit.py [--only SUBSTR] [--jobs N] [--all] [--list] [--json OUT] [--md OUT]
        [--raw OUT.pickle | --from-raw IN.pickle] [--triage FILE | --no-triage] [FILE.c ...] [TREE.c=OLDCOPY.c ...]

--from-raw reads the pickle of `trunc_audit.py --raw` (the whole-tree parse takes minutes); TREE.c=OLDCOPY.c
scans OLDCOPY.c in place of TREE.c (validation on a pre-fix text). Rows are one per (check, file, function,
cut line), `--json` writes {"counts", "findings", "summary"} with file/line/fn/check/rank/sev/msg.

Validation (r265):
  git show 1fe5cabb~1:src/dol/av/avload.c > OLD.c;  imgaddr_audit.py src/dol/av/avload.c=OLD.c --only avload
      -> fn_80070F44 and fn_80071484 `proved` (the open callback's result kept in an `s32`, read back by the
         size/read/close callbacks); HEAD: neither is reported.

Whole tree at a3d98353 (r265, 3,899 sources, trunc_audit's `--raw` pickle, the census parses the 60 files that name
FZGX_MMU_HANDLE, OSCreateThread or fn_1_3F8C): proved 0, likely 0, triaged 4, coincidence 89 (48 I-narrow, 2
I-roundtrip, 34 H rows, 5 T-thread). FZGX_MMU_HANDLE: 84 sites; arguments proved to be static objects: 2
(lbl_80124800, lbl_8015E880, AX buffers; a lower bound, a local assigned `&static[i]` reads as `ptr`). The H rows
sit in AX/DSP/DVD code (src/dol/ax, fn_8002123C.c: ~192 handles of statics would overflow the 64-entry table, so
that code cannot be what runs on Ryujinx either) and in loops over arena objects (avdisp_tail.c, car.c fn_1_82724,
effect_car.c fn_1_680F8). OSCreateThread: 5 sites (4 ADX threads, bg_common.c fn_1_106D30: the only priority 0x1E /
stack 0x1000 site). fn_1_3F8C: 229 registrations, none passes an integer-typed function or argument.
"""
import collections
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(HERE))
import _clang as C  # noqa: E402
import trunc_audit as TA  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci, scan, source_files  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
TABLE_SIZE = 64            # the port's g_handle[] (src/platform/os/os_mmu.c)
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}

FN_SLOT = re.compile(r"callback|(?:^|[._:])(?:cb|fn|func|proc|handler|hook|entry|ctor|dtor|thunk|callb)\w*|"
                     r"\w*(?:Func|Proc|Callback|Handler|Hook)\b", re.I)
STR_SLOT = re.compile(r"(?:^|[._:])(?:name|str|text|msg|message|path|fmt|format|label|title|file|file_?name)\w*",
                      re.I)
HANDLE_SLOT = re.compile(r"model|tex|gma|handle|image|tpl|skel|anim|mdl|object|obj\b|runtime|mesh|archive|"
                         r"resource|sprite|font", re.I)
TASK_RE = re.compile(r"fn_1_3F8C|task", re.I)
THREAD_RE = re.compile(r"OSCreateThread|OSThread|thread", re.I)
HW_RE = re.compile(r"ARQ|ARStartDMA|ARAM|DSP|AIInitDMA|AXWrite|__DIRegs|DVDLow|EXI|GXFifo|GXCopy|DMA|"
                   r"mmem|Mail|FIFO|PI_|__piReg|\bdest\b.*\bARQRequest|ARQRequest\.(source|dest)", re.I)


def function_names():
    """Retail function symbols of every module (config/GFZE01/*/symbols.txt `type:function`)."""
    names = set()
    for p in (ROOT / "config/GFZE01").glob("*/symbols.txt"):
        for ln in p.read_text(errors="replace").splitlines():
            if "type:function" in ln:
                names.add(ln.split("=", 1)[0].strip())
    return names


FUNCS = None


def last_ident(text):
    ids = re.findall(r"[A-Za-z_]\w*", text or "")
    ids = [i for i in ids if i not in ("uptr", "sptr", "u32", "s32", "int", "void", "param", "arg", "image",
                                       "unsigned", "const", "char", "u8", "u16", "s16", "long")]
    return ids[-1] if ids else ""


def sink_of(row):
    """Sink class of an image-origin trunc row from the cut text, the landing and the read-backs."""
    uses = row.get("uses") or []
    ctx = " ".join([row.get("detail", ""), row.get("text", ""), " ".join(row.get("via") or ())]
                   + [f"{u[2]} {' '.join(u[4])}" for u in uses])
    src = row.get("src", "")
    if THREAD_RE.search(ctx) and re.search(r"OSCreateThread|OSThreadStart", ctx):
        return "thread"
    if re.search(r"fn_1_3F8C", ctx):
        return "task"
    if HW_RE.search(ctx):
        return "hw"
    text = row.get("text", "")
    if "indirect call result" in text or re.search(r"\(\s*\)\s*$", text):
        return "result"      # the cut value is what a call returned (an opened handle...), not an address taken here
    ident = last_ident(src)
    if FUNCS is not None and ident in FUNCS and re.search(r"\b%s\b" % re.escape(ident), text):
        return "fnptr"      # the function's own address is what is cut (not a result named after the function)
    land = row.get("detail", "") + " " + " ".join(row.get("via") or ())
    if FN_SLOT.search(land):
        return "fnptr"
    if '"' in src or STR_SLOT.search(land):
        return "string"
    if HANDLE_SLOT.search(land):
        return "handle"
    return "table"


def rank_of(row, sink):
    if row["cls"] == "T-roundtrip":
        if sink == "hw":
            return "coincidence"
        if not row.get("mixed") and row.get("hops", 9) <= 2 and row["sev"] == "high":
            return "proved"
        return "likely"
    if sink == "hw" or row["sev"] == "low":
        return "coincidence"
    if sink in ("fnptr", "string", "handle", "task", "thread", "result"):
        return "likely"
    return "coincidence"


# --- H: FZGX_MMU_HANDLE and thread/task census ------------------------------------------------------------------

LOOPS = {K.FOR_STMT, K.WHILE_STMT, K.DO_STMT}


def provenance(c):
    """(kind, name, indexed) of the pointer an argument expression designates."""
    indexed = False
    while c is not None:
        if c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            ks = TA.kids_of(c)
            c = ks[-1] if ks else None
        elif c.kind == K.STRING_LITERAL:
            return ("literal", "", indexed)
        elif c.kind == K.BINARY_OPERATOR:
            ks = TA.kids_of(c)
            ptrs = [k for k in ks if TA.tcls(k.type) == "ptr"]
            if len(ks) == 2 and not TA.intlit(ks[1]) and TA.intlit(ks[1]) != 0:
                indexed = True
            c = ptrs[0] if ptrs else (ks[0] if ks else None)
        elif c.kind == K.UNARY_OPERATOR and TA.unop(c) == "&":
            ks = TA.kids_of(c)
            inner = ks[0] if ks else None
            while inner is not None and inner.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                kk = TA.kids_of(inner)
                inner = kk[0] if kk else None
            if inner is not None and inner.kind == K.ARRAY_SUBSCRIPT_EXPR:
                ak = TA.kids_of(inner)
                if len(ak) == 2 and TA.intlit(ak[1]) is None:
                    indexed = True
            kind, name = TA.root_object(inner)
            return ({"image": "image", "stack": "stack"}.get(kind, "ptr"), name, indexed)
        elif c.kind == K.DECL_REF_EXPR:
            r = c.referenced
            if r is None:
                return ("ptr", "", indexed)
            if r.kind == K.FUNCTION_DECL:
                return ("function", r.spelling, indexed)
            if r.kind == K.PARM_DECL:
                return ("param", r.spelling, indexed)
            if r.kind == K.VAR_DECL:
                if r.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                    top = r.semantic_parent is not None and r.semantic_parent.kind == K.TRANSLATION_UNIT
                    if top or r.storage_class == ci.StorageClass.STATIC:
                        return ("image", r.spelling, indexed)
                    return ("stack", r.spelling, indexed)
                return ("ptr", r.spelling, indexed)
            return ("ptr", r.spelling, indexed)
        elif c.kind == K.CALL_EXPR:
            return ("call", c.spelling, indexed)
        else:
            return ("ptr", c.spelling or "", indexed)
    return ("ptr", "", indexed)


def int_typed(c):
    """True when the expression's own type is an integer (not a pointer) once casts are looked through."""
    c = C.strip(c)      # get_arguments() yields the implicit-cast node, which already has the parameter's type
    t = c.type.get_canonical()
    return TA.tcls(t) not in ("ptr", "f", "?") and c.kind not in (K.INTEGER_LITERAL,)


def census_file(tu, path):
    """per_file: handle calls and thread/task registrations of one translation unit."""
    out = {"path": C.rel(path) or path, "handles": [], "threads": [], "tasks": []}
    here = out["path"]

    def where(c):
        f = c.location.file
        n = C.rel(f.name) if f else None
        return (n or (f.name if f else ""), c.location.line)

    def walk(c, fn, loop):
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            fn = c.spelling
        if c.kind in LOOPS:
            loop = True
        if c.kind == K.CALL_EXPR:
            name = c.spelling
            args = list(c.get_arguments())
            f, ln = where(c)
            if name == "fzgx_platform_mmu_handle" and args:
                k, nm, ix = provenance(args[0])
                out["handles"].append({"file": f, "line": ln, "fn": fn, "kind": k, "name": nm, "indexed": ix,
                                       "loop": loop})
            elif name == "OSCreateThread" and len(args) >= 7:
                ek, en, _ = provenance(args[1])
                sk, sn, _ = provenance(args[3])
                out["threads"].append({"file": f, "line": ln, "fn": fn, "entry": f"{ek}:{en}",
                                       "entry_int": int_typed(args[1]), "arg": provenance(args[2])[:2],
                                       "stack": f"{sk}:{sn}", "size": TA.intlit(args[4]),
                                       "prio": TA.intlit(args[5]), "text": c.extent.start.line})
            elif name == "fn_1_3F8C" and len(args) >= 4:
                bad = [i for i in (1, 2) if int_typed(args[i])]
                out["tasks"].append({"file": f, "line": ln, "fn": fn, "func": provenance(args[1])[:2],
                                     "arg": provenance(args[2])[:2], "int_args": bad})
        for k in c.get_children():
            walk(k, fn, loop)

    for c in tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition():
            continue        # calls only occur in function bodies; a static initialiser holds none
        loc = c.location.file
        if loc is None or not (loc.name == path or (C.rel(loc.name) or "").startswith(("src/", "include/"))):
            continue
        walk(c, "", False)
    return out


def census_rows(results):
    rows, image_objs, handles = [], collections.defaultdict(set), []
    seen = set()
    for r in results:
        for h in r["handles"]:
            key = (h["file"], h["line"], h["fn"], h["kind"], h["name"])
            if key in seen:
                continue
            seen.add(key)
            handles.append(h)
    for h in handles:
        site = f"{h['file']}:{h['line']}"
        if h["kind"] in ("image", "function", "literal"):
            image_objs[h["name"] or h["kind"]].add(site)
        if h["kind"] == "stack":
            rows.append(dict(check="H-stack", rank="likely", file=h["file"], line=h["line"], fn=h["fn"], symbol=h["fn"],
                             msg=f"FZGX_MMU_HANDLE of the stack object {h['name']}: a table slot per distinct frame "
                                 f"address, dangling after the return"))
        if h["indexed"] and h["kind"] in ("image", "stack", "ptr", "param"):
            rows.append(dict(check="H-indexed", rank="likely" if h["loop"] else "coincidence", file=h["file"],
                             line=h["line"], fn=h["fn"], symbol=h["fn"],
                             msg=f"FZGX_MMU_HANDLE of an indexed address ({h['kind']} {h['name']}): one table slot "
                                 f"per distinct element" + (" inside a loop" if h["loop"] else "")))
        elif h["loop"] and h["kind"] in ("image", "ptr", "param", "function", "literal"):
            rows.append(dict(check="H-loop", rank="likely" if h["kind"] == "image" else "coincidence",
                             file=h["file"], line=h["line"], fn=h["fn"], symbol=h["fn"],
                             msg=f"FZGX_MMU_HANDLE of a {h['kind']} pointer {h['name']} inside a loop: one table "
                                 f"slot per distinct pointer"))
    for r in results:
        for t in r["threads"]:
            rows.append(dict(check="T-thread", rank="coincidence", file=t["file"], line=t["line"], fn=t["fn"], symbol=t["fn"],
                             msg=f"OSCreateThread entry {t['entry']} arg {t['arg'][0]}:{t['arg'][1]} stack "
                                 f"{t['stack']} size {hex(t['size']) if t['size'] is not None else '?'} priority "
                                 f"{t['prio']}" + (" [entry is an integer expression]" if t["entry_int"] else "")))
            if t["entry_int"]:
                rows[-1].update(rank="likely")
        for t in r["tasks"]:
            if t["int_args"]:
                rows.append(dict(check="T-task", rank="likely", file=t["file"], line=t["line"], fn=t["fn"], symbol=t["fn"],
                                 msg=f"fn_1_3F8C registration passes argument(s) {t['int_args']} as integer "
                                     f"expressions (func {t['func'][0]}:{t['func'][1]}, arg "
                                     f"{t['arg'][0]}:{t['arg'][1]})"))
    summary = {"handle_sites": len(handles),
               "handle_distinct_image_objects": len(image_objs),
               "handle_table_size": TABLE_SIZE,
               "handle_image_objects": {k: sorted(v) for k, v in sorted(image_objs.items())},
               "threads": [t for r in results for t in r["threads"]],
               "tasks": sum(len(r["tasks"]) for r in results)}
    return rows, summary


# --- driver -----------------------------------------------------------------------------------------------------

def load_triage(path):
    p = Path(path)
    if not p.exists():
        return {}
    out = {}
    for r in json.loads(p.read_text()):
        if not r.get("why"):
            raise SystemExit("imgaddr_triage: every row needs a `why`: %r" % (r,))
        out[(r["file"], r.get("fn", "*"))] = r["why"]
    return out


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def trunc_rows(res):
    global FUNCS
    FUNCS = function_names()
    out = []
    for o in TA.solve(res):
        origins = o.get("origins") or [o["origin"]]
        if "image" not in origins:
            continue
        sink = sink_of(o)
        rank = rank_of(o, sink)
        f, ln = o["cut"][0], o["cut"][1]
        sf, sl = o["site"][0], o["site"][1]
        msg = f"{o['cls']} image address -> {sink}: {o['detail']}"
        if o["cls"] == "T-roundtrip":
            msg = (f"image address cut at {f}:{ln} ({o['text']}), read back as a pointer at {sf}:{sl} "
                   f"({o['detail']}); {len(o['uses'])} read(s), {o['hops']} hop(s), sink {sink}"
                   + (", mixed register" if o.get("mixed") else ""))
        # the origin object is not part of msg: trunc_audit picks one of several origins and it is not stable
        out.append(dict(check="I-" + o["cls"][2:], rank=rank, file=f, line=ln, fn=o["fn"] or "", symbol=o["fn"] or "",
                        sink=sink, origin=o["src"], msg=msg, trunc_sev=o["sev"]))
    return out


def main():
    triage = {} if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "imgaddr_triage.json"))
    valued = {"--only", "--jobs", "--json", "--md", "--raw", "--from-raw", "--triage"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1)
                if a.endswith(".c") and "=" not in a and sys.argv[i - 1] not in valued and Path(a).exists()]
    files = source_files(_only.read_all(sys.argv), data=True)     # --only narrows the rows, not the parse: the census and the round trips span files (r790)
    for a in sys.argv[1:]:
        if "=" in a and a.split("=")[0].endswith(".c"):
            tree, new = a.split("=", 1)
            new = str(Path(new).resolve())
            TA.SUBST[new] = tree
            files = [f for f in files if f != tree] + [new]
    sys.setrecursionlimit(20000)
    if opt("--from-raw"):
        import pickle
        res = pickle.loads(Path(opt("--from-raw")).read_bytes())
        if TA.SUBST:
            index = ci.Index.create()
            for new, tree in TA.SUBST.items():
                fresh = TA.per_file(index.parse(new, args=C.ARGS), new)
                res = [fresh if r.get("path") == tree else r for r in res]
    else:
        res = list(scan(files, TA.per_file, label="files", cache=True, salt=sorted(TA.SUBST.items())))
        if opt("--raw"):
            import pickle
            Path(opt("--raw")).write_bytes(pickle.dumps(res))
    rows = trunc_rows(res)
    if not TA.SUBST:
        tree = set(source_files([], data=True))
        cfiles = [f for f in files if f in tree
                  and re.search(r"FZGX_MMU_HANDLE|OSCreateThread|fn_1_3F8C", (ROOT / f).read_text(errors="replace"))]
        cres = list(scan(cfiles, census_file, label="census", cache=True))
        crow, summary = census_rows(cres)
        rows += crow
    else:
        summary = {}
    only = opt("--only")
    if explicit:
        rows = [r for r in rows if r["file"] in explicit]
    elif only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"]]
    for r in rows:
        t = triage.get((r["file"], r["fn"])) or triage.get((r["file"], "*"))
        if t and r["rank"] in ("proved", "likely"):
            r["rank"] = "triaged"
            r["msg"] += " | triaged: " + t
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print(f"{r['rank']:11} {r['check']:11} {r['file']}:{r['line']} {r['fn']}: {r['msg']}")
    print(", ".join(f"{k} {counts.get(k, 0)}" for k in ("proved", "likely", "triaged", "coincidence")))
    if summary:
        print(f"FZGX_MMU_HANDLE: {summary['handle_sites']} sites, {summary['handle_distinct_image_objects']} distinct "
              f"image objects (table {TABLE_SIZE}); OSCreateThread sites {len(summary['threads'])}; fn_1_3F8C "
              f"registrations {summary['tasks']}")
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows, "summary": summary},
                                                   indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# imgaddr_audit (tools/portable/imgaddr_audit.py)", ""]
        md += [f"- {k}: {counts.get(k, 0)}" for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", f"## {rk}", "", "| file:line | function | check | what |", "|---|---|---|---|"]
            md += [f"| {r['file']}:{r['line']} | {r['fn']} | {r['check']} | {r['msg']} |"
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
