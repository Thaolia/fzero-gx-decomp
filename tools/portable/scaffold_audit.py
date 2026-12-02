#!/usr/bin/env python3
"""Audit X-scaffold: per-function copies of retail data that are storage of their own outside MWCC.

Matching sources carry scaffolding objects (`<fn>__fzgx_obj_<object>`, `<fn>__<object>__fzgx_offset_<N>`,
`<fn>__fzgx_pool_gap_...`, `<fn>_fzgx_pool_...`) that make MWCC lay out the retail section.
Outside MWCC they must alias the real object. This tool parses every source the port compiles as
AArch64 (no `__MWERKS__`) and reports each such name that is a *definition* (not an extern, not a
`#define` alias: those vanish in the preprocessor) and is referenced by code (index, member,
call argument, address taken). Per finding: the owner object named by the copy, whether the
initializer text equals the owner's, whether it is const.

  python3 tools/portable/scaffold_audit.py [--port PORT_ROOT] [--port-include DIR] [--only SUBSTR]
      [--jobs N] [--file COPY.c[=REL.c]] [--json OUT.json] [--md OUT.md]
Verdicts: `bad` (writable copy of an object other code names: writes/initial data differ from the
owner), `const-shared` (const copy of a shared object: compare bytes by hand), `private` (no other
code names the owner), `no-owner` (name gives no retail object).
"""
import json
import multiprocessing
import os
import re
import sys
from pathlib import Path

import _clang
from _clang import ci, K

ROOT = _clang.ROOT
NAME_RE = re.compile(r"_fzgx_(?:obj|offset|pool)_|fzgx_pool_|^\w+__(?:lbl|gap)_\w+$")
SKIP_RE = re.compile(r"__fzgx_owner$")


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


OWNER_RE = re.compile(r"(lbl_(?:\d+_)?(?:data|bss|rodata|sdata2?|sbss2?|extab\w*|ctors|dtors)_[0-9A-F]+|lbl_[0-9A-F]{8}|gap_\d+_\w+?_[0-9A-F]+)")


def owner_of(name):
    ms = OWNER_RE.findall(name)
    if ms:
        kind = "offset" if "__fzgx_offset_" in name else ("obj" if "__fzgx_obj_" in name else "pool")
        return ms[-1], kind
    return owner_of_old(name)


def owner_of_old(name):
    m = re.search(r"__fzgx_obj_(\w+)$", name)
    if m:
        return m.group(1), "obj"
    m = re.search(r"__(\w+?)__fzgx_offset_([0-9A-Fa-f]+)$", name)
    if m:
        return m.group(1), "offset " + m.group(2)
    m = re.search(r"fzgx_pool_gap_(\w+)$", name)
    if m:
        return "", "pool_gap"
    m = re.search(r"_fzgx_pool_(\w+)$", name)
    if m:
        return "", "pool"
    m = re.match(r"\w+?__((?:lbl|gap)_\w+)$", name)
    if m:
        return m.group(1), "named"
    return "", "?"


def init_text(c, lines):
    """Source text of the initializer (after '='), '' when there is none."""
    ext = c.extent
    if ext.start.file is None:
        return ""
    txt = " ".join(lines[ext.start.line - 1:ext.end.line])
    i = txt.find("=")
    return re.sub(r"\s+", "", txt[i + 1:].split(";")[0]) if i >= 0 else ""


def partial_init(c, text):
    """'none' (no initializer: zero-filled), 'partial' (fewer initializers than elements/fields), 'full'."""
    if not text:
        return "none"
    init = next((x for x in c.get_children() if x.kind == K.INIT_LIST_EXPR), None)
    if init is None:
        return "full"
    n = len(list(init.get_children()))
    t = c.type.get_canonical()
    if t.get_declaration().kind == K.UNION_DECL:
        return "full"
    total = t.element_count if t.kind == ci.TypeKind.CONSTANTARRAY else len(list(t.get_fields()))
    return "partial" if 0 < total and n < total else "full"


