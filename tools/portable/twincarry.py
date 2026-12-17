#!/usr/bin/env python3
"""Carry the verdicts of the USA rows to their PAL/JP twins (the untriaged rows of a `*_regional.c` fragment).

  python3 tools/portable/twincarry.py --json AUDIT.json [--baseline FILE] [--write OVERRIDE.json]
                                      [--verdicts FILE ...] [--unlisted] [--cites] [--loose] [--only SUBSTR]
                                      [--sample N] [-v]

A fragment of config/GFZE01/regional_fragments.json (`src/**/*_regional.c`, `src/**/regional/*.c`) is a COPY of a
USA block with the retail numbers of another region: the audit rows of the copy (auditall keys
`tool|class|file|function|message`, `file` = the regional file) are twins of the USA row with the same tool, class,
function and message, whose file is the USA file that holds the block of that name. Today every PAL block gets
its override file written by hand; this tool derives it.

Input   AUDIT.json  an `auditall.py --json` run ({"untriaged": [...rows with `key`...], "findings": ...}); only
                    the `untriaged` rows of a regional file are looked at.
        --baseline  state/portable/audit_baseline.json by default (the verdicts of the USA rows). Keys of both sides
                    go through auditall.canon_key (KEY_RULES), so a baseline written with an older message spelling
                    still pairs.
        --verdicts  (repeatable) verdict files `{key: [verdict, reason]}` of a round (the lots' *_verdicts.json) that are
                    not in the baseline yet: they override the baseline for the USA lookup, so the twins of this round's
                    USA verdicts can be carried in the same pass.
Output  a report (what was carried by tool and why, what was skipped by reason, a sample) and, with `--write FILE`,
        the override file `{key: [verdict, "twin of <usa key>: <usa reason>"]}` that
        `auditall.py --write-baseline --override-file FILE` merges. Without `--write` nothing is written (dry run).

A row is CARRIED when ALL of these hold; otherwise it is SKIPPED with the reason shown in the report:
  regional      the row's file is a regional file, its function one that a fragment of regional_fragments.json lists in
                `symbols` (status "matching"; the fragment's `tu`, `source` or `compile_source` is the file). A block of the
                file that no fragment lists is not compiled for the regional build: `--unlisted` carries those too (the
                reason says so). An empty function name (a data object) has no twin.
  twin          a USA file defines a block of the same name (twin_audit's index: PAL blocks keep the USA symbol names), or,
                for a regional file without blocks (`dol/**/regional/*.c`), a function of that name.
  twin row      the USA key (the row's key with the USA file) is in the baseline with the verdict harmless, known or
                info. Never carried: untriaged, unproven, seen-before. With several USA files holding the block,
                every one that has the row must agree on the verdict (else ambiguous: skipped).
  own proof     the USA reason does not name another function or a source file (a caller, an init path, `x.c 2813`): that
                other code may differ in the copy. The class 51 policy reason is exempt (the allocators are shared).
                `--cites` carries those rows too, marked in the reason.
  same body     the function definitions of the two blocks (the one function of a block-less file; the prologue definition
                of the name when a block is empty; host view: no comments, `__MWERKS__` undefined) are equal token for
                token once every identifier that is not a called function is replaced by `I`: control flow, operators,
                casts, numbers, member counts and the names of the callees are the same. `--loose` also masks the numbers
                (retail numbers of another region: offsets, sizes, counts): those rows carry with a `loose` mark in the
                reason and are counted apart; a proof that cites a size or an index bound should be read again.

Limits: a proof that rests on the data a callee returns or on a caller's test is only as good as that other code is the
same in the copy. The skeleton keeps callee NAMES, not their bodies; the `own proof` rule skips the reasons that name other
code. Read the sample before merging: the reason text keeps the USA proof so that the owner sees what is claimed.
"""
import argparse
import collections
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
ROOT = HERE.parents[1]

