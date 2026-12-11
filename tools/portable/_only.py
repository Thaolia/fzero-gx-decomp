"""`--only SUBSTR` of an audit: it narrows what the audit REPORTS, never what it READS (r790).

An audit that follows a value, a type or a callee across files (uidx's dataflow, fnptr's prototypes, libembed's sizes, imgaddr/trunc's round trips,
stride's record sizes) loses the other half of its evidence when `_clang.source_files(argv)` narrows the parse to the files that match: its rows for a
file then differ from the ones the whole-tree run (auditall) gives for the same file, and a per-file check misses a finding auditall sees (r780).
These helpers keep the two halves apart: parse `files = source_files(_only.read_all(argv), ...)` (the whole tree, the parse cache makes it cheap), report
`_only.keep(only, ...)`. `onlycheck.py` compares a per-file run with the whole-tree rows.
"""


def value(argv):
    """The SUBSTR of `--only SUBSTR` (None without it)."""
    return argv[argv.index("--only") + 1] if "--only" in argv and argv.index("--only") + 1 < len(argv) else None


def read_all(argv):
    """`argv` without `--only SUBSTR`: what `_clang.source_files` takes to give every source of the tree."""
    if "--only" not in argv:
        return list(argv)
    i = argv.index("--only")
    return list(argv[:i]) + list(argv[i + 2:])


def keep(only, *texts):
    """True when there is no `--only`, or SUBSTR is in one of `texts` (the file of a row, its function, its view...)."""
    return not only or any(only in t for t in texts if t)


def positional(argv):
    """The FILE.c arguments of an audit (existing files, not `TREE.c=OLD.c` pairs, not the value of `--only`, which onlycheck gives as a path)."""
    from pathlib import Path
    return [a for i, a in enumerate(argv) if i and a.endswith(".c") and "=" not in a and argv[i - 1] != "--only" and Path(a).exists()]


def rels(explicit):
    """The repository-relative names (`_clang.rel`) under which the rows of the files `explicit` are reported."""
    from pathlib import Path
    import _clang
    return {_clang.rel(str(Path(a).resolve())) or a for a in explicit}


def with_explicit(files, explicit):
    """`files` (the whole tree) plus the explicit files that are not in it (a file outside the tree, a pre-fix copy)."""
    have = set(files)
    return list(files) + [a for a in explicit if a not in have]


def listed(file, want):
    """A row of the files `want` (from `rels`) or of a header: an explicit FILE.c argument reports its own rows and every row of `include/`, which
    belongs to no .c (a member array or a static inline of a header is judged when one of its includers is given: portcheck's `--files`)."""
    return file in want or file.startswith("include/")
