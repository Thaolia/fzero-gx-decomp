#!/usr/bin/env python3
"""The Switch port's compiler flags, once: the list every portability tool compiles or parses the game C with.

Several tools compile the decomp's C the way the port does (gccone.sh, linkcheck.py, gccsweep.py, shortarr_audit.py,
textword_audit.py, scaffold_alias.py ...) or parse it with libclang as the port's flags would (the lp64/view/overlay family);
each used to carry its own copy of the list and the copies drifted (gccone.sh and linkcheck.py lacked
-fno-aggressive-loop-optimizations, gccone.sh also -fno-strict-aliasing). The list now lives in portflags.json, with the
port file and commit it was read from; the tools call the functions below.

  from portflags import gcc_flags, clang_front, version_defines, probe32, pick

  gcc_flags(arch="aarch64", version="GFZE01", port=None, exclude=(), consumer=None) -> list
      the port's GCC flags (src/tools/compile_game.py), in its order, without the `-I` of the decomp (each tool names its own
      include directories). `port` (the checkout) adds `-include mwcc_intrinsics.h -I src/compat`. `exclude` takes flags or
      group names (lang opt semantics sections arch env diag defines); `consumer` applies the drop list the JSON records for a
      tool that must see what a port flag hides (a drop is always named there, with its reason). arch "host" is the
      language and semantic flags only, for an x86 harness that runs decomp code.
  version_defines(version, declspec=True) -> ["-DBUILD_VERSION=n", "-DVERSION_v", "-DNDEBUG=1", "-D__declspec(x)="]
  intrinsics(port) -> ["-include", mwcc_intrinsics.h, "-I", compat] of the port checkout
  clang_front(port=None) -> the libclang front end of the aarch64 parse (-std ... -fsigned-char -D__SWITCH__ [-include -I])
  probe32(...) -> the port's 32-bit probe (powerpc-none-eabi, retail's layout) without the include directories
  pick(*names) -> the given flags, each checked to be canonical (a subset of the list for a tool that needs only some)

  python3 tools/portable/portflags.py --shell [--version V] [--arch A] [--consumer C] [--exclude X ...] [--port DIR]
      one shell-quoted line (bash: `eval "F=($(portflags.py --shell ...))"`), what gccone.sh compiles with
  python3 tools/portable/portflags.py --list     the canonical list and the drop lists
  python3 tools/portable/portflags.py --check [--port DIR]
      compares the canonical lists with the port's own (src/tools/compile_game.py, src/probe_build.py, the Makefile's NX_ARCH,
      read with `ast`/text, nothing imported or written in the port checkout) and lists every tool that still holds a flag list
      of its own. SKIP (exit 0) when the port checkout is absent. Exit status: 1 a flag differs from the port's (or a drop list
      names a flag the list no longer has), 2 a hard-coded list outside the allowlist of portflags.json, 0 otherwise.

-ffp-contract is not set (the port leaves GCC's default; the owner has not decided): --check prints it if the port ever does.
"""
import ast
import json
import os
import re
import shlex
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

HERE = Path(__file__).resolve().parent
_DATA = None
GROUP_ORDER = ["lang", "opt", "semantics", "sections", "arch", "env", "diag"]


def data():
    global _DATA
    if _DATA is None:
        _DATA = json.loads((HERE / "portflags.json").read_text())
    return _DATA


def _canonical_gcc():
    g = data()["gcc"]
    return [f for k in GROUP_ORDER for f in g[k]] + g["defines"]


def version_defines(version="GFZE01", declspec=True):
    d = data()
    num = d["versions"].index(version)
    out = [t.format(num=num, version=version) for t in d["version_defines"]]
    return out + [f for f in d["gcc"]["defines"] if declspec or f != "-D__declspec(x)="]


def intrinsics(port):
    """-include mwcc_intrinsics.h and the port's compat directory (the console intrinsics the decomp calls)"""
    i = data()["intrinsics"]
    return ["-include", i["include"].format(port=str(port)), "-I", i["dir"].format(port=str(port))]


def gcc_flags(arch="aarch64", version="GFZE01", port=None, exclude=(), consumer=None):
    d = data()
    spec = d["arches"][arch]
    drop = set(exclude)
    if consumer:
        drop |= set(d["consumers"][consumer]["exclude"])
    out = []
    for grp in spec["groups"]:
        if grp in drop:
            continue
        flags = spec.get("diag") if grp == "diag" and "diag" in spec else d["gcc"][grp]
        out += [f for f in flags if f not in drop]
    if spec.get("port_includes") and port is not None:
        out += intrinsics(port)
    if spec.get("defines"):
        out += [f for f in version_defines(version) if f not in drop and "defines" not in drop]
    return out


def pick(*names):
    """names as given, each of them a flag of the canonical list (a typo or a flag the port dropped fails here)"""
    known = set(_canonical_gcc())
    bad = [n for n in names if n not in known]
    if bad:
        raise KeyError("not in portflags.json: " + " ".join(bad))
    return list(names)