CARRY = {"harmless", "known", "info"}
# a USA proof that names another function or a source file (a caller's test, an init path, `profile.c 2813`, "the port drops dvd.c")
# holds for the PAL copy only if that other code is the same there: not checked, so such a row is skipped (--cites carries it
# with a mark); the class 51 policy reason names its allocators on purpose and holds for every region (the PAL TUs call the USA
# allocators `fn_1_45D0`/`fn_1_4630`, which no fragment of regional_fragments.json replaces)
CITE_RE = re.compile(r"\bfn_\d+_[0-9A-F]+\b|\bfn_[0-9A-F]{8}\b|[\w./-]+\.c\b|\b_prolog\b|\b_epilog\b|\bcallers?\b")
POLICY_PREFIXES = ("class 51 policy",)
KEYWORDS = {"if", "else", "for", "while", "do", "return", "switch", "case", "default", "break", "continue", "goto", "sizeof",
            "struct", "union", "enum", "static", "extern", "const", "volatile", "unsigned", "signed", "void", "char", "short",
            "int", "long", "float", "double", "inline", "register", "typedef",
            "s8", "s16", "s32", "s64", "u8", "u16", "u32", "u64", "f32", "f64", "vu8", "vu16", "vu32", "BOOL", "uptr", "sptr"}
TOKEN = re.compile(r"[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+[uUlL]*|\d+(?:\.\d*)?(?:[eE][-+]?\d+)?[fFuUlL]*|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^!~<>=?:;,.(){}\[\]]")


def skeleton(text, loose):
    """Token skeleton: the name of a CALLED function (identifier before `(`) is kept, every other identifier (variables, members,
    types, labels) is `I`, numbers are kept (`N` when loose): a proof that rests on what a call returns must not carry to a copy
    that calls another function."""
    toks = TOKEN.findall(text)
    out = []
    for i, t in enumerate(toks):
        if re.match(r"[A-Za-z_]", t) and t not in KEYWORDS and not (i + 1 < len(toks) and toks[i + 1] == "("):
            t = "I"
        elif loose and re.match(r"0[xX]|\d", t):
            t = "N"
        out.append(t)
    return " ".join(out)


def seed(msg):
    """The `<- ...` part of a message (the value's source: nullres, sentinel, f64view), which the key rules strip from the key, with
    the file spelling of the regional copy and the line numbers removed; None when the message has none."""
    if " <- " not in msg:
        return None
    t = msg.split(" <- ", 1)[1]
    t = re.sub(r"[\w./+-]+?(?:_pal\w*?)?(?:_regional)?\.c(?::\d+)?", lambda m: re.sub(r"(?:_pal\w*?)?(?:_regional)?\.c.*$", ".c", m.group(0).rsplit("/", 1)[-1]), t)
    return re.sub(r":\d+\b", "", t)


def def_name(unit):
    head = unit[:unit.index("{")]
    m = re.search(r"(\w+)\s*\(", head)
    return m.group(1) if m else ""


def unit_defs(tf, name, loose):
    """{function name: skeleton of its definition} to compare for `name` in TuFile tf: every function definition of the
    fzgx block of that name, or, outside a block (a whole-file fragment, a prologue helper), the definition of `name`."""
    if name in tf.raw:
        return {def_name(u): skeleton(u, loose) for u in tf.block(name).body}
    from twin_audit import top_level, host_view, strip_comments, is_function_def
    return {def_name(u): skeleton(u, loose) for u in top_level(host_view(strip_comments(tf.pro)))
            if is_function_def(u) and def_name(u) == name}


def fragment_index():
    """{regional file (src/...): set of the function names a "matching" fragment lists}"""
    out = collections.defaultdict(set)
    for e in json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text()):
        if e.get("status") != "matching":
            continue
        for k in ("tu", "source", "compile_source"):
            if e.get(k):
                f = e[k] if e[k].startswith("src/") else "src/" + e[k]
                out[f].update(e["symbols"])
    return out


