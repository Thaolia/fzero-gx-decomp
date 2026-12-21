#!/usr/bin/env python3
"""Runs every example of examples.d/ (and of a legacy examples.json) against tools/portable/asmcheck.py and says whether each one gave the expected verdict.

An example is a PAL function, the host C that stands in for it and a spec. The committed host C must PASS; each listed MUTATION (a changed
copy of the host C, a constant or a comparison) must FAIL with the text it names: a PASS that no mutation can turn into a FAIL proves nothing.
An example the tool cannot run (an opcode or a feature the tool lacks) shows as BAD with the tool's message, so the same run on an OLD tool
(--tool-dir a checkout of its asmcheck*.py) is the proof that a regression test fails for the right reason before a change and passes after.

  python3 tools/portable/asmcheck_examples/run_examples.py [--root DIR] [--build-root DIR] [--orig-root DIR] [--host-root DIR]
        [--tool-dir DIR] [--only NAME[,NAME...]] [--list] [--quick]
  python3 tools/portable/asmcheck_examples/run_examples.py --split LEGACY.json [--to DIR]     move the entries of a legacy list into one file each
  python3 tools/portable/asmcheck_examples/run_examples.py --selftest

Manifest (r15): ONE JSON FILE PER EXAMPLE, `examples.d/<name>.json` (an object; its "name" must equal the file name without `.json`), so two
agents that each add an example never touch the same file (round 14: ten agents appended to one examples.json, `git apply` of the third patch
failed and a `patch -F3` left examples.json.orig). A legacy `examples.json` (a list) is still read, first; the same name in both places with the
same content is read once, with different content it is an error (exit 2). Files that do not end in `.json` (`.orig`, `~`) are ignored.
Order of the run: legacy list, then examples.d sorted by file name. `--split FILE` writes each entry of such a list to `examples.d/NAME.json`
(an existing identical file is left, a different one refuses the whole split: nothing is written); `--selftest` checks the loader and the
split on synthetic manifests, and the two-agent merge on a scratch git repository (the old layout conflicts, the new one does not).

--root / --build-root / --orig-root / --host-root are passed to asmcheck.py unchanged when given (see its docstring: a work copy has no
build/<V>/<module>/asm and no orig/ of its own: --build-root MAIN_TREE/build; --root defaults to the current directory). Host sources are
paths under the host root (--host-root, else --root, else the current directory). --quick runs the mutations with `--sample 2000`.
Entries of "type": "cfg" check that `Retail.objects` (the modules of config.yml) does not depend on the key order of the items.
Entries of "type": "sda" check Retail.sda_bases() (r2 / r13 of the DOL) against an independent source: the displacement of every
`SYMBOL@sda21(r0)` instruction of the DOL listing. Read-only on the repository; scratch files in a temporary directory.
Exit 0: every example and mutation gave the expected result; 1: one did not; 2: bad command line / manifest."""
import argparse
import collections
import glob
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
LEGACY = "examples.json"
DIRNAME = "examples.d"


class ManifestError(Exception):
    pass


def load_manifest(base=HERE):
    """(entries, notes): the legacy list base/examples.json first, then base/examples.d/*.json sorted by file name; ManifestError on a bad file."""
    entries, notes, seen = [], [], {}

    def add(ent, where):
        if not isinstance(ent, dict) or not isinstance(ent.get("name"), str) or not ent["name"]:
            raise ManifestError("%s: an example is an object with a \"name\"" % where)
        old = seen.get(ent["name"])
        if old is None:
            seen[ent["name"]] = (ent, where)
            entries.append(ent)
        elif old[0] == ent:
            notes.append("%s: the same example as %s, read once" % (where, old[1]))
        else:
            raise ManifestError("example %r is defined twice with different content (%s and %s)" % (ent["name"], old[1], where))

    def load(path):
        try:
            return json.load(open(path))
        except (OSError, ValueError) as e:
            raise ManifestError("%s: %s" % (os.path.relpath(path, base), e))
    legacy = os.path.join(base, LEGACY)
    if os.path.exists(legacy):
        data = load(legacy)
        if not isinstance(data, list):
            raise ManifestError("%s: a legacy manifest is a list of examples" % LEGACY)
        for i, ent in enumerate(data):
            add(ent, "%s[%d]" % (LEGACY, i))
    for path in sorted(glob.glob(os.path.join(base, DIRNAME, "*.json"))):
        ent = load(path)
        where = os.path.join(DIRNAME, os.path.basename(path))
        if isinstance(ent, dict) and ent.get("name") != os.path.basename(path)[:-5]:
            raise ManifestError("%s: \"name\" is %r, the file must be called %s.json" % (where, ent.get("name"), ent.get("name")))
        add(ent, where)
    return entries, notes


