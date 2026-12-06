"""What an audit's cached result depends on, as digests (stdlib only: auditall.py imports it without libclang).

Two cache layers key on the audit scripts: the per-file parse cache of _clang.py (`scan(cache=True)`, `job_cached`) and the
per-tool result cache of auditall.py. A byte hash of the scripts made every edit of a script (a docstring, a comment, the
`main()` of a module another audit only imports for a helper) throw away the result of every file it parsed: hours for
cbview/cbsize. The digests below are of the *behaviour* the interpreter sees:

  module_digest(path)      sha1 of the parsed module: comments, whitespace and docstrings do not count; for a module that is
                           imported (not the audit's own entry point) the `if __name__ == "__main__":` block does not either,
                           it never runs on import. For _clang.py the functions that only move results in and out of the
                           cache (CACHE_ONLY below: cache keys, the pool, the CPU slots) do not count: they cannot change
                           what one file yields. A file that does not parse is hashed as bytes (never a false hit).
  closure(path)            the sibling modules of tools/portable that `path` imports, transitively (every `import` and
                           `from ... import` of the tree, also inside a function: a lazy import is a dependency too).
  closure_digest(path, main=...)   one digest of the above, the entry point being `path` itself.

An AST that dumps the same runs the same, except for code that reads its own source text or its docstring as data; none of the
audits does (grep `__file__` / `__doc__`: the former only to find siblings, the latter only for --help).
"""
import ast
import hashlib
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent

# Top-level names of _clang.py that cannot change the result of a parse: they only decide where a result is stored, how many
# processes parse and when. (A name added there later is not listed here: the digest then changes, which is the safe side.)
CACHE_ONLY = frozenset({
    "_stable_stats", "_scan_env", "_fn_tag", "_scan_cache_name", "_scan_cache_load", "_cacheable", "_scan_cache_store",
    "scan", "job_cached", "cpu_slot", "slotted", "_stat_memo", "_file_sha", "_deps_check", "_record_stat", "parse_memo",
    "SCAN_CACHE", "SCAN_CACHE_VERSION", "_worker",
})

_memo = {}
_dmemo = {}
_LOGIC = hashlib.sha1(Path(__file__).read_bytes()).hexdigest()      # what the persistent memo was computed with
_disk = {}          # persistent memo (use_disk_memo): path -> {"mt", "sz", "imp": [...], "d0": digest, "d1": digest of the entry point}
_disk_path = None
_disk_dirty = False


def use_disk_memo(path):
    """Keep the parse results (imports, digests) of the modules between runs in the JSON file `path`, keyed by (mtime, size):
    a run that changed no script does not parse a hundred modules again. `save_disk_memo()` writes it."""
    global _disk, _disk_path
    import json
    _disk_path = str(path)
    try:
        _disk = json.loads(Path(path).read_text())
    except (OSError, ValueError):
        _disk = {}
    if _disk.get("__logic__") != _LOGIC:      # the digests were made by another version of this file: its rules may differ
        _disk = {"__logic__": _LOGIC}


def save_disk_memo():
    global _disk_dirty
    if _disk_path and _disk_dirty:
        import json
        import os
        try:
            tmp = _disk_path + f".{os.getpid()}.tmp"
            Path(tmp).write_text(json.dumps(_disk))
            os.replace(tmp, _disk_path)
            _disk_dirty = False
        except OSError:
            pass


def _disk_entry(p):
    """The persistent entry of `p` (fresh when the file changed), and its (mtime, size)."""
    global _disk_dirty
    st = Path(p).stat()
    e = _disk.get(str(p))
    if e is None or e.get("mt") != st.st_mtime_ns or e.get("sz") != st.st_size:
        e = _disk[str(p)] = {"mt": st.st_mtime_ns, "sz": st.st_size}
        _disk_dirty = True
    return e


def _is_main_guard(node):
    if not isinstance(node, ast.If):
        return False
    t = node.test
    return (isinstance(t, ast.Compare) and isinstance(t.left, ast.Name) and t.left.id == "__name__"
            and len(t.comparators) == 1 and isinstance(t.comparators[0], ast.Constant) and t.comparators[0].value == "__main__")


