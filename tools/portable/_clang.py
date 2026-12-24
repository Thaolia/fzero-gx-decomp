"""Shared libclang setup for the portable-types codemods (tools/portable/).

The codemods parse each C file the GFZE01 matching build compiles, as an LP64 AArch64 target, so
that a pointer stored in a 32-bit integer is visible as a type mismatch. They need the system
`clang` Python bindings (Debian/Ubuntu: python3-clang) and a libclang shared library; set
FZGX_LIBCLANG to its path when it is not one of the defaults below.
"""
import contextlib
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


def _speed_up_cindex():
    """Cheaper spellings of four things the Python bindings do for every cursor, none of which can change a result (an audit's walk makes
    millions of such calls; the parse itself is 0.2 s per file, the rest of a file's time is here):
      * `Cursor.is_null` (called by every null-guarded method and by `from_result`) compares the cursor with the null cursor through
        clang_equalCursors, which compares the kind first: another kind is never equal, so the call is skipped (the stock check
        runs when the kinds agree);
      * `from_id` of the enumerations (`Cursor.kind`, `Type.kind`...) builds the enum member through `Enum.__call__` each time: the same
        member is returned from a dict (an unknown id still raises: nothing is stored for it);
      * `Cursor.get_children` builds a ctypes callback per call: one callback serves all calls (the same list of the same cursors, each
        holding its translation unit);
      * the null guard of the other methods tests the kind in place instead of calling `is_null` (the same exception for a null cursor).
    A bindings build without these names keeps the stock code."""
    try:
        ci.conf.lib                     # loads the library now: the null cursor is made when it is registered
        null_kind = ci.conf.null_cursor._kind_id
        stock_is_null = ci.Cursor.is_null

        def is_null(self):
            return self._kind_id == null_kind and stock_is_null(self)

        visit = ci.conf.lib.clang_visitChildren

        def visitor(child, _parent, data):
            assert not child.is_null()
            child._tu = data[1]._tu
            data[0].append(child)
            return 1
        callback = ci.cursor_visit_callback(visitor)

        def get_children(self):
            if self.is_null():
                raise Exception("Tried calling method on a null-cursor.")
            children = []
            visit(self, callback, [children, self])
            return iter(children)

        for cls in ci.BaseEnumeration.__subclasses__():
            stock = cls.from_id.__func__
            if stock is not ci.BaseEnumeration.from_id.__func__:
                continue                # an enumeration with a from_id of its own keeps it

            def from_id(c, ident, stock=stock, seen={}):
                try:
                    return seen[ident]
                except KeyError:
                    seen[ident] = member = stock(c, ident)
                    return member
            cls.from_id = classmethod(from_id)
        def lean(guarded):
            """the null guard of `cursor_null_guard` with the kind test in place, one call less per method; None for another function"""
            code = getattr(guarded, "__code__", None)
            if code is None or guarded.__qualname__ != "cursor_null_guard.<locals>.inner" or code.co_freevars != ("func",):
                return None
            func = guarded.__closure__[0].cell_contents

            def inner(self, *args, **kwargs):
                if self._kind_id == null_kind and stock_is_null(self):
                    raise Exception("Tried calling method on a null-cursor.")
                return func(self, *args, **kwargs)
            return inner
        ci.Cursor.is_null = is_null
        ci.Cursor.get_children = get_children
        for name, attr in list(vars(ci.Cursor).items()):
            if isinstance(attr, property) and attr.fget is not None and (fget := lean(attr.fget)):
                setattr(ci.Cursor, name, property(fget, attr.fset, attr.fdel, attr.__doc__))
            elif (new := lean(attr)) is not None:
                setattr(ci.Cursor, name, new)
    except Exception:    # noqa: BLE001 - no library, another bindings version: the stock behaviour is the reference
        pass


_speed_up_cindex()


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


_NOREL = object()
_rel_memo = {}      # path as given -> rel(); the tree's symlinks and ROOT do not change while a process runs, and a walk asks for the same few files thousands of times (realpath: a third of a sibview parse)