def dump_entry(ent):
    return json.dumps(ent, indent=1) + "\n"


def split_legacy(src, dest):
    """Write each entry of the legacy list `src` to dest/NAME.json. Returns (written, same); ManifestError, nothing written, on a clash."""
    try:
        data = json.load(open(src))
    except (OSError, ValueError) as e:
        raise ManifestError("%s: %s" % (src, e))
    if not isinstance(data, list):
        raise ManifestError("%s: a legacy manifest is a list of examples" % src)
    plan, names = [], set()
    for i, ent in enumerate(data):
        if not isinstance(ent, dict) or not re.fullmatch(r"[A-Za-z0-9_.-]+", str(ent.get("name", ""))):
            raise ManifestError("%s[%d]: an example needs a \"name\" made of letters, digits and _ . -" % (src, i))
        if ent["name"] in names:
            raise ManifestError("%s: the name %r appears twice" % (src, ent["name"]))
        names.add(ent["name"])
        path = os.path.join(dest, ent["name"] + ".json")
        if os.path.exists(path) and json.load(open(path)) != ent:
            raise ManifestError("%s exists with different content: nothing written" % path)
        plan.append((path, ent))
    written = same = 0
    os.makedirs(dest, exist_ok=True)
    for path, ent in plan:
        if os.path.exists(path):
            same += 1
        else:
            open(path, "w").write(dump_entry(ent))
            written += 1
    return written, same


def tool_cmd(a, fn, ex, spec, host, extra):
    cmd = [sys.executable, os.path.join(a.tool_dir, "asmcheck.py"), fn, "--module", ex["module"], "--version", ex.get("version", "GFZP01"), "--host-source", host]
    if spec:
        cmd += ["--spec", spec]
    roots = {opt: getattr(a, opt) for opt in ("root", "build_root", "orig_root", "host_root")}
    if ex.get("split_roots") and a.build_root:
        # the retail inputs (config, orig, build) from the tree that owns --build-root, the host C and its headers from --root / the cwd
        roots.update(root=os.path.dirname(os.path.abspath(a.build_root)), host_root=a.root or os.getcwd(), orig_root=None)
    for opt, val in roots.items():
        if val:
            cmd += ["--" + opt.replace("_", "-"), val]
    for inc in ex.get("include", []):
        cmd += ["--include", os.path.join(a.host_base, inc)]
    return cmd + ex.get("tool_args", []) + extra


def run(cmd, cwd, timeout=3600):
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=cwd, timeout=timeout)
        return r.returncode, r.stdout + r.stderr
    except subprocess.TimeoutExpired:
        return 124, "timeout"


def verdict(rc, out, expect):
    want_rc = expect.get("rc", 0)
    pat = expect.get("text", "asmcheck: PASS" if want_rc == 0 else "asmcheck: FAIL")
    if rc != want_rc:
        return False, "exit %d, wanted %d" % (rc, want_rc)
    if not re.search(pat, out):
        return False, "output lacks /%s/" % pat
    return True, ""


