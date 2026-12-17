"""A PAL/JP fragment's row takes the closing reason of the same row of its USA twin (r820; used by uidx_audit and idxext_audit).

The `*_regional.c` / `regional/*.c` files keep the PAL/JP copies of USA functions (config/GFZE01/regional_fragments.json). An audit's rows
for a copy repeat the rows of the USA function, and the USA rows were read and closed by a person (`*_triage.json`). `twin_inherit` closes a
fragment's row with the USA reason when what the audit's row rests on is the same text:
  - the same function name, table and node (the node's name without the file of its function);
  - the same producer of the value (`same_source`: the producer's function of the same file after `twin_name`, the two files being two copies
    of one function the producer's text must be identical too);
  - the sink function's own text identical (comments and white space aside).
It does NOT compare the callers between the producer and the sink: those are the same functions in both builds only when the audit's
producer is, and the closing reason of the USA row names what a person read there. A fragment whose function differs in any word (a line number
passed to an assert, a spelling of a bit insert) stays open for a person to read or to close with its own entry.
No libclang and no triage file here: pure text, so the audits that import it keep their cache closure.
"""
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path.cwd().resolve()     # as _clang.ROOT: the audits run from the repository root (or from the tree of `--rev`)

_FN_TEXT = {}


def fn_text(rel, fn):
    """The text of the definition of `fn` in the source file `rel` (comments dropped, white space collapsed, the lines kept), or None when
    the file holds no such definition. Text only: the twin rule below compares a PAL/JP fragment with its USA twin."""
    key = (rel, fn)
    if key not in _FN_TEXT:
        text = None
        try:
            src = (ROOT / rel).read_text(encoding="utf-8", errors="replace")
        except OSError:
            src = ""
        src = re.sub(r"/\*.*?\*/", "", src, flags=re.S)
        src = re.sub(r"//[^\n]*", "", src)
        for m in re.finditer(r"^[A-Za-z_][^\n;]*\b%s\s*\([^;{]*\)\s*\{" % re.escape(fn), src, re.M):
            depth, j = 0, m.end() - 1
            while j < len(src):
                if src[j] == "{":
                    depth += 1
                elif src[j] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            else:
                continue
            body = src[m.start():j + 1]
            text = [re.sub(r"\s+", " ", ln).strip() for ln in body.split("\n") if ln.strip()]
            break
        _FN_TEXT[key] = text
    return _FN_TEXT[key]


def is_regional(rel):
    """A PAL/JP fragment: the copy of a USA function that the regional builds compile instead (config/GFZE01/regional_fragments.json)."""
    return rel.endswith("_regional.c") or "/regional/" in rel


def twin_name(rel):
    """The USA name of a PAL/JP fragment's file (`dol/pad/regional/Pad_pal57_r1.c` -> `dol/pad/Pad.c`, `rel/main_rel/game_pal32k_regional.c` -> `game.c`)."""
    return re.sub(r"(?:_pal\d*[a-z]*)?(?:_r\d+)?(?:_regional)?\.c$", ".c", rel.replace("/regional/", "/"))


_SRC_AT = re.compile(r"(\S+\.c):(\w+):(\d+)\s*$")


def same_source(a, b):
    """Two descriptions of where a value comes from (`... at FILE:FN:LINE`, or `FILE:FN:LINE`) name the same producer: the same function of the same
    file after twin_name (the line may differ between a fragment and its twin), and when the two files are two copies, the same function text."""
    ma, mb = _SRC_AT.search(a), _SRC_AT.search(b)
    if not ma or not mb:
        return a == b
    if ma.group(2) != mb.group(2) or twin_name(ma.group(1)) != twin_name(mb.group(1)):
        return False
    if ma.group(1) == mb.group(1):
        return True
    ta, tb = fn_text(ma.group(1), ma.group(2)), fn_text(mb.group(1), mb.group(2))
    return ta is not None and ta == tb


def twin_inherit(rows, why_of, node_of=lambda r: r["node"]):
    """Close the open rows of PAL/JP fragments (`rank` high / med / proved / likely, no reason yet) with the reason of the same row of another
    file when `why_of(row)` gives one there (a closed USA row, or a fragment closed by hand), under the conditions of the module docstring: same
    function, table and node (`node_of(row)`: the node's name without the file of its function), `same_source` producer, identical sink-function
    text. Sets `rank` to triaged, `why` (naming the origin) and `twin` (the origin's file); returns the number of rows closed."""
    closed = defaultdict(list)
    for r in rows:
        if why_of(r) and not r.get("twin"):
            closed[(r["fn"], r["table"], node_of(r))].append(r)
    n = 0
    for r in rows:
        if why_of(r) or r["rank"] not in ("high", "med", "proved", "likely") or not is_regional(r["file"]):
            continue
        for t in closed.get((r["fn"], r["table"], node_of(r)), ()):
            if t["file"] == r["file"] or not same_source(t["src"], r["src"]):
                continue
            a, b = fn_text(t["file"], t["fn"]), fn_text(r["file"], r["fn"])
            if a is None or a != b:
                continue
            r["twin"] = t["file"]
            r["why"] = "twin of %s (same sink-function text, same producer of the value, callers not compared): %s" % (t["file"], why_of(t))
            r["rank"] = "triaged"
            n += 1
            break
    return n
