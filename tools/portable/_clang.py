"""Shared libclang setup for the portable-types codemods (tools/portable/).

The codemods parse each C file the GFZE01 matching build compiles, as an LP64 AArch64 target, so
that a pointer stored in a 32-bit integer is visible as a type mismatch. They need the system
`clang` Python bindings (Debian/Ubuntu: python3-clang) and a libclang shared library; set
FZGX_LIBCLANG to its path when it is not one of the defaults below.
"""
import json
import os
import sys
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent))
import portflags  # noqa: E402

_DEFAULTS = ["/usr/lib/llvm-21/lib/libclang-21.so.1", "/usr/lib/llvm-22/lib/libclang-22.so.1",
             "/usr/lib/llvm-19/lib/libclang-19.so.1"]
_lib = os.environ.get("FZGX_LIBCLANG") or next((p for p in _DEFAULTS if Path(p).exists()), None)
if _lib:
    ci.Config.set_library_file(_lib)

K = ci.CursorKind
ROOT = Path.cwd().resolve()


def _port_root():
    """The port checkout the parse takes its compat header from: `--port` of the command line, $FZGX_PORT, the local link
    (of the working directory, else of the repository this script is in: a `--rev` run works in a copy of the tree)."""
    a = sys.argv
    given = a[a.index("--port") + 1] if "--port" in a[:-1] else None
    link = Path(".fzgx/portable/port")
    return Path(given or os.environ.get("FZGX_PORT")
                or next((r / link for r in (ROOT, Path(__file__).resolve().parents[2]) if (r / link).exists()), ROOT / link)).resolve()


# The port's parse (portflags.clang_front: -fsigned-char, -D__SWITCH__, mwcc_intrinsics.h) on the aarch64 target. Without the
# checkout (no mwcc_intrinsics.h to include) the front end loses the header only; every other flag is the port's.
_PORT = _port_root()
ARGS = ["--target=aarch64-none-elf",
        *portflags.clang_front(_PORT if (_PORT / "src/compat/mwcc_intrinsics.h").exists() else None),
        "-fdeclspec", "-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"),
        *portflags.version_defines("GFZE01", declspec=False)]


def ppc_args(args=None):
    """`args` (default ARGS) for the 32-bit parse of retail's layout: the powerpc target without -fsigned-char and -D__SWITCH__,
    which the port's own probe32 does not have either (MWCC's plain char is unsigned). The compat header stays: it only
    declares the intrinsics the decomp calls (`#ifndef __MWERKS__`), which would be implicit declarations otherwise."""
    port_only = portflags.pick("-fsigned-char", "-D__SWITCH__")
    return ["--target=powerpc-none-eabi" if a.startswith("--target=") else a
            for a in (ARGS if args is None else args) if a not in port_only]


PTRISH = {ci.TypeKind.POINTER, ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY,
          ci.TypeKind.FUNCTIONPROTO, ci.TypeKind.FUNCTIONNOPROTO, ci.TypeKind.VARIABLEARRAY}


def source_files(argv, data=False):
    """Every C file a GFZE01 C unit compiles (TU files once), narrowed by `--only SUBSTRING`.
    `data=True` adds the data units (`fzgx data-import`), which define globals a codemod retypes.
    `--regional` on the command line adds the PAL/JP fragment units of both versions (.fzgx/portable/regfrag/<version>/
    <file>_regional__<first symbol>.c, plus the `compile_source` files), a unit both versions compile with the same text
    once. The line numbers of a row are the unit's; its file is `rel()`'s: the `*_regional.c` the unit was cut from (r340), so
    a row (and a triage entry, a baseline key) names the regional file and the function, not a generated path."""
    if not (ROOT / "config/GFZE01/units.json").exists():
        raise SystemExit("run from the decomp root")
    units = json.loads((ROOT / "config/GFZE01/units.json").read_text())
    files = sorted({"src/" + (u["tu"] if u.get("tu") else u["source"]) for u in units
                    if not u.get("asm") and (data or not u.get("data"))})
    files = [f for f in files if f.endswith(".c") and (ROOT / f).exists()]
    if "--regional" in sys.argv:        # r330: the PAL/JP fragment units, as the build compiles them (regunits.py), for both versions
        if "--apply" in sys.argv:       # a codemod writes the file of a row: here that is the generated unit's `*_regional.c`, at the unit's lines
            raise SystemExit("--regional is for the audits' reports: it cannot be combined with --apply")
        regunits = _regunits()
        units = [f for v in ("GFZP01", "GFZJ01") for f in regunits.all_units(v)]
        # r340: a unit of the two regions with the same text gives the same rows (the parse is GFZE01's): once
        files = sorted(set(files) | set(regunits.dedupe_units(units)))
    if "--only" in argv:
        files = [f for f in files if argv[argv.index("--only") + 1] in f]
    return files