def rel(path):
    """The path of a file of the repository relative to it (None outside). A generated PAL/JP fragment unit
    (`--regional`, tools/portable/regunits.py) reads as the `*_regional.c` it was cut from: the stable file of its rows."""
    key = path if isinstance(path, str) else str(path)
    r = _rel_memo.get(key, _NOREL)
    if r is _NOREL:
        r = _rel_memo[key] = _rel(path)
    return r


def _rel(path):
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

# Bump when the layout of an entry or the meaning of its key changes (the scripts' digests do not see this part of the file).
SCAN_CACHE_VERSION = 3


@contextlib.contextmanager
def cpu_slot():
    """One of FZGX_SLOTS tokens (files `slot<i>` of the directory FZGX_SLOT_DIR, taken with flock) for the duration of a
    parse: auditall.py runs several audits at once, each with a pool of workers, and the tokens bound the parsers of ALL of them
    to the machine's budget, so that the one audit still running at the end of a run is not left on its fixed share. No-op
    without FZGX_SLOT_DIR (every audit run by hand). The lock goes away with the process that holds it."""
    d = os.environ.get("FZGX_SLOT_DIR")
    if not d:
        yield
        return
    import fcntl
    import random
    import time
    n = max(1, int(os.environ.get("FZGX_SLOTS") or os.cpu_count() or 1))
    while True:
        start = random.randrange(n)
        for k in range(n):
            try:
                fd = os.open(os.path.join(d, f"slot{(start + k) % n}"), os.O_RDWR | os.O_CREAT, 0o600)
            except OSError:
                continue
            try:
                fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
            except OSError:
                os.close(fd)
                continue
            try:
                yield
            finally:
                os.close(fd)
            return
        time.sleep(0.05)


def slotted(fn):
    """`fn` run under `cpu_slot()`: for a pool job of an audit that is CPU-bound but does not go through `scan`/`job_cached`."""
    import functools

    @functools.wraps(fn)
    def wrapper(*a, **k):
        with cpu_slot():
            return fn(*a, **k)
    return wrapper


def _record_stat(kind, detail=""):
    """One line `kind<TAB>detail` appended to FZGX_SCAN_STATS (auditall.py's per-audit cache report): hit, none (no entry),
    env (scripts, flags or command line changed), dep (a file the parse read changed: the path), off (cache disabled); a hit read from the
    original checkout of a work copy has the detail `origin:FILE`; and `done` for each
    file that was parsed and extracted (auditall.py reads the file's age as the audit's progress: a cold run is long, not stuck)."""
    f = os.environ.get("FZGX_SCAN_STATS")
    if not f:
        return
    try:
        fd = os.open(f, os.O_WRONLY | os.O_APPEND | os.O_CREAT, 0o644)
        try:
            os.write(fd, f"{kind}\t{detail}\n".encode())
        finally:
            os.close(fd)
    except OSError:
        pass


_sha_memo = {}


def _file_sha(p):
    """sha1 of a file's content (None when unreadable), memoized in this process by (mtime, size)."""
    import hashlib
    try:
        st = os.stat(p)
    except OSError:
        return None
    key = (st.st_mtime_ns, st.st_size)
    e = _sha_memo.get(p)
    if e is not None and e[0] == key:
        return e[1]
    try:
        sha = hashlib.sha1(Path(p).read_bytes()).hexdigest()
    except OSError:
        return None
    _sha_memo[p] = (key, sha)
    return sha


def _stat_memo(memo, p):
    """(mtime_ns, size) of `p` or False, looked up once per `memo` (a scan asks for the same headers thousands of times)."""
    st = memo.get(p)
    if st is None:
        try:
            s = os.stat(p)
            st = (s.st_mtime_ns, s.st_size)
        except OSError:
            st = False
        memo[p] = st
    return st


def _deps_check(deps, memo):
    """(status, deps to store, path): "ok" while every dependency has the (mtime, size) it had, or at least the content (sha1)
    it had: a header rewritten with the same text (git checkout, a rebuild of build/include, a `touch`) does not invalidate; the
    refreshed list (new mtimes) comes back as the second item when one such file was met. "dep" and the first path that changed
    otherwise. An entry from before the content hashes (3-tuples) is judged by (mtime, size) alone."""
    out, changed = [], False
    for ent in deps:
        p, mt, sz = ent[0], ent[1], ent[2]
        st = _stat_memo(memo, p)
        if st is False:
            return "dep", None, p
        if st == (mt, sz):
            out.append(ent)
            continue
        sha = ent[3] if len(ent) > 3 else None
        if sha is None or _file_sha(p) != sha:
            return "dep", None, p
        out.append((p, st[0], st[1], sha))
        changed = True
    return "ok", (out if changed else None), None