def merge(base, patch):
    """Recursive dict update of the base spec; a null in the patch deletes the key (an example that differs from another by a few keys)."""
    for k, v in patch.items():
        if v is None:
            base.pop(k, None)
        elif isinstance(v, dict) and isinstance(base.get(k), dict):
            merge(base[k], v)
        else:
            base[k] = v
    return base


def tail(out, n=4):
    return "\n".join("      | " + ln for ln in out.strip().splitlines()[-n:])


def example_sda(a, ex):
    sys.path.insert(0, a.tool_dir)
    import asmcheck_rel as R
    rx = re.compile(r"^/\* [0-9A-F]{8} [0-9A-F]{8}\s+((?:[0-9A-F]{2} ?){4}) \*/\t\w+ [rf]\d+, ([\w$.@]+)@sda21\(r0\)$")
    ok = True
    for ver in ex["versions"]:
        root = a.root or os.getcwd()
        try:
            ret = R.Retail(root, ver, a.build_root, a.orig_root)
            got = ret.sda_bases()
        except R.RetailError as e:
            msg = str(e)
            good = "missing" in msg and ver in ex.get("refused", [])
            print("    %-8s %s: %s" % (ver, "refused (as expected)" if good else "REFUSED", msg[:140]))
            ok &= good
            continue
        except (AttributeError, TypeError) as e:
            print("    %-8s the tool cannot derive the SDA bases: %s" % (ver, e))
            ok = False
            continue
        syms = ret.symbols("main")
        cnt = {2: collections.Counter(), 13: collections.Counter()}
        for f in glob.glob(os.path.join(ret.build, "asm", "**", "*.s"), recursive=True):
            for line in open(f, errors="replace"):
                m = rx.match(line.rstrip("\n"))
                if m and m.group(2) in syms.by_name:
                    w = int(m.group(1).replace(" ", ""), 16)
                    d = (w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF
                    cnt[(w >> 16) & 31][syms.by_name[m.group(2)][1] - d] += 1
        for reg, base in ((2, got[0]), (13, got[1])):
            good = list(cnt[reg]) == [base] and sum(cnt[reg].values()) >= 100
            ok &= good
            print("    %-8s r%-2d = %#x   %d SYMBOL@sda21 references give %s  %s" % (ver, reg, base, sum(cnt[reg].values()),
                  ", ".join("%#x" % k for k in cnt[reg]) or "nothing", "AGREE" if good else "DISAGREE"))
    return ok


def example_cfg(a, ex):
    """Retail(...).objects (module -> REL object) of every version in the manifest must name main_rel, whatever the key order of the
    config.yml items (GFZP01: hash / name / object, GFZE01: object / hash / name); then parse_config_modules on every order."""
    sys.path.insert(0, a.tool_dir)
    import asmcheck_rel as R
    ok = True
    for ver in ex["versions"]:
        try:
            ret = R.Retail(a.root or os.getcwd(), ver, a.build_root, a.orig_root)
        except R.RetailError as e:
            print("    %-8s REFUSED: %s" % (ver, str(e)[:140]))
            ok = False
            continue
        good = ret.objects.get("main_rel") == "files/enemy_line/main.rel" and len(ret.objects) >= ex["min_modules"]
        ok &= good
        print("    %-8s %d module(s), main_rel -> %s  %s" % (ver, len(ret.objects), ret.objects.get("main_rel"), "ok" if good else "WRONG (the key order of config.yml?)"))
    try:
        parse = R.parse_config_modules
    except AttributeError:
        print("    the tool has no parse_config_modules")
        return False
    for order in ex["orders"]:
        txt = "extract:\n- symbol: x\n  header: y\nmodules:\n"
        for name, obj, h in (("main_rel", "files/a.rel", "h1"), ("sample", "files/b.rel", "h2")):
            vals = {"object": obj, "hash": h, "name": name}
            txt += "".join(("- " if i == 0 else "  ") + "%s: %s\n" % (k, vals[k]) for i, k in enumerate(order))
        txt += "other:\n- name: nope\n  object: nope\n"
        good = parse(txt) == {"main_rel": "files/a.rel", "sample": "files/b.rel"}
        ok &= good
        print("    order %-20s %s" % ("/".join(order), "ok" if good else "WRONG: %s" % parse(txt)))
    return ok


def example_skeleton(a, ex):
    cmd = [sys.executable, os.path.join(a.tool_dir, "asmcheck.py"), ex["function"], "--module", ex["module"], "--version", ex.get("version", "GFZP01"), "--skeleton"]
    for opt in ("root", "build_root", "orig_root"):
        if getattr(a, opt):
            cmd += ["--" + opt.replace("_", "-"), getattr(a, opt)]
    rc, out = run(cmd, a.root or os.getcwd())
    try:
        sk = json.loads(out[out.index("\n{") + 1:])
    except ValueError:
        print("    no skeleton (exit %d):\n%s" % (rc, tail(out)))
        return False
    got = set(sk.get("callees", {}))
    ok = set(ex["callees"]) <= got and not (set(ex.get("absent_callees", [])) & got)
    print("    callees %s%s" % (", ".join(sorted(got)), "" if ok else "   BAD: wanted %s, without %s" % (ex["callees"], ex.get("absent_callees", []))))
    return ok


def selftest():
    """The manifest loader and the split on synthetic manifests; the two-agent merge on a scratch git repository. Exit 0 / 1."""
    scratch = tempfile.mkdtemp(prefix="run_examples_selftest.")
    bad = []

    def check(label, ok, why=""):
        print("%s %s%s" % ("ok  " if ok else "FAIL", label, "" if ok else "  (%s)" % (why,)))
        if not ok:
            bad.append(label)

    def put(base, rel, obj, raw=None):
        path = os.path.join(base, rel)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, "w").write(raw if raw is not None else (json.dumps(obj, indent=1) + "\n"))

    def ex(name, **kw):
        return dict({"name": name, "function": "fn_" + name, "module": "m"}, **kw)

    def names_of(base):
        return [e["name"] for e in load_manifest(base)[0]]

    def err_of(base):
        try:
            load_manifest(base)
        except ManifestError as e:
            return str(e)
        return None
    b = os.path.join(scratch, "legacy_only")
    put(b, LEGACY, [ex("b"), ex("a")])
    check("a legacy examples.json alone is read, in its order", names_of(b) == ["b", "a"], names_of(b))
    b = os.path.join(scratch, "dir_only")
    put(b, "examples.d/zz.json", ex("zz"))
    put(b, "examples.d/aa.json", ex("aa"))
    check("examples.d alone is read, sorted by file name", names_of(b) == ["aa", "zz"], names_of(b))
    b = os.path.join(scratch, "both")
    put(b, LEGACY, [ex("old1"), ex("old2")])
    put(b, "examples.d/new1.json", ex("new1"))
    check("legacy first, then examples.d", names_of(b) == ["old1", "old2", "new1"], names_of(b))
    put(b, "examples.d/old1.json", ex("old1"))
    ents, notes = load_manifest(b)
    check("the same example in both places is read once, with a note", [e["name"] for e in ents] == ["old1", "old2", "new1"] and len(notes) == 1,
          "%s %s" % ([e["name"] for e in ents], notes))
    put(b, "examples.d/old1.json", ex("old1", about="changed"))
    e = err_of(b)
    check("the same name with different content is an error that names both places", bool(e) and LEGACY in e and "examples.d/old1.json" in e, e)
    b = os.path.join(scratch, "badname")
    put(b, "examples.d/x.json", ex("y"))
    e = err_of(b)
    check("a file whose name differs from its \"name\" is an error", bool(e) and "x.json" in e, e)
    b = os.path.join(scratch, "badjson")
    put(b, "examples.d/x.json", None, raw="{ not json")
    e = err_of(b)
    check("an unreadable file is an error that names it", bool(e) and "x.json" in e, e)
    b = os.path.join(scratch, "noname")
    put(b, "examples.d/x.json", [1, 2])
    e = err_of(b)
    check("a file that is not an example object is an error", bool(e) and "x.json" in e, e)
    b = os.path.join(scratch, "strays")
    put(b, "examples.d/a.json", ex("a"))
    put(b, "examples.d/a.json.orig", ex("a", about="stray"))
    put(b, "examples.d/b.json~", ex("b"))
    put(b, "examples.d/c.json.rej", ex("c"))
    check("a .orig / ~ / .rej next to the examples is ignored", names_of(b) == ["a"], names_of(b))
    b = os.path.join(scratch, "empty")
    os.makedirs(b)
    check("no manifest at all is an empty run, not a crash", names_of(b) == [], names_of(b))

    b = os.path.join(scratch, "split")
    legacy = [ex("one", host="a.c"), ex("two", mutations=[{"name": "m", "replace": [["x\ny", "z"]]}])]
    put(b, "src.json", legacy)
    w = split_legacy(os.path.join(b, "src.json"), os.path.join(b, "examples.d"))
    check("--split writes one file per entry", w == (2, 0) and sorted(os.listdir(os.path.join(b, "examples.d"))) == ["one.json", "two.json"], w)
    check("the split files read back as the same entries", [e for e in load_manifest(b)[0]] == legacy)
    check("--split again changes nothing", split_legacy(os.path.join(b, "src.json"), os.path.join(b, "examples.d")) == (0, 2))
    put(b, "src.json", [ex("one", host="other.c"), ex("three")])
    try:
        split_legacy(os.path.join(b, "src.json"), os.path.join(b, "examples.d"))
        ok, why = False, "no error"
    except ManifestError as e:
        ok, why = not os.path.exists(os.path.join(b, "examples.d", "three.json")), str(e)
    check("--split refuses a differing file and writes nothing", ok, why)

    git = shutil.which("git")
    if git:
        def g(repo, *args):
            return subprocess.run([git, "-C", repo, "-c", "user.email=t@t", "-c", "user.name=t"] + list(args), capture_output=True, text=True)

        def two_agents(layout):
            repo = os.path.join(scratch, "git_" + layout)
            os.makedirs(repo)
            g(repo, "init", "-q")
            base = [ex("e%d" % i, about="entry %d" % i, mutations=[{"name": "m", "replace": [["a", "b"]]}], gaps=[i]) for i in range(3)]
            files = {}

            def write(entries):
                for f in glob.glob(os.path.join(repo, "*", "*.json")) + glob.glob(os.path.join(repo, "*.json")):
                    os.remove(f)
                if layout == "legacy":
                    put(repo, LEGACY, entries)
                else:
                    for e in entries:
                        put(repo, "examples.d/%s.json" % e["name"], e)
            write(base)
            g(repo, "add", "-A")
            g(repo, "commit", "-qm", "base")
            patches = []
            for who in ("A", "B"):      # both put their example right after e0, next to the example it varies (where round 14's agents put theirs)
                write(base[:1] + [ex("new" + who, about="added by " + who, mutations=[{"name": "m", "replace": [["a", "b"]]}], gaps=[ord(who)])] + base[1:])
                g(repo, "add", "-A")
                pf = os.path.join(scratch, "%s_%s.patch" % (layout, who))
                open(pf, "w").write(g(repo, "diff", "--cached").stdout)
                write(base)      # back to the base tree and index for the next agent
                g(repo, "add", "-A")
                patches.append(pf)
            first = g(repo, "apply", patches[0])
            second = g(repo, "apply", "--check", patches[1])
            return first.returncode, second.returncode, second.stderr.strip().splitlines()[:1]
        r = two_agents("legacy")
        check("OLD layout: the second of two patches that each add an entry after the same example of examples.json does not apply (the round-14 conflict)",
              r[0] == 0 and r[1] != 0, r)
        r = two_agents("dir")
        check("NEW layout: two patches that each add an examples.d file both apply", r[0] == 0 and r[1] == 0, r)
    else:
        print("SKIP the two-agent merge: no git")
    print("run_examples selftest: %s (scratch %s, delete it with your own tools)" % ("FAIL" if bad else "PASS", scratch))
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root")
    ap.add_argument("--build-root", dest="build_root")
    ap.add_argument("--orig-root", dest="orig_root")
    ap.add_argument("--host-root", dest="host_root")
    ap.add_argument("--tool-dir", default=TOOLS, help="directory of the asmcheck.py to test (default: this checkout's tools/portable)")
    ap.add_argument("--only", help="comma list of example names")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--quick", action="store_true", help="mutations with --sample 2000")
    ap.add_argument("--split", metavar="LEGACY.json", help="write each entry of this list to examples.d/NAME.json and exit")
    ap.add_argument("--to", metavar="DIR", help="with --split: the target directory (default: examples.d next to this script)")
    ap.add_argument("--selftest", action="store_true", help="check the loader, the split and the two-agent merge on synthetic manifests")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if a.split:
        try:
            written, same = split_legacy(a.split, a.to or os.path.join(HERE, DIRNAME))
        except ManifestError as e:
            print("run_examples: %s" % e, file=sys.stderr)
            return 2
        print("run_examples: %d file(s) written, %d already identical" % (written, same))
        return 0
    a.tool_dir = os.path.abspath(a.tool_dir)
    a.host_base = os.path.abspath(a.host_root or a.root or os.getcwd())
    try:
        man, notes = load_manifest()
    except ManifestError as e:
        print("run_examples: %s" % e, file=sys.stderr)
        return 2
    for n in notes:
        print("note: %s" % n, file=sys.stderr)
    names = [e["name"] for e in man]
    if a.list:
        for e in man:
            print("%-26s %s" % (e["name"], e.get("about", "")))
        return 0
    sel = set(a.only.split(",")) if a.only else None
    if sel and sel - set(names):
        print("unknown example(s): %s" % ", ".join(sorted(sel - set(names))), file=sys.stderr)
        return 2
    bad = 0
    tmp = tempfile.mkdtemp(prefix="asmcheck_ex_")
    for ex in man:
        if sel and ex["name"] not in sel:
            continue
        print("== %s" % ex["name"])
        if ex.get("type") == "selftest":
            rc, out = run([sys.executable, os.path.join(a.tool_dir, "asmcheck_ppc.py"), "--selftest"], HERE)
            good, why = verdict(rc, out, {"rc": 0, "text": "selftest: ok"})
            print("  %s" % ("ok (%s)" % out.strip().splitlines()[-1] if good else "BAD (%s)\n%s" % (why, tail(out))))
            bad += not good
            continue
        if ex.get("type") == "skeleton":
            good = example_skeleton(a, ex)
            print("  %s" % ("ok" if good else "BAD"))
            bad += not good
            continue
        if ex.get("type") == "cfg":
            good = example_cfg(a, ex)
            print("  %s" % ("ok" if good else "BAD"))
            bad += not good
            continue
        if ex.get("type") == "sda":
            good = example_sda(a, ex)
            print("  %s" % ("ok" if good else "BAD"))
            bad += not good
            continue
        spec = host = None
        if "gen_script" in ex:      # a script that writes OUTDIR/host.c (the host C cut from the repository's TU) and OUTDIR/spec.json
            gdir = os.path.join(tmp, ex["name"])
            args = [x.replace("{host_root}", a.host_base) for x in ex.get("gen_args", [])]
            rc, out = run([sys.executable, os.path.join(HERE, ex["gen_script"]), gdir] + args, a.root or os.getcwd())
            if rc:
                print("  BAD: generator failed:\n%s" % tail(out))
                bad += 1
                continue
            spec, host = os.path.join(gdir, "spec.json"), os.path.join(gdir, "host.c")
            if ex.get("host_real"):      # the repository's own TU instead of the generator's cut copy (its callees then need "host_defined")
                host = os.path.join(a.host_base, ex["host"])
            if "spec_patch" in ex:
                json.dump(merge(json.load(open(spec)), ex["spec_patch"]), open(spec, "w"))
        elif "spec_script" in ex:
            spec = os.path.join(tmp, ex["name"] + ".json")
            cmd = [sys.executable, os.path.join(HERE, ex["spec_script"]), spec] + ex.get("script_args", [])
            if ex.get("script_roots"):
                cmd += ["--build-root", a.build_root] if a.build_root else []
            rc, out = run(cmd, a.root or os.getcwd())
            if rc:
                print("  BAD: spec script failed:\n%s" % tail(out))
                bad += 1
                continue
        elif "spec" in ex:
            spec = os.path.join(HERE, ex["spec"])
            if "spec_patch" in ex:
                spec = os.path.join(tmp, ex["name"] + ".json")
                json.dump(merge(json.load(open(os.path.join(HERE, ex["spec"]))), ex["spec_patch"]), open(spec, "w"))
        if host is None:
            host = os.path.join(a.host_base, ex["host"])
        if ex.get("host_in_examples"):
            host = os.path.join(HERE, ex["host"])
        if ex.get("host_edit"):      # the committed host C of a variant example: a few textual edits of the example's own file
            text = open(host).read()
            for old, new in ex["host_edit"]:
                text = text.replace(old, new)
            ex["include"] = ex.get("include", []) + [os.path.dirname(host)]
            host = os.path.join(tmp, ex["name"] + os.path.splitext(host)[1])
            open(host, "w").write(text)
        rc, out = run(tool_cmd(a, ex["function"], ex, spec, host, []), a.root or os.getcwd())
        good, why = verdict(rc, out, ex.get("expect", {}))
        want = ex.get("expect", {}).get("rc", 0)
        print("  committed host C: %s" % (("ok (%s)" % {0: "PASS", 1: "FAIL, as the example says"}.get(want, "refused with exit %d, as the example says" % want))
                                          if good else "BAD (%s)" % why))
        if not good:
            print(tail(out))
        bad += not good
        text = open(host).read()
        for mu in ex.get("mutations", []):
            new = text
            for old, rep in mu["replace"]:
                if new.count(old) < 1:
                    print("  mutation %-28s BAD: the host C no longer contains %r (stale example)" % (mu["name"], old))
                    bad += 1
                    break
                new = new.replace(old, rep, 1)
            else:
                mpath = os.path.join(tmp, "%s_%s%s" % (ex["name"], mu["name"], os.path.splitext(host)[1]))
                open(mpath, "w").write(new)
                extra = (["--sample", "2000"] if a.quick else []) + mu.get("tool_args", [])
                cmd = tool_cmd(a, ex["function"], ex, spec, mpath, extra)
                cmd += ["--include", os.path.dirname(host)]
                rc, out = run(cmd, a.root or os.getcwd())
                good, why = verdict(rc, out, mu.get("expect", {"rc": 1}))
                m = re.search(r"(\d+) case\(s\), (\d+) differ", out)
                seen = "FAIL seen" if mu.get("expect", {"rc": 1}).get("rc") == 1 else "PASS, as the example says"
                print("  mutation %-28s %s" % (mu["name"], "ok (%s%s)" % (seen, ", %s of %s cases differ" % (m.group(2), m.group(1)) if m else "")
                      if good else "BAD (%s)" % why))
                if not good:
                    print(tail(out))
                bad += not good
    print("\n%s" % ("every example gave the expected result" if not bad else "%d result(s) NOT as expected" % bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
