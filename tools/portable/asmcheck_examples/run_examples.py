#!/usr/bin/env python3
"""Runs every example of examples.json against tools/portable/asmcheck.py and says whether each one gave the expected verdict.

An example is a PAL function, the host C that stands in for it and a spec. The committed host C must PASS; each listed MUTATION (a changed
copy of the host C, a constant or a comparison) must FAIL with the text it names: a PASS that no mutation can turn into a FAIL proves nothing.
An example the tool cannot run (an opcode or a feature the tool lacks) shows as BAD with the tool's message, so the same run on an OLD tool
(--tool-dir a checkout of its asmcheck*.py) is the proof that a regression test fails for the right reason before a change and passes after.

  python3 tools/portable/asmcheck_examples/run_examples.py [--root DIR] [--build-root DIR] [--orig-root DIR] [--host-root DIR]
        [--tool-dir DIR] [--only NAME[,NAME...]] [--list] [--quick]

--root / --build-root / --orig-root / --host-root are passed to asmcheck.py unchanged when given (see its docstring: a work copy has no
build/<V>/<module>/asm and no orig/ of its own: --build-root MAIN_TREE/build; --root defaults to the current directory). Host sources are
paths under the host root (--host-root, else --root, else the current directory). --quick runs the mutations with `--sample 2000`.
Entries of "type": "sda" check Retail.sda_bases() (r2 / r13 of the DOL) against an independent source: the displacement of every
`SYMBOL@sda21(r0)` instruction of the DOL listing. Read-only on the repository; scratch files in a temporary directory.
Exit 0: every example and mutation gave the expected result; 1: one did not; 2: bad command line / manifest."""
import argparse
import collections
import glob
import json
import os
import re
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)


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
    a = ap.parse_args()
    a.tool_dir = os.path.abspath(a.tool_dir)
    a.host_base = os.path.abspath(a.host_root or a.root or os.getcwd())
    man = json.load(open(os.path.join(HERE, "examples.json")))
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