def strip(c):
    """Skip parentheses and implicit casts (UNEXPOSED_EXPR) down to the meaningful operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        if len(kids) != 1:
            break
        c = kids[0]
    return c


def generated_header(path, _cache={}):
    """A header written by `fzgx headers`: never edited by hand or by a codemod."""
    if path not in _cache:
        _cache[path] = "Generated by `fzgx headers" in (ROOT / path).read_text(errors="replace")
    return _cache[path]


def _regunits():
    here = str(Path(__file__).resolve().parent)
    if here not in sys.path:
        sys.path.insert(0, here)
    import regunits
    return regunits


def rel(path):
    """The path of a file of the repository relative to it (None outside). A generated PAL/JP fragment unit
    (`--regional`, tools/portable/regunits.py) reads as the `*_regional.c` it was cut from: the stable file of its rows."""
    try:
        r = str(Path(path).resolve().relative_to(ROOT))
    except ValueError:
        return None
    if "/regfrag/" in r:
        return _regunits().unit_tu(r) or r
    return r


def declares_alone(decl, _cache={}):
    """True when a variable declaration ends with its own `;`.

    libclang ends the first declarator of `u32 a, b;` at `a`, so its tokens look like a lone
    declaration, while rewriting its type token would retype `b` too. Read the file instead.
    """
    f = decl.extent.end.file
    if f is None:
        return False
    if f.name not in _cache:
        _cache[f.name] = Path(f.name).read_bytes()
    data, i = _cache[f.name], decl.extent.end.offset
    while i < len(data) and data[i:i + 1] in b" \t\r\n":
        i += 1
    return data[i:i + 1] == b";"


_worker = {}

SCAN_CACHE = Path(os.environ.get("FZGX_SCAN_CACHE_DIR") or ROOT / ".fzgx/portable/scan_cache")


def _stable_stats(deps, t0):
    """(path, mtime_ns, size) of every dependency, or None when one of them was written after `t0` (the
    start of the parse; 100 ms of slack for the filesystem's timestamp granularity): the result may have been
    computed from the old text under the new mtime, and nothing would ever invalidate it."""
    out = []
    try:
        for p in sorted(deps):
            st = os.stat(p)
            if st.st_mtime_ns >= t0 - 100_000_000:
                return None
            out.append((p, st.st_mtime_ns, st.st_size))
    except OSError:
        return None
    return out


def _scan_one(job):
    import time
    fn, path, options, want_deps = job
    if "index" not in _worker:
        _worker["index"] = ci.Index.create()
    t0 = time.time_ns()
    tu = _worker["index"].parse(path, args=ARGS, options=options)
    if not want_deps:
        return fn(tu, path)
    deps = {path}
    for inc in tu.get_includes():
        deps.add(inc.include.name)
    orig = ci.Index.parse

    def parse(self, p, *a, **k):     # a per_file that parses again (other target, other flags) adds its includes
        t = orig(self, p, *a, **k)
        deps.add(str(p))
        deps.update(i.include.name for i in t.get_includes())
        return t
    ci.Index.parse = parse
    try:
        res = fn(tu, path)
    finally:
        ci.Index.parse = orig
    return res, _stable_stats(deps, t0)


def _scan_env(salt):
    """Everything besides the file's own text that `per_file` may depend on: the audit scripts (every module of
    tools/portable loaded in this process), the parse flags, the command line (without file names and outputs), the
    libclang in use and the caller's own `salt`."""
    import hashlib
    import sys
    h = hashlib.sha1()
    for name, mod in sorted(sys.modules.items()):
        f = getattr(mod, "__file__", None)
        if f and Path(f).resolve().parent == Path(__file__).resolve().parent:
            h.update(name.encode() + Path(f).read_bytes())
    skip, args = False, []
    for a in sys.argv[1:]:
        if skip:
            skip = False
        elif a in ("--json", "--md", "--jobs", "--raw", "--from-raw"):
            skip = True
        elif (not a.endswith(".c") or "=" in a) and a not in ("--list",):
            args.append(a)
    h.update(repr((ARGS, args, str(_lib), os.stat(_lib).st_mtime_ns if _lib else 0, str(salt))).encode())
    return h.hexdigest()