def clang_front(port=None):
    d = data()
    out = pick(*d["clang_front"]["from_gcc"])
    return out + (intrinsics(port) if port is not None else [])


def probe32(target=True, cosmetic=False, diag="errors"):
    """The 32-bit probe flags. diag: "errors" = `-Wno-everything` only (the tools that read errors), "port" = the port's
    warning set, None = none. Include directories and version defines are the caller's."""
    p = data()["probe32"]
    out = (["--target=" + p["target"]] if target else []) + list(p["frontend"])
    if cosmetic:
        out += p["cosmetic"]
    if diag == "errors":
        out += ["-Wno-everything"]
    elif diag == "port":
        out += p["diag"]
    return out


def nx_arch():
    return list(data()["nx"]["arch"])


def nx_cflags():
    """the port's own code (NX_CFLAGS) as linkcheck compiles it for the whitelist of provided symbols"""
    return list(data()["nx"]["cflags"])


# ---- --check ---------------------------------------------------------------------------------------------------------

def _return_list(path, fn):
    """the constant strings of the list a function returns / of the first list literal in it (None for a non-constant item)"""
    tree = ast.parse(Path(path).read_text())
    for node in ast.walk(tree):
        if isinstance(node, ast.FunctionDef) and node.name == fn:
            for n in ast.walk(node):
                if isinstance(n, ast.List) and len(n.elts) > 8:
                    return [e.value if isinstance(e, ast.Constant) and isinstance(e.value, str) else None for e in n.elts]
    return None


def _comparable(flags):
    """a flag list without what is a path, a version define or a target (each tool names its own)"""
    return [f for f in flags if f and f not in ("-I", "-include") and not f.startswith(("-DBUILD_VERSION", "-DVERSION_", "--target"))]


def _diff(label, canon, port_list, out):
    c, p = _comparable(canon), _comparable(port_list)
    only_c, only_p = sorted(set(c) - set(p)), sorted(set(p) - set(c))
    bad = False
    if only_c or only_p:
        bad = True
        out.append(f"DIFF  {label}: only in portflags.json: {' '.join(only_c) or '-'}; only in the port: {' '.join(only_p) or '-'}")
    elif [f for f in c if f in set(p)] != [f for f in p if f in set(c)]:
        out.append(f"note  {label}: same flags, other order")
    else:
        out.append(f"ok    {label}: {len(c)} flags")
    for f in c + p:
        if f.startswith("-ffp-contract"):
            out.append(f"note  {label}: {f} is set")
    return bad


HARD = {"-mtp=soft", "-march=armv8-a+crc+crypto", "-fno-strict-aliasing", "-fno-aggressive-loop-optimizations",
        "-fsigned-char", "-D__SWITCH__", "-fPIE"}


def hardcoded(root):
    """(file, line, flag) of every string that is one of the flags above outside portflags.*: a list that is not read from it"""
    hits = []
    for p in sorted((root / "tools").rglob("*")):
        if p.suffix not in (".py", ".sh") or "__pycache__" in p.parts or p.name.startswith("portflags."):
            continue
        rel = str(p.relative_to(root))
        text = p.read_text(errors="replace")
        if p.suffix == ".sh":
            for i, ln in enumerate(text.splitlines(), 1):
                if ln.lstrip().startswith("#") or "--exclude" in ln:    # a name given to portflags.py, not a list
                    continue
                for f in HARD:
                    if re.search(r"(?<![\w-])" + re.escape(f) + r"(?![\w-])", ln):
                        hits.append((rel, i, f))
            continue
        try:
            tree = ast.parse(text)
        except SyntaxError:
            continue
        doc = {id(n.value) for n in ast.walk(tree) if isinstance(n, ast.Expr) and isinstance(n.value, ast.Constant)}
        for n in ast.walk(tree):    # pick("-flag") names a canonical flag: not a list of its own
            if isinstance(n, ast.Call) and getattr(n.func, "attr", getattr(n.func, "id", "")) == "pick":
                doc |= {id(a) for a in n.args}
        for n in ast.walk(tree):
            if isinstance(n, ast.Constant) and isinstance(n.value, str) and id(n) not in doc:
                words = set(n.value.split())
                for f in HARD & words:
                    hits.append((rel, n.lineno, f))
            elif isinstance(n, ast.List):   # a list of compiler flags of its own (the 32-bit probe has none of the strings above)
                strs = {e.value for e in n.elts if isinstance(e, ast.Constant) and isinstance(e.value, str)}
                if {"-ffreestanding", "-nostdinc"} <= strs and not any(id(e) in doc for e in n.elts):
                    hits.append((rel, n.lineno, "-ffreestanding -nostdinc"))
    return sorted(set(hits))