def _stable_stats(deps, t0):
    """(path, mtime_ns, size, sha1) of every dependency, or None when one of them was written after `t0` (the
    start of the parse; 100 ms of slack for the filesystem's timestamp granularity): the result may have been
    computed from the old text under the new mtime, and nothing would ever invalidate it."""
    out = []
    try:
        for p in sorted(deps):
            st = os.stat(p)
            if st.st_mtime_ns >= t0 - 100_000_000:
                return None
            sha = _file_sha(p)
            if sha is None:
                return None
            out.append((p, st.st_mtime_ns, st.st_size, sha))
    except OSError:
        return None
    return out


def _scan_one(job):
    with cpu_slot():
        return _scan_one_unlimited(job)


def _scan_one_unlimited(job):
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


def _scan_env(salt, shared=None):
    """Everything besides the file's own text that `per_file` may depend on: the digest of the audit scripts (every module of
    tools/portable loaded in this process and the siblings they import, tools/portable/_digest.py: the behaviour of the code,
    not its comments, docstrings or `__main__` blocks, and for _clang.py not the cache machinery), the parse flags, the
    command line (without file names and outputs), the libclang in use and the caller's own `salt`.
    `shared` (the path of the module that defines `per_file`, `job_cached(shared=True)`): an extraction that several audits
    read from one entry. The digest is then the static import closure of that module (not the entry point that happens to be
    running, not its `__main__` block) and the command line is left out: the entry is a function of the job and the module."""
    import hashlib
    import _digest
    h = hashlib.sha1()
    if shared:
        h.update(f"v{SCAN_CACHE_VERSION}shared".encode() + _digest.closure_digest(shared, main=False).encode())
        h.update(repr((ARGS, str(_lib), os.stat(_lib).st_mtime_ns if _lib else 0, str(salt))).encode())
        return h.hexdigest()
    h.update(f"v{SCAN_CACHE_VERSION}".encode() + _digest.loaded_digest().encode())
    skip, args = False, []
    for a in sys.argv[1:]:
        if skip:
            skip = False
        elif a in ("--json", "--md", "--jobs", "--raw", "--from-raw", "--only"):    # --only narrows a report (r790): the entries of a file are the same
            skip = True
        elif (not a.endswith(".c") or "=" in a) and a not in ("--list", "--first-reader"):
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