def is_regional(f):
    return f.endswith("_regional.c") or "/regional/" in f


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", required=True, help="an auditall.py --json run (the `untriaged` rows are read)")
    ap.add_argument("--baseline", default=str(ROOT / "state/portable/audit_baseline.json"))
    ap.add_argument("--verdicts", action="append", default=[], metavar="FILE",
                    help="verdict files of a round {key: [verdict, reason]}: they override the baseline for the USA lookup")
    ap.add_argument("--write", metavar="FILE", help="write the override file (default: dry run)")
    ap.add_argument("--unlisted", action="store_true", help="also carry the rows of blocks no matching fragment lists")
    ap.add_argument("--cites", action="store_true", help="also carry rows whose USA proof names other functions or files")
    ap.add_argument("--loose", action="store_true", help="also carry rows whose twin body differs only by its numbers")
    ap.add_argument("--only", help="substring of the regional file path")
    ap.add_argument("--sample", type=int, default=10, help="carried rows listed in the report (default 10)")
    ap.add_argument("-v", "--verbose", action="store_true", help="list every skipped row")
    args = ap.parse_args()

    import auditall
    import twin_audit as T
    canon = auditall.canon_key

    run = json.loads(Path(args.json).read_text())
    rows = [r for r in run["untriaged"] if is_regional(r["file"]) and (not args.only or args.only in r["file"])]
    base = {canon(k): v for k, v in json.loads(Path(args.baseline).read_text())["keys"].items()}
    for vf in args.verdicts:
        for k, (verdict, reason) in json.loads(Path(vf).read_text()).items():
            base[canon(k)] = {"verdict": verdict, "reason": reason}
    frags = fragment_index()

    tree = T.Tree(None)
    usa = T.usa_index(tree)                       # block name -> [TuFile of the USA files that hold it]
    regs = {}                                      # regional file -> TuFile
    cache = {}

    def defs(tf, name, loose):
        k = (tf.path, name, loose)
        if k not in cache:
            cache[k] = unit_defs(tf, name, loose)
        return cache[k]

    # USA files that define a function outside any fzgx block (whole-file units: dol/**), for the block-less fragments
    wanted = {r["fn"] for r in rows if r["fn"] and r["fn"] not in usa}
    plain = collections.defaultdict(list)
    if wanted:
        for p in tree.files("src", ".c"):
            rel = tree.rel(p)
            if is_regional(rel):
                continue
            text = p.read_text(errors="replace")
            for fn in wanted & set(re.findall(r"[A-Za-z_]\w*", text)):
                if re.search(r"^[^\n;#]*\b%s\s*\([^;{}]*\)\s*\{" % re.escape(fn), text, re.M):
                    plain[fn].append(rel)

    carried, skipped, loose_rows, unlisted_rows = {}, [], {}, {}
    by_tool = collections.Counter()
    for r in rows:
        key, fn, f = canon(r["key"]), r["fn"], r["file"]
        why, listed = None, True
        if not fn:
            why = "no function in the key (data or file-level row)"
        else:
            if f not in regs:
                regs[f] = T.TuFile(f, (ROOT / f).read_text(errors="replace"))
            reg = regs[f]
            listed = fn in frags.get(f, ())
            if not listed and not (args.unlisted and fn in reg.raw):
                why = "function is not listed by a matching fragment of the file (not compiled for the regional build, or a prologue helper)"
            elif fn not in reg.raw and not defs(reg, fn, False):
                why = "no definition of the function in the regional file (extern, macro or helper of another file)"
            else:
                twins = list(usa.get(fn, [])) or [TUF(p, tree) for p in plain.get(fn, [])]
                if not twins:
                    why = "no USA block or function of that name"
        if why:
            skipped.append((why, key))
            continue
        # twin rows: the same key with each USA file that holds the block
        found = []
        for tf in twins:
            parts = key.split("|", 4)
            tk = "|".join([parts[0], parts[1], tf.path, *parts[3:]])
            e = base.get(canon(tk))
            if e is not None:
                found.append((tf, tk, e))
        if not found:
            skipped.append(("no USA row with the same key (message differs, or the USA twin has no such row)", key))
            continue
        verdicts = {e["verdict"] for _, _, e in found}
        if len(verdicts) > 1:
            skipped.append(("ambiguous: USA twins disagree " + "/".join(sorted(verdicts)), key))
            continue
        v = verdicts.pop()
        if v not in CARRY:
            skipped.append((f"USA twin is {v}", key))
            continue
        # the seed of the value is stripped from the key: it must be the same on both sides
        if seed(r["msg"]) is not None:
            usa_msgs = [run["findings"].get(canon(tk), {}).get("msg") for _, tk, _ in found]
            if any(m is None or seed(m) != seed(r["msg"]) for m in usa_msgs):
                skipped.append(("the value's seed (`<- ...`) differs from the USA row's, or the USA row is not in the run", key))
                continue
        mark, good = None, None
        for tf, tk, e in found:
            mine = defs(reg, fn, False)
            if mine and mine == defs(tf, fn, False):
                mark, good = "", (tk, e)
                break
            mine = defs(reg, fn, True)
            if args.loose and mine and mine == defs(tf, fn, True):
                mark, good = "loose", (tk, e)
        if mark is None:
            skipped.append(("function body differs from the USA twin" + ("" if args.loose else " (token skeleton, numbers kept)"), key))
            continue
        tk, e = good
        cited = sorted({c for c in CITE_RE.findall(e["reason"])} - set(CITE_RE.findall(key)) - {fn})
        cites = bool(cited) and not e["reason"].startswith(POLICY_PREFIXES)
        if cites and not args.cites:
            skipped.append(("USA proof cites other code (" + ", ".join(cited[:3]) + "): read it against the PAL copy, or --cites", key))
            continue
        reason = f"twin of {tk}: {e['reason']}"
        if cites:
            reason = "(proof cites other code, not re-checked for this region) " + reason
        if mark:
            reason = "loose " + reason
            loose_rows[r["key"]] = v
        if not listed:
            reason = "(block no fragment lists) " + reason
            unlisted_rows[r["key"]] = v
        carried[r["key"]] = [v, reason]
        by_tool[r["tool"]] += 1

    tot = collections.Counter(r["tool"] for r in rows)
    print(f"twincarry: {len(rows)} untriaged regional rows of {len(run['untriaged'])} untriaged")
    print(f"  carried {len(carried)} (loose {len(loose_rows)}, unlisted block {len(unlisted_rows)}); skipped {len(skipped)}")
    print("  by tool (carried / untriaged regional):")
    for t, n in tot.most_common():
        print(f"    {t:12} {by_tool.get(t, 0):5} / {n}")
    print("  by verdict: " + ", ".join(f"{k} {n}" for k, n in collections.Counter(v[0] for v in carried.values()).most_common()))
    print("  skipped by reason:")
    for why, n in collections.Counter(w for w, _ in skipped).most_common():
        print(f"    {n:5}  {why}")
    if args.verbose:
        for why, key in skipped:
            print(f"    SKIP [{why}] {key}")
    keys = sorted(carried)
    step = max(1, len(keys) // args.sample) if keys else 1
    print(f"  sample ({min(args.sample, len(keys))} of {len(keys)}):")
    for k in keys[::step][:args.sample]:
        print(f"    {k}\n        -> {carried[k][0]}: {carried[k][1][:230]}")
    if args.write:
        Path(args.write).write_text(json.dumps(carried, indent=1, ensure_ascii=False, sort_keys=True) + "\n")
        print(f"twincarry: wrote {len(carried)} override entries to {args.write}")
    else:
        print("twincarry: dry run (use --write FILE to write the override file)")
    return 0


def TUF(path, tree):
    import twin_audit as T
    return T.TuFile(path, (tree.root / path).read_text(errors="replace"))


if __name__ == "__main__":
    sys.exit(main())
