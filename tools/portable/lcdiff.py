#!/usr/bin/env python3
"""lcdiff.py: compare two linkcheck JSON results by their key sets.

  python3 tools/portable/lcdiff.py A.json B.json [--rank HIGH,MEDIUM] [--cls L-dup,L-undef] [--fail-on-new] [--latent-files RE] [--ignore-port]
                                            [--all] [--summary]

A.json is the earlier result (a `linkcheck.py --json A.json` run), B.json the later one. A row is identified by the key
(cls, sym, file, rank); the tool prints the rows only in B (NEW) and only in A (GONE), then a summary by class and rank. Never
compare the counts: the ranks depend on the live port state (a port checkout that moved turns a MEDIUM latent row into a HIGH one
and back without a line of the decomp changing), so the same number of rows can hide a swap, and different numbers can be the
same rows ranked differently. A NEW row whose (cls, sym, file) is also in A under another rank is marked `was RANK`, a GONE row
whose key is in B under another rank `now RANK`: a swap of rank shows as one such pair, not as a new defect.

  --rank R,..   only the rows of these ranks (HIGH, MEDIUM, INFO)
  --cls C,..    only the rows of these classes (L-dup, L-undef, L-size, L-dropped, L-compile, L-staged, L-extsize, ...)
  --fail-on-new exit 1 when a NEW row is not latent. Latent = a MEDIUM L-undef row (a symbol only a TU that the archive link
                does not pull references: a relocation target of a PAL pointer table, a data object that has no C yet;
                linkcheck.py writes the note `latent: the link does not reach it`) and every INFO row. Every other new row
                (any HIGH row, a MEDIUM L-dup / L-size / L-dropped / L-compile row) fails.
  --all         print the latent rows too in the NEW / GONE lists (by default they are counted, grouped by cause, not listed)
  --summary     the summary only

Exit status: 0, always, except 1 with --fail-on-new and a non-latent NEW row (2 for an unreadable input)."""
import argparse
import collections
import json
import re
import sys


def load(path):
    try:
        data = json.load(open(path))
    except (OSError, ValueError) as e:
        sys.exit(f"lcdiff: cannot read {path}: {e}")
    rows = data.get("rows") if isinstance(data, dict) else data
    if not isinstance(rows, list):
        sys.exit(f"lcdiff: {path}: not a linkcheck --json result (a list of rows)")
    out = {}
    for r in rows:
        try:
            out[(r["cls"], r["sym"], r["file"], r["rank"])] = r
        except (KeyError, TypeError):
            sys.exit(f"lcdiff: {path}: a row has no cls / sym / file / rank: {r!r}")
    return out


LATENT_FILES = None


def latent(row):
    """a row that no link reaches today (see the module docstring): the ones --fail-on-new tolerates"""
    return row["rank"] == "INFO" or (row["cls"] == "L-undef" and row["rank"] == "MEDIUM"
                                     and (LATENT_FILES is None or LATENT_FILES.search(row.get("file", "")) is not None))


def fmt(key, row, others):
    """one listed row; `others`: (word, ranks) when the same (cls, sym, file) exists on the other side under other ranks"""
    cls, sym, file, rank = key
    hint = f"  ({others[0]} {'/'.join(sorted(others[1]))})" if others else ""
    return f"{rank:6} {cls:10} {sym or '-'}  {file or '-'}  [{row.get('cause', '')}]{hint}"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--rank", default="")
    ap.add_argument("--cls", default="")
    ap.add_argument("--fail-on-new", action="store_true")
    ap.add_argument("--latent-files")
    ap.add_argument("--ignore-port", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--summary", action="store_true")
    a = ap.parse_args()
    ranks = {x for x in a.rank.split(",") if x}
    classes = {x for x in a.cls.split(",") if x}
    global LATENT_FILES
    LATENT_FILES = re.compile(a.latent_files) if a.latent_files else None
    ka, kb = load(a.a), load(a.b)
    if a.ignore_port:
        ka = {k: r for k, r in ka.items() if not k[2].startswith("port:")}
        kb = {k: r for k, r in kb.items() if not k[2].startswith("port:")}

    def keep(k):
        return (not ranks or k[3] in ranks) and (not classes or k[0] in classes)

    new = sorted(k for k in kb if k not in ka and keep(k))
    gone = sorted(k for k in ka if k not in kb and keep(k))
    ranks_a, ranks_b = collections.defaultdict(set), collections.defaultdict(set)
    for k in ka:
        ranks_a[k[:3]].add(k[3])
    for k in kb:
        ranks_b[k[:3]].add(k[3])

    def show(title, keys, rows, side, word):
        listed = [k for k in keys if a.all or not latent(rows[k])]
        hidden = collections.Counter((k[0], rows[k].get("cause", "")) for k in keys if a.all is False and latent(rows[k]))
        print(f"{title}: {len(keys)} row(s), {len(listed)} listed")
        for k in listed:
            o = side.get(k[:3])
            print("  " + fmt(k, rows[k], (word, o) if o else None))
        if hidden:
            print("  latent, not listed (--all lists them): " + ", ".join(f"{n} {c}/{cause or '-'}" for (c, cause), n in sorted(hidden.items())))

    if not a.summary:
        show("NEW (only in B)", new, kb, ranks_a, "was")
        show("GONE (only in A)", gone, ka, ranks_b, "now")

    tn, tg = (collections.Counter((k[0], k[3]) for k in keys) for keys in (new, gone))
    print(f"summary: A {len(ka)} rows, B {len(kb)} rows; common {len(set(ka) & set(kb))}, NEW {len(new)}, GONE {len(gone)}"
          + (f"  [filter: rank {','.join(sorted(ranks)) or '*'} cls {','.join(sorted(classes)) or '*'}]" if ranks or classes else ""))
    for cls, rank in sorted(set(tn) | set(tg), key=lambda t: (t[1], t[0])):
        print(f"  {rank:6} {cls:10} new {tn[(cls, rank)]:5}  gone {tg[(cls, rank)]:5}")
    bad = [k for k in new if not latent(kb[k])]
    print(f"non-latent NEW rows: {len(bad)}")
    if a.fail_on_new and bad:
        print("lcdiff: FAIL (--fail-on-new): a non-latent row is new")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