def _scan_cache_load(fn, path, options, salt, env, memo=None, job=None, shared=None):
    """(result or None, why, deps to store): why is "hit", "none" (no usable entry), "env" or "dep:<path>"; deps to store is not
    None when the entry is valid by content only (its mtimes are stale: store it again). `job` (job_cached, `shared` its module
    path) names the entry instead of `path`.

    An entry written by the same code with `--regional` present or absent is usable (the flag only chooses the files). In a work
    copy (mkworkcopy.sh writes the original's root in .fzgx/workcopy; FZGX_SCAN_ORIGIN=ROOT overrides it, 0 turns this off)
    a miss is looked up in the original's scan cache too, READ ONLY ("hit:origin"): the name, the env, the dependencies and the
    result carry absolute paths, which are rewritten between the two roots, and every dependency is checked against the files of
    THIS copy, so an entry is used only where the copy's text is the text it was made from. Without it each new copy parsed the
    whole tree again, over the audit budget of portcheck.py."""
    import hashlib
    import io
    import pickle

    def moved(obj, old, new):
        """`obj` with the root `old` of every string replaced by `new`; containers and classes go through pickle."""
        class Out(pickle.Pickler):
            def persistent_id(self, o):
                if type(o) is str and old in o:
                    return new if o == old else o.replace(old + "/", new + "/")
                return None

        class In(pickle.Unpickler):
            def persistent_load(self, pid):
                return pid
        buf = io.BytesIO()
        Out(buf, pickle.HIGHEST_PROTOCOL).dump(obj)
        buf.seek(0)
        return In(buf).load()

    def envs(there, out):
        """the env fingerprints an entry may carry: this run's, with `--regional` present and absent, computed with the paths of
        the checkout that wrote it (_scan_env, or the function an audit's scan module put in its place, reads ARGS and argv).
        Once per run: a fingerprint reads the scripts again."""
        argv, args = sys.argv[:], ARGS[:]
        key = (there, shared, str(salt), tuple(argv), tuple(args))
        known = _worker.setdefault("envs", {})
        if key not in known:
            bare = [a for a in argv if a != "--regional"]
            try:
                if there is not None:
                    ARGS[:] = out(args)
                known[key] = set()
                for v in ((argv,) if shared else (argv, bare, bare + ["--regional"])):
                    sys.argv[:] = v
                    known[key].add(_scan_env(out(salt), shared))
            finally:
                sys.argv[:] = argv
                ARGS[:] = args
        return known[key]

    def lookup(cache, here, there):
        """the entry of `cache`, written by a checkout at `there` (None: here)"""
        def out(obj):
            return obj if there is None or here not in repr(obj) else moved(obj, here, there)
        if job is None:
            name = _scan_cache_name(fn, out(path), options, out(salt)).name
        else:
            key = (_fn_tag(fn)[:2] if shared else _fn_tag(fn), out(job), str(out(salt)))
            name = hashlib.sha1(repr(key).encode()).hexdigest()[:24] + ".pkl"
        try:
            e = pickle.loads((cache / name).read_bytes())
            if not (there is None and e["env"] == env) and e["env"] not in envs(there, out):
                return None, "env", None
            deps, result = e["deps"], e["result"]
            if there is not None:
                deps = moved(deps, there, here)
            status, fresh, bad = _deps_check(deps, {} if memo is None else memo)
            if status != "ok":
                return None, "dep:" + str(bad), None
            if there is not None:
                return moved(result, there, here), "hit:origin", None     # never written back into the original
            return result, "hit", fresh
        except FileNotFoundError:
            return None, "none", None
        except (OSError, ValueError, KeyError, EOFError, pickle.UnpicklingError, AttributeError, ImportError):
            return None, "none", None

    here = str(ROOT)
    res = lookup(SCAN_CACHE, here, None)
    if res[1] == "hit":
        return res
    origin = os.environ.get("FZGX_SCAN_ORIGIN")
    if origin is None:
        try:
            origin = (ROOT / ".fzgx/workcopy").read_text().strip()
        except OSError:
            origin = ""
    if origin in ("", "0") or str(Path(origin).resolve()) == here:
        return res
    origin = str(Path(origin).resolve())
    other = lookup(Path(origin) / ".fzgx/portable/scan_cache", here, origin)
    if other[1] == "hit:origin":
        return other
    return res if res[1] != "none" else other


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
    file it includes keep their content (the (mtime, size) of each is the fast path, its sha1 the fallback), and the audit
    scripts (their code, see `_scan_env`), flags and command line are unchanged. Only for a
    module-level `per_file` that is a pure function of (tu, path): pass in `salt` whatever else it reads (globals
    computed in `main`). `--no-scan-cache` or FZGX_SCAN_CACHE=0 turn it off. Not seen: a header that appears on the
    include path ahead of one already used (a missing file never enters the dependency list). FZGX_SCAN_STATS=FILE
    appends one line per file (hit/none/env/dep) for auditall.py's report; FZGX_SLOT_DIR bounds the parsers (`cpu_slot`).
    """
    import multiprocessing
    import sys
    jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count() or 1
    if cache and ("<locals>" in per_file.__qualname__ or "--no-scan-cache" in sys.argv
                  or os.environ.get("FZGX_SCAN_CACHE") == "0"):
        cache = False
        _record_stat("off", per_file.__qualname__)
    env = _scan_env(salt) if cache else None
    hits, refresh, memo = {}, {}, {}
    if cache:
        for f in files:
            r, why, fresh = _scan_cache_load(per_file, f, options, salt, env, memo)
            if why.startswith("hit"):
                hits[f] = r
                if fresh is not None:
                    refresh[f] = fresh
            _record_stat(why.split(":")[0], why[4:] if why.startswith("dep:") else ("origin:" + f if why == "hit:origin" else f))
    todo = [f for f in files if f not in hits]
    work = [(per_file, f, options, cache) for f in todo]
    if jobs <= 1 or not work:
        results = map(_scan_one, work)
        pool = None
    else:
        pool = multiprocessing.get_context("fork").Pool(min(jobs, len(work)))
        results = pool.imap(_scan_one, work, chunksize=4)
    try:
        fresh_it = iter(results)
        for n, f in enumerate(files, 1):
            if f in hits:
                r = hits[f]
                if f in refresh:        # valid by content: write the entry again with the current mtimes
                    _scan_cache_store(per_file, f, options, salt, env, r, refresh[f])
            else:
                r = next(fresh_it)
                if cache:
                    r, deps = r
                    _scan_cache_store(per_file, f, options, salt, env, r, deps)
                    _record_stat("done", f)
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




def job_cached(fn, salt="", shared=False):
    """Worker-side result cache for an audit whose `per_file(job)` parses inside the worker itself (two parses
    per file, own pool): `per_file = _clang.job_cached(per_file)`. The entry is keyed by the script, the function and
    `repr(job)` and is valid under the same conditions as `scan(cache=True)`: every file the parses included keeps
    its content, and scripts, flags and command line are unchanged. `fn` must be a pure function of `job`. The parse itself
    runs under `cpu_slot()`.

    shared=True: one entry for every audit that calls `fn` (cbview_audit.per_file serves cbview, cbsize and viewshift): the
    key does not carry the entry point or the command line, the environment is the digest of the import closure of the module
    that defines `fn` (`_scan_env(shared=...)`), and a miss takes a per-entry file lock, so that two audits running at the
    same time (auditall.py) do not extract the same file twice: the second waits (without holding a CPU slot), then finds the
    entry. `fn` must then not depend on the command line (the flags are in `job`)."""
    import functools
    import hashlib
    import pickle
    import sys
    state = {}
    mod = sys.modules.get(fn.__module__)
    src = (str(Path(getattr(mod, "__file__", None) or fn.__module__).resolve()) if shared else None)

    @functools.wraps(fn)
    def wrapper(job):
        if "--no-scan-cache" in sys.argv or "--rev" in sys.argv or os.environ.get("FZGX_SCAN_CACHE") == "0":
            with cpu_slot():
                return fn(job)   # --rev parses a throw-away copy of the tree: nothing to reuse
        if "env" not in state:
            state["env"] = _scan_env(salt, src)
            state["memo"] = {}
        env = state["env"]
        tag = _fn_tag(fn)[:2] if shared else _fn_tag(fn)
        name = SCAN_CACHE / (hashlib.sha1(repr((tag, job, str(salt))).encode()).hexdigest()[:24] + ".pkl")
        def lookup():
            return _scan_cache_load(fn, None, 0, salt, env, state["memo"], job=job, shared=src)
        res, why, fresh = lookup()
        lock = None
        if not why.startswith("hit") and shared:
            try:
                import fcntl
                (SCAN_CACHE / "locks").mkdir(parents=True, exist_ok=True)
                lock = os.open(SCAN_CACHE / "locks" / (name.stem + ".lock"), os.O_RDWR | os.O_CREAT, 0o600)
                fcntl.flock(lock, fcntl.LOCK_EX)         # released when the descriptor is closed (or the process dies)
                res, why, fresh = lookup()               # another audit may have extracted it meanwhile: a hit, not a parse
            except OSError:
                lock = None
        detail = str(job[1] if len(job) > 1 else job)[:200]
        _record_stat(why.split(":")[0], why[4:] if why.startswith("dep:") else ("origin:" + detail if why == "hit:origin" else detail))
        try:
            if why.startswith("hit"):
                if fresh is not None:
                    try:
                        tmp = name.with_suffix(f".{os.getpid()}.tmp")
                        tmp.write_bytes(pickle.dumps({"env": env, "deps": fresh, "result": res},
                                                     protocol=pickle.HIGHEST_PROTOCOL))
                        os.replace(tmp, name)
                    except (OSError, pickle.PicklingError):
                        pass
                return res
            import time
            with cpu_slot():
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
            _record_stat("done", str(job[1] if len(job) > 1 else job)[:200])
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
        finally:
            if lock is not None:
                os.close(lock)
    return wrapper