def _strip_docstrings(tree):
    for node in ast.walk(tree):
        if isinstance(node, (ast.Module, ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
            body = node.body
            if (body and isinstance(body[0], ast.Expr) and isinstance(body[0].value, ast.Constant)
                    and isinstance(body[0].value.value, str)):
                node.body = body[1:] or [ast.Pass()]


def _names_bound(node):
    if isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
        return [node.name]
    if isinstance(node, ast.Assign):
        return [t.id for t in node.targets if isinstance(t, ast.Name)]
    if isinstance(node, (ast.AnnAssign, ast.AugAssign)) and isinstance(node.target, ast.Name):
        return [node.target.id]
    return []


def _parse(path):
    """(tree or None, raw bytes, imported module names) of a file; memoized by (path, mtime, size)."""
    p = Path(path)
    st = p.stat()
    key = (str(p), st.st_mtime_ns, st.st_size)
    hit = _memo.get(key)
    if hit is not None:
        return hit
    raw = p.read_bytes()
    try:
        tree = ast.parse(raw)
    except (SyntaxError, ValueError):
        tree = None
    names = set()
    if tree is not None:
        for n in ast.walk(tree):
            if isinstance(n, ast.Import):
                names.update(a.name.split(".")[0] for a in n.names)
            elif isinstance(n, ast.ImportFrom) and n.module and not n.level:
                names.add(n.module.split(".")[0])
                names.update(a.name for a in n.names)       # `from tools import x`-style sibling imports
            elif isinstance(n, ast.Call) and getattr(n.func, "id", getattr(n.func, "attr", "")) == "__import__" and n.args \
                    and isinstance(n.args[0], ast.Constant) and isinstance(n.args[0].value, str):
                names.add(n.args[0].value.split(".")[0])
    _memo[key] = (tree, raw, names)
    return _memo[key]


def module_digest(path, main=False):
    """See the module docstring. `main`: the file is the process's entry point (its `__main__` block runs)."""
    global _disk_dirty
    p = Path(path)
    st = p.stat()
    key = (str(p), main, st.st_mtime_ns, st.st_size)
    if key not in _dmemo:
        e = _disk_entry(p) if _disk_path else {}
        dk = "d1" if main else "d0"
        if dk not in e:
            e[dk] = _module_digest(p, main)
            _disk_dirty = True
        _dmemo[key] = e[dk]
    return _dmemo[key]


def _module_digest(p, main):
    tree, raw, _ = _parse(p)
    return _tree_digest(tree, raw, p.name, main)


def source_digest(raw, name, main=False):
    """module_digest of a text that is not on disk (the version of a file in another revision)."""
    try:
        tree = ast.parse(raw)
    except (SyntaxError, ValueError):
        tree = None
    return _tree_digest(tree, raw, name, main)


def _tree_digest(tree, raw, name, main):
    if tree is None:
        return hashlib.sha1(b"raw:" + raw).hexdigest()
    body = list(tree.body)
    if not main:
        body = [n for n in body if not _is_main_guard(n)]
    if name == "_clang.py":
        body = [n for n in body if not any(nm in CACHE_ONLY for nm in _names_bound(n))]
    mod = ast.Module(body=body, type_ignores=[])
    _strip_docstrings(mod)
    return hashlib.sha1(("ast:" + ast.dump(mod)).encode()).hexdigest()


def _imports(p):
    global _disk_dirty
    e = _disk_entry(p) if _disk_path else {}
    if "imp" not in e:
        e["imp"] = sorted(_parse(p)[2])
        _disk_dirty = True
    return e["imp"]


def closure(path, base=HERE):
    """Paths of the sibling modules `path` imports (itself first), transitively."""
    seen, todo = {}, [Path(path).resolve()]
    while todo:
        p = todo.pop()
        if p in seen or not p.exists():
            continue
        seen[p] = True
        if p.suffix != ".py":
            continue
        for name in _imports(p):
            q = base / (name + ".py")
            if q.exists():
                todo.append(q.resolve())
    return list(seen)


def closure_digest(path, main=True, base=HERE):
    """One digest of the entry point `path` and its sibling imports (an imported module without its `__main__` block)."""
    path = Path(path).resolve()
    h = hashlib.sha1()
    for p in sorted(closure(path, base)):
        h.update(p.name.encode())
        h.update(module_digest(p, main=(main and p == path)).encode())
    return h.hexdigest()


def loaded_digest(entry_name="__main__", base=HERE):
    """Digest of every module of tools/portable that this process loaded, plus the sibling modules those import statically
    (a lazy import not yet run is a dependency as well). The entry point (module `__main__`) counts with its `__main__`
    block: its `main()` may set the globals a `per_file` reads."""
    paths, main_path = {}, None
    for name, mod in sorted(sys.modules.items()):
        f = getattr(mod, "__file__", None)
        if f and Path(f).resolve().parent == base:
            p = Path(f).resolve()
            paths[p] = True
            if name == entry_name:
                main_path = p
    for p in list(paths):
        for q in closure(p, base):
            paths[q] = True
    h = hashlib.sha1()
    for p in sorted(paths):
        h.update(p.name.encode() + module_digest(p, main=(p == main_path)).encode())
    return h.hexdigest()


if os.environ.get("FZGX_DIGEST_MEMO"):      # auditall.py's memo (read only here: a process that parses writes nothing)
    use_disk_memo(os.environ["FZGX_DIGEST_MEMO"])
