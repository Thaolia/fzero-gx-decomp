"""Files of tools/portable that an audit's run can read, found by static analysis (stdlib only; auditall.py --wiring uses it).

The cache of an audit (auditall.py `tool_fp`) holds the content of its script, of the sibling modules it imports and of DEPS. A data
file (`*_triage.json`, `portflags.json`) or a script started with subprocess is not an import: when the audit reads it and DEPS does
not name it, editing it does not run the audit again and the cached rows go on being reported (the hole the triage files of
threadsites/leakpair/staleobj had before r730: the check only looked for the audit's own script naming a triage file).

`reads(entry)` returns {file name of tools/portable: [module that names it]} for the names that CODE REACHABLE from the audit names:
  * the module-level code of the entry point (its `__main__` block included) and of every sibling module it imports (it runs on import);
  * every function or method those reach, by name: a call, a reference (`pool.map(worker, ...)`, `key=f`), `alias.f` of an imported
    module, `from m import f`, and any `.attr` that is the name of a function or method of the closure (over-approximation);
  * "named" = a string constant (or a piece of an f-string) that holds `name.json/.py/.sh/.c/.h/.txt` and whose basename is a file of
    tools/portable/.
BLIND SPOTS (static analysis; a path built at run time is invisible): a glob (`HERE.glob("*_triage.json")`), an f-string or `+` that
assembles a name, `getattr`, a callable held in a dict or passed through a variable of another module, a file opened by a program the
audit starts that is not a Python script of tools/portable. The cross-check is dynamic (an audit hook logging `open`, r730: see the
report), and a new reader of that kind goes into DEPS by hand.
An imported module's `__main__` block does not run, so the `--triage` default of `viewshift_audit.py` (read by its own `main`) is not a
dependency of the audit that imports `viewshift_audit` for a helper: that is the false positive this reachability exists to avoid.
"""
import ast
import re
from pathlib import Path

import _digest

HERE = Path(__file__).resolve().parent
NAME = re.compile(r"[\w.-]*\w\.(?:json|py|sh|c|h|txt)\b")


def _defs(tree):
    """({name: [node]} of the functions, {name: [node]} of the methods) of a module; nested functions belong to their parent's node."""
    funcs, meths = {}, {}
    for top in tree.body:
        if isinstance(top, (ast.FunctionDef, ast.AsyncFunctionDef)):
            funcs.setdefault(top.name, []).append(top)
        elif isinstance(top, ast.ClassDef):
            for n in top.body:
                if isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef)):
                    meths.setdefault(n.name, []).append(n)
    return funcs, meths


def _toplevel(tree, main):
    """Statements that run when the module runs: the module's own, not the bodies of functions or methods."""
    out = []
    for s in tree.body:
        if isinstance(s, (ast.FunctionDef, ast.AsyncFunctionDef)):
            out += [d for d in s.decorator_list] + [a for a in (s.args.defaults + s.args.kw_defaults) if a is not None]
        elif isinstance(s, ast.ClassDef):
            out += s.decorator_list + s.bases
            for n in s.body:
                if isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef)):
                    out += [a for a in (n.args.defaults + n.args.kw_defaults) if a is not None]
                else:
                    out.append(n)
        elif _digest._is_main_guard(s):
            if main:
                out += s.body
        else:
            out.append(s)
    return out


def _strings(nodes):
    """File-like names in the string constants of `nodes`, docstrings and bare string statements apart (they document, never open)."""
    out = set()
    for node in nodes:
        skip = {id(n.value) for n in ast.walk(node) if isinstance(n, ast.Expr) and isinstance(n.value, ast.Constant)}
        for n in ast.walk(node):
            if id(n) in skip:
                continue
            if isinstance(n, ast.Constant) and isinstance(n.value, str) and len(n.value) < 400:
                out.update(Path(m).name for m in NAME.findall(n.value))
    return out


_memo = {}