def check(port, root):
    out, rc = [], 0
    d = data()
    if port is None or not (port / "src/tools/compile_game.py").exists():
        print("portflags --check: SKIP (no port checkout: set FZGX_PORT or --port)")
        return 0
    cg = _return_list(port / "src/tools/compile_game.py", "gcc_flags")
    if cg is None:
        out.append("DIFF  compile_game.py: gcc_flags() list not found (the port changed its shape: update portflags.py)")
        rc = 1
    elif _diff("gcc (compile_game.py:gcc_flags)", _canonical_gcc(), cg, out):
        rc = 1
    pb = _return_list(port / "src/probe_build.py", "compile_one")
    p = d["probe32"]
    if pb is None:
        out.append("DIFF  probe_build.py: compile_one() list not found")
        rc = 1
    else:
        canon = p["frontend"] + p["cosmetic"] + p["diag"] + p["defines"]
        if _diff("probe32 (probe_build.py:compile_one)", canon, pb, out):
            rc = 1
    mk = (port / "Makefile").read_text() if (port / "Makefile").exists() else ""
    m = re.search(r"^NX_ARCH\s*:=\s*(.+)$", mk, re.M)
    cf = re.search(r"^NX_CFLAGS\s*:=((?:.*\\\n)*.*)$", mk, re.M)
    if not m or not cf:
        out.append("DIFF  Makefile: NX_ARCH / NX_CFLAGS not found")
        rc = 1
    else:
        arch = m.group(1).split()
        flags = set(cf.group(1).replace("\\\n", " ").split()) | set(arch)
        if arch != d["nx"]["arch"]:
            out.append(f"DIFF  nx arch: portflags.json {' '.join(d['nx']['arch'])}; Makefile {' '.join(arch)}")
            rc = 1
        else:
            out.append(f"ok    nx arch (Makefile NX_ARCH): {len(arch)} flags")
        want = [f for f in d["nx"]["cflags"] if f not in d["nx"]["tool_only"]]
        miss = [f for f in want if f not in flags]
        if miss:
            out.append("DIFF  nx cflags: not in the Makefile's NX_CFLAGS: " + " ".join(miss))
            rc = 1
        else:
            out.append("ok    nx cflags (Makefile NX_CFLAGS): " + " ".join(want))
    canon = set(_canonical_gcc())
    for name, c in d["consumers"].items():
        bad = [f for f in c["exclude"] if f not in canon]
        if bad:
            out.append(f"DIFF  consumer {name} drops {' '.join(bad)}, which is not a canonical flag any more")
            rc = 1
    if any("-ffp-contract" in t for t in mk.split()):
        out.append("note  Makefile sets -ffp-contract")
    hits = hardcoded(root)
    allow = d["known_hardcoded"]
    new = [h for h in hits if h[0] not in allow]
    known = [h for h in hits if h[0] in allow]
    files = sorted({h[0] for h in new})
    out.append(f"{'FAIL' if new else 'ok  '}  hard-coded flag lists outside portflags: {len(files)} file(s)" + (" (not read from portflags.json)" if new else ""))
    for f in files:
        ls = sorted({h[1] for h in new if h[0] == f})
        out.append(f"        {f}: lines {', '.join(map(str, ls[:8]))}{' ...' if len(ls) > 8 else ''}")
    for f in sorted({h[0] for h in known}):
        ls = sorted({h[1] for h in known if h[0] == f})
        out.append(f"known {f}: lines {', '.join(map(str, ls[:8]))}: {allow[f]}")
    if new and rc == 0:
        rc = 2
    print("\n".join(out))
    print(f"portflags --check: {'OK' if rc == 0 else 'FAIL (exit %d)' % rc}")
    return rc


def main():
    a = sys.argv[1:]

    def opt(name, default=None):
        return a[a.index(name) + 1] if name in a else default

    def opts(name):
        return [a[i + 1] for i, x in enumerate(a) if x == name]

    port = opt("--port") or os.environ.get("FZGX_PORT") or str(Path.cwd() / ".fzgx/portable/port")
    portp = Path(port)
    if "--check" in a:
        return check(portp if portp.exists() else None, Path.cwd())
    if "--shell" in a:
        flags = gcc_flags(opt("--arch", "aarch64"), opt("--version", "GFZE01"), port=port if "--no-port" not in a else None,
                          exclude=opts("--exclude"), consumer=opt("--consumer"))
        print(shlex.join(flags))
        return 0
    if "--list" in a:
        d = data()
        print("gcc:", shlex.join(_canonical_gcc()))
        print("probe32:", shlex.join(probe32(cosmetic=True, diag="port")))
        print("nx arch:", shlex.join(nx_arch()))
        for k, v in d["consumers"].items():
            print(f"consumer {k}: drops {' '.join(v['exclude'])} -- {v['why']}")
        return 0
    sys.exit(__doc__)


if __name__ == "__main__":
    sys.exit(main())