def per_file(job):
    path, rel, args = job
    idx = ci.Index.create()
    try:
        tu = idx.parse(path, args=args)
    except ci.TranslationUnitLoadError as e:
        return {"file": rel, "error": str(e), "defs": [], "finds": []}
    lines = Path(path).read_text(errors="replace").splitlines()
    cands, defs = {}, []
    for c in tu.cursor.get_children():
        if c.kind != K.VAR_DECL or c.location.file is None or c.location.file.name != path:
            continue
        if not (c.is_definition() or c.storage_class != ci.StorageClass.EXTERN):
            continue
        t = c.type.spelling
        const = (t.startswith("const ") and "*" not in t) or "* const" in t
        d = {"name": c.spelling, "line": c.location.line, "type": t, "const": const,
             "init": init_text(c, lines), "size": c.type.get_size()}
        d["partial"] = partial_init(c, d["init"])
        defs.append(d)
        if NAME_RE.search(c.spelling) and not SKIP_RE.search(c.spelling):
            cands[c.hash] = d
    refs, wr = {}, set()
    # references from functions of the scaffolding itself (layout primers named `*fzgx_*`) and from
    # other scaffold initialisers are not game reads
    stack = [x for x in tu.cursor.get_children()
             if not (x.kind == K.FUNCTION_DECL and "fzgx_" in x.spelling)
             and not (x.kind == K.VAR_DECL and NAME_RE.search(x.spelling))]
    while stack:
        x = stack.pop()
        if x.kind == K.DECL_REF_EXPR:
            r = x.referenced
            if r is not None and r.hash in cands:
                refs.setdefault(r.hash, []).append(x.location.line)
                ln = lines[x.location.line - 1] if x.location.line <= len(lines) else ""
                if re.search(re.escape(x.spelling) + r"\b[^;=(]*(?<![=!<>])=(?!=)|(\+\+|--)\s*" + re.escape(x.spelling), ln):
                    wr.add(r.hash)
        stack.extend(x.get_children())
    finds = []
    for h, d in cands.items():
        if h in refs:
            d = dict(d, refs=sorted(set(refs[h])), nrefs=len(refs[h]), written=h in wr)
            finds.append(d)
    return {"file": rel, "defs": defs, "finds": finds,
            "errors": len([x for x in tu.diagnostics if x.severity >= 3])}


def owner_sections():
    """retail object name -> section (`.data`, `.bss`, ...) over every module's symbols.txt."""
    rx = re.compile(r"^(\S+) = (\.[\w.]+):0x[0-9A-Fa-f]+;")
    out = {}
    base = ROOT / "config/GFZE01"
    for p in [base / "symbols.txt"] + sorted(base.glob("*/symbols.txt")):
        for line in p.read_text(errors="replace").splitlines():
            m = rx.match(line)
            if m and "type:function" not in line:
                out.setdefault(m.group(1), m.group(2))
    return out


def other_users(owners):
    """owner -> files that name it outside scaffolding lines (a line mentioning `fzgx_` is scaffolding)."""
    import subprocess
    rx = re.compile(r"\b(" + "|".join(sorted(map(re.escape, owners))) + r")\b")
    found = {}
    files = subprocess.run(["git", "ls-files", "src", "include"], capture_output=True, text=True, cwd=ROOT).stdout.split()
    for f in files:
        if not f.endswith((".c", ".h")):
            continue
        for line in (ROOT / f).read_text(errors="replace").splitlines():
            if "fzgx_" in line:
                continue
            for m in rx.finditer(line):
                l = found.setdefault(m.group(1), [])
                if not l or l[-1] != f:
                    l.append(f)
    return found


