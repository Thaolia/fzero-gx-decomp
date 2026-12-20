"""Usage checks for the command line of an audit that reads `sys.argv` by hand (round 10).

`lp64_audit.py --help` once started the whole audit (about 15 minutes of libclang): it ignores options it does not know. `check_options` makes
an option nobody reads a usage error (exit status 2) instead of a silent full run; `-h` / `--help` print the module docstring (exit 0).

  _usage.check_options(sys.argv, __doc__, [__file__, "_clang.py"])

The known options are every `-x` / `--word` token of the listed files (the docstring and the code of the script, and of the helper modules that
read `sys.argv` for it: `_clang.source_files` reads `--regional`, `--only`, `--port`...). It is deliberately permissive (a token that appears
anywhere in those files is accepted), so it catches a typo, not a misuse. A value that starts with `-` followed by a letter must be written
`--opt=value`... or not at all: no option of these audits takes such a value.
"""
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
TOKEN = re.compile(r"(?<![\w-])--?[A-Za-z][\w-]*")


def check_options(argv, doc, files):
    args = argv[1:]
    if "-h" in args or "--help" in args:
        print(doc or "usage: see the header of %s" % Path(argv[0]).name)
        sys.exit(0)
    known = set()
    for f in files:
        p = Path(f)
        p = p if p.is_absolute() else HERE / p
        known.update(TOKEN.findall(p.read_text(errors="replace")))
    bad = [a.split("=", 1)[0] for a in args if re.match(r"^--?[A-Za-z]", a) and a.split("=", 1)[0] not in known]
    if bad:
        sys.stderr.write("%s: unknown option %s\n%s\n" % (Path(argv[0]).name, ", ".join(bad), (doc or "").split("\n\n")[0]))
        sys.exit(2)