def _summary(p):
    """What the traversal needs of one module, memoized by (path, mtime, size): per node (`top`, `top_main`, `f:NAME`, `m:NAME`) the file-like
    strings, the Name ids and the (receiver, attribute) pairs; the imports (`alias`: name -> module, `from`: name -> (module, name))."""
    st = Path(p).stat()
    key = (str(p), st.st_mtime_ns, st.st_size)
    if key in _memo:
        return _memo[key]
    tree = _digest._parse(p)[0]
    alias, frm, imported = {}, {}, set()
    funcs, meths = _defs(tree)
    for n in ast.walk(tree):
        if isinstance(n, ast.Import):
            for a in n.names:
                alias[a.asname or a.name] = a.name
                imported.add((a.asname or a.name).split(".")[0])
        elif isinstance(n, ast.ImportFrom) and n.module and not n.level:
            for a in n.names:
                frm[a.asname or a.name] = (n.module, a.name)

    def node(nodes):
        names, attrs = set(), set()
        for nd in nodes:
            for n in ast.walk(nd):
                if isinstance(n, ast.Name):
                    names.add(n.id)
                elif isinstance(n, ast.Attribute):
                    attrs.add((n.value.id if isinstance(n.value, ast.Name) else None, n.attr))
        return {"strings": _strings(nodes), "names": names, "attrs": attrs}
    out = {"alias": alias, "from": frm, "ext": imported, "funcs": set(funcs), "meths": set(meths),
           "nodes": {"top": node(_toplevel(tree, False)), "top_main": node(_toplevel(tree, True))}}
    for f, nodes in funcs.items():
        out["nodes"]["f:" + f] = node(nodes)
    for f, nodes in meths.items():
        out["nodes"]["m:" + f] = node(nodes)
    _memo[key] = out
    return out


def reads(entry, base=HERE):
    """See the module docstring."""
    entry = Path(entry).resolve()
    mods = {p.stem: p for p in _digest.closure(entry, base) if p.suffix == ".py" and _digest._parse(p)[0] is not None}
    info = {name: _summary(p) for name, p in mods.items()}
    anyfn = {}
    for name, i in info.items():
        for f in i["meths"]:
            anyfn.setdefault(f, set()).add(name)
    seen, found = set(), {}
    todo = [(name, "top_main" if p == entry else "top") for name, p in mods.items()]
    while todo:
        mod, key = todo.pop()
        if (mod, key) in seen:
            continue
        seen.add((mod, key))
        i = info[mod]
        nd = i["nodes"].get(key)
        if nd is None:
            continue
        for s in nd["strings"]:
            if (base / s).exists():
                found.setdefault(s, set()).add(mods[mod].name)
        for nm in nd["names"]:
            if nm in i["funcs"]:
                todo.append((mod, "f:" + nm))
            if nm in i["from"]:
                m2, f2 = i["from"][nm]
                if m2 in info and f2 in info[m2]["funcs"]:
                    todo.append((m2, "f:" + f2))
        for recv, attr in nd["attrs"]:
            if recv is not None and i["alias"].get(recv) in info:
                m2 = i["alias"][recv]
                if attr in info[m2]["funcs"]:
                    todo.append((m2, "f:" + attr))
            elif attr in anyfn and not (recv is not None and recv in i["ext"] and i["alias"].get(recv) not in info
                                       and recv not in i["from"]):
                todo.extend((m2, "m:" + attr) for m2 in anyfn[attr])      # a method of any class of the closure
    return {k: sorted(v) for k, v in found.items()}


def missing(entry, held, ignore=(), ok=(), base=HERE):
    """Files of tools/portable that the audit `entry` reads or starts and that its cache fingerprint does not hold: [(file, [modules
    that name it])]. `held` = the names the fingerprint covers (DEPS, the shared modules and flags); the closure of the script and
    of every held script is added here (their digests are in the fingerprint). A script the audit starts (subprocess, `[sys.executable,
    "x.py"]`), held or not, is FOLLOWED: the data it reads must be held too (linkcheck starts mwcc_objs.py and extsize_audit.py, which
    DEPS holds: what THEY read is checked all the same). `ignore` = names never reported (auditall.py: the adapters, which the cache
    keeps out of the fingerprint on purpose); `ok` = names reached and accepted on purpose (not reported, not followed).
    Returns ([(file, [modules])], the names of `ok` that the code does reach)."""
    entry = Path(entry).resolve()
    imported = {p.name for p in _digest.closure(entry, base)}
    covered = set(imported)
    for h in held:
        if (base / h).exists() and h.endswith(".py"):
            covered |= {p.name for p in _digest.closure(base / h, base)}
        covered.add(h)
    out, todo, seen, hit = {}, [entry], set(), set()
    while todo:
        script = todo.pop()
        if script in seen:
            continue
        seen.add(script)
        for f, mods in reads(script, base).items():
            if f in ignore:
                continue
            if f in ok:
                hit.add(f)
                continue
            if f.endswith(".py") and f not in imported:
                todo.append((base / f).resolve())      # a script the audit starts: follow it, held or not
            if f in covered:
                continue
            out.setdefault(f, set()).update(mods)
    return sorted((f, sorted(m)) for f, m in out.items()), hit