def _fn_tag(fn):
    """Script and name of a function (every audit runs as __main__, so the module name alone is not a tag)."""
    import sys
    m = sys.modules.get(fn.__module__)
    # the entry point too: decl_audit's per_file is shared by hdr_audit, whose command line differs
    return Path(getattr(m, "__file__", None) or fn.__module__).name, fn.__qualname__, Path(sys.argv[0]).name


def _scan_cache_name(fn, path, options, salt):
    import hashlib
    return SCAN_CACHE / (hashlib.sha1(repr((_fn_tag(fn), path, options, str(salt))).encode())
                         .hexdigest()[:24] + ".pkl")


def _scan_cache_load(fn, path, options, salt, env):
    import pickle
    try:
        e = pickle.loads(_scan_cache_name(fn, path, options, salt).read_bytes())
        if e["env"] != env:
            return None
        for p, mt, sz in e["deps"]:
            st = os.stat(p)
            if st.st_mtime_ns != mt or st.st_size != sz:
                return None
        return e["result"]
    except (OSError, ValueError, KeyError, EOFError, pickle.UnpicklingError, AttributeError, ImportError):
        return None


def _cacheable(res):
    return not (isinstance(res, dict) and res.get("error"))     # a load error may be transient


def _scan_cache_store(fn, path, options, salt, env, res, stats):
    import pickle
    if stats is None or not _cacheable(res):
        return
    try:
        SCAN_CACHE.mkdir(parents=True, exist_ok=True)
        name = _scan_cache_name(fn, path, options, salt)
        tmp = name.with_suffix(f".{os.getpid()}.tmp")
        tmp.write_bytes(pickle.dumps({"env": env, "deps": stats, "result": res}, protocol=pickle.HIGHEST_PROTOCOL))
        os.replace(tmp, name)
    except (OSError, pickle.PicklingError):
        pass    # a cache that cannot be written only costs time