def main():
    port = Path(opt("--port", os.environ.get("FZGX_PORT") or str(ROOT / ".fzgx/portable/port")))
    port_inc = opt("--port-include", str(ROOT / ".fzgx/portable/port_include"))
    common = ["--target=aarch64-none-elf", "-std=gnu11", "-ffreestanding", "-nostdinc", "-fno-builtin",
              "-fsigned-char", "-D__SWITCH__", "-include", str(port / "src/compat/mwcc_intrinsics.h"),
              "-I", str(port / "src/compat"), "-I", str(ROOT / "include"), "-I", port_inc,
              "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=", "-ferror-limit=0",
              "-w"]
    rels = _clang.source_files(["--only", opt("--only")] if "--only" in sys.argv else [])
    jobs = [(str(ROOT / r), r, common) for r in rels]
    for spec in [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == "--file"]:
        src, _, as_ = spec.partition("=")   # an old revision of a file, reported as AS
        jobs = [j for j in jobs if j[1] != as_] if as_ else []
        jobs.append((str(Path(src).resolve()), as_ or src, common))
    n = int(opt("--jobs", os.cpu_count() or 1))
    with multiprocessing.get_context("fork").Pool(n) as p:
        res = p.map(per_file, jobs, chunksize=2)
    owners = {}   # object name -> [(file, def)] over every scanned file (owners live in data units too)
    for r in res:
        for d in r["defs"]:
            owners.setdefault(d["name"], []).append((r["file"], d))
    users = other_users({owner_of(d["name"])[0] for r in res for d in r["finds"]} - {""})
    secs = owner_sections()
    out = []
    for r in res:
        for d in r["finds"]:
            own, kind = owner_of(d["name"])
            od = next((o for f, o in owners.get(own, []) if not NAME_RE.search(o["name"])), None) if own else None
            if kind == "obj" and od is not None:
                same = bool(d["init"]) == bool(od["init"]) and d["init"] == od["init"]
                cmp = "same initializer" if same else "initializer differs"
            elif kind == "obj":
                cmp = "owner definition not found"
            else:
                cmp = "owner sub-range (not comparable)" if own else "no owner named"
            # other files: same-file views are the X check's; a data unit only defines the owner
            oc = [u for u in users.get(own, []) if u != r["file"] and "/data/" not in u and u.endswith(".c")
                  and not u.endswith("_regional.c")]
            hdr = [u for u in users.get(own, []) if u.endswith(".h")]
            sec = secs.get(own, "")
            if not own:
                verdict = "no-owner"
            elif d["partial"] != "full" and not d["const"] and sec and "bss" not in sec:
                verdict = "bad"              # zero/partial copy of an initialised retail object: the data is missing
            elif not oc and hdr:
                verdict = "header-only"      # only a header names the owner: check its includers
            elif not oc:
                verdict = "private"          # nothing else names the owner: its own storage is harmless
            elif d["const"] or (d["init"] and d["partial"] == "full" and not d["written"]):
                verdict = "const-shared"     # read-only copy (const, or initialised and never assigned) of a shared object: compare bytes
            else:
                verdict = "bad"
            out.append({"check": "X-scaffold", "file": r["file"], "line": d["line"], "name": d["name"],
                        "kind": kind, "owner": own, "owner_section": sec, "owner_found": od is not None, "type": d["type"],
                        "const": d["const"], "initializer": d["init"][:60], "compare": cmp,
                        "refs": d["refs"][:8], "init_kind": d["partial"], "owner_users": oc[:6], "written": d["written"], "nrefs": d["nrefs"], "verdict": verdict})
    out.sort(key=lambda f: (f["file"], f["line"]))
    bad = [f for f in out if f["verdict"] == "bad"]
    import collections
    print(f"{len(res)} files, {len(out)} X-scaffold findings, {len(bad)} bad:",
          dict(collections.Counter(f["verdict"] for f in out)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(out, indent=1))
    md = [f"# X-scaffold: {len(out)} findings ({len(bad)} bad)", ""]
    for f in out:
        md.append(f"- {f['verdict']}: `{f['file']}:{f['line']}` `{f['name']}` ({f['type']}, "
                  f"{'const' if f['const'] else 'writable'}, owner `{f['owner'] or '?'}`, {f['compare']}, "
                  f"init `{f['initializer']}`, {f['nrefs']} refs at {f['refs']})")
    if opt("--md"):
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    else:
        print("\n".join(md[2:]))


if __name__ == "__main__":
    main()