def scan(files, per_file, options=0, label="files", cache=False, salt=""):
    """Parse every file in a pool of processes and yield `per_file(tu, path)` in file order.

    libclang parses one file per core; `per_file` runs in the worker and must return plain
    picklable data (no cursors or tokens). `--jobs N` on the command line sets the pool size
    (default: every core); `--jobs 1` parses in this process.

    cache=True: the result of a file is kept in .fzgx/portable/scan_cache/ and reused while the file and every
    file it includes keep their (mtime, size), and the audit scripts, flags and command line are unchanged. Only for a
    module-level `per_file` that is a pure function of (tu, path): pass in `salt` whatever else it reads (globals
    computed in `main`). `--no-scan-cache` or FZGX_SCAN_CACHE=0 turn it off. Not seen: a header that appears on the
    include path ahead of one already used (a missing file never enters the dependency list).
    """
    import multiprocessing
    import sys
    jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count() or 1
    if cache and ("<locals>" in per_file.__qualname__ or "--no-scan-cache" in sys.argv
                  or os.environ.get("FZGX_SCAN_CACHE") == "0"):
        cache = False
    env = _scan_env(salt) if cache else None
    hits = {}
    if cache:
        for f in files:
            r = _scan_cache_load(per_file, f, options, salt, env)
            if r is not None:
                hits[f] = r
    todo = [f for f in files if f not in hits]
    work = [(per_file, f, options, cache) for f in todo]
    if jobs <= 1 or not work:
        results = map(_scan_one, work)
        pool = None
    else:
        pool = multiprocessing.get_context("fork").Pool(min(jobs, len(work)))
        results = pool.imap(_scan_one, work, chunksize=4)
    try:
        fresh = iter(results)
        for n, f in enumerate(files, 1):
            if f in hits:
                r = hits[f]
            else:
                r = next(fresh)
                if cache:
                    r, deps = r
                    _scan_cache_store(per_file, f, options, salt, env, r, deps)
            if n % 500 == 0:
                print(f"{n}/{len(files)} {label}", file=sys.stderr)
            yield r
    finally:
        if pool is not None:
            pool.close()
            pool.join()


def parse_memo(path, args, options=0, _lru={}):
    """`Index.parse(path, args)` of the last few distinct (path, args, options): a pass that asks the same
    translation unit for many symbols one after the other parses it once."""
    key = (path, tuple(args), options)
    tu = _lru.pop(key, None)
    if tu is None:
        tu = ci.Index.create().parse(path, args=args, options=options)
    _lru[key] = tu
    while len(_lru) > 4:
        _lru.pop(next(iter(_lru)))
    return tu


def job_cached(fn, salt=""):
    """Worker-side result cache for an audit whose `per_file(job)` parses inside the worker itself (two parses
    per file, own pool): `per_file = _clang.job_cached(per_file)`. The entry is keyed by the script, the function and
    `repr(job)` and is valid under the same conditions as `scan(cache=True)`: every file the parses included keeps
    its (mtime, size), and scripts, flags and command line are unchanged. `fn` must be a pure function of `job`."""
    import functools
    import hashlib
    import pickle
    import sys
    state = {}

    @functools.wraps(fn)
    def wrapper(job):
        if "--no-scan-cache" in sys.argv or "--rev" in sys.argv or os.environ.get("FZGX_SCAN_CACHE") == "0":
            return fn(job)   # --rev parses a throw-away copy of the tree: nothing to reuse
        if "env" not in state:
            state["env"] = _scan_env(salt)
        env = state["env"]
        name = SCAN_CACHE / (hashlib.sha1(repr((_fn_tag(fn), job, str(salt))).encode()).hexdigest()[:24] + ".pkl")
        try:
            e = pickle.loads(name.read_bytes())
            if e["env"] == env and all(os.stat(p).st_mtime_ns == mt and os.stat(p).st_size == sz
                                       for p, mt, sz in e["deps"]):
                return e["result"]
        except (OSError, ValueError, KeyError, EOFError, pickle.UnpicklingError, AttributeError, ImportError):
            pass
        import time
        t0 = time.time_ns()
        deps, orig = set(), ci.Index.parse

        def parse(self, path, *a, **k):
            tu = orig(self, path, *a, **k)
            deps.add(str(path))
            deps.update(i.include.name for i in tu.get_includes())
            return tu
        ci.Index.parse = parse
        try:
            res = fn(job)
        finally:
            ci.Index.parse = orig
        stats = _stable_stats(deps, t0)
        if stats is None or not _cacheable(res):
            return res
        try:
            SCAN_CACHE.mkdir(parents=True, exist_ok=True)
            tmp = name.with_suffix(f".{os.getpid()}.tmp")
            tmp.write_bytes(pickle.dumps({"env": env, "deps": stats, "result": res}, protocol=pickle.HIGHEST_PROTOCOL))
            os.replace(tmp, name)
        except (OSError, pickle.PicklingError):
            pass
        return res
    return wrapper
