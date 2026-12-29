#!/usr/bin/env python3
"""Audit: the integer (or float) width a CALL SITE uses, against the width of the definition it reaches.

PowerPC EABI callers extend a narrow argument or result by the type they see; AArch64 (AAPCS64) leaves the unused bits of a
register unspecified. So a declaration that disagrees with the definition only in an integer width matches retail and can
break the host. No other check looks: `protomatch_audit.py` and `lp64_audit.py` P-decl compare register classes (every
integer under 8 bytes is one class), and the port's `abi_check.py` files integer widths and signedness under `benign`.

What is compared is the declaration visible AT THE CALL (a block extern, a header, no prototype at all), per call:

  W-arg      the definition reads an integer parameter wider than the caller passes it: the upper bits are whatever the
             caller's register held (defect candidate; only for a parameter the body names)
  W-ret      the caller reads an integer result wider than the definition returns, and uses those bits (defect candidate;
             a result converted back to the narrow type at the call is not a row)
  W-float    a call with no prototype promotes a float to double (or passes an integer) where the definition takes the
             other register or width (defect)
  W-missing  the call passes fewer arguments than the definition names (defect candidate: the host register is stale)
  C-arg      a function converted to a function pointer type that passes narrower (or fewer) arguments than it reads
  N-generic  a function stored as `void (*)(void)`: generic slot, the reader casts it back (info)
  C-ret      ... or that reads a wider result than it returns
  N-clean    a W-arg / W-ret whose host register is extended anyway: a constant, a comparison or a load of an unsigned type that fits (info)
  N-low      a W-arg whose definition observes only the bytes that were passed: it truncates, masks or stores narrow (info)
  N-int64    an unsigned 32-bit value into a 64-bit integer: `lp64_audit.py` P-int64 (info)
  N-arg      the caller passes wider than the definition reads, or another signedness at the same narrow width: the callee
             extends from its own type on both sides; retail differs only if its callee trusts the caller (info)
  S-ret      the same for a result (info)

A row says the ABI allows a wrong value, not that GCC produces one: read the AArch64 asm of the caller and the callee.
Pointer against integer is `protomatch_audit.py`'s. `--all` lists the info rows. Verdicts: `protowidth_triage.json`,
`[{"file", "fn" (callee), "check"?, "caller"?, "why"}]`.

  python3 tools/portable/protowidth_audit.py [--version GFZE01|GFZP01|GFZJ01] [--all] [--json OUT] [--jobs N]
        [--only SUBSTR] [--no-triage] [--no-scan-cache] [--asm] [--selftest]

`--asm` compiles each caller with the port's GCC flags and reads the last write of the argument register before the call:
`ok` (extended as the passed type), `bad` (extended the other way), `unknown`, `inlined`. It classes, it does not prove: a
branch between the write and the call is not followed, and `ok` is one build of one compiler.

Exit 1 while a candidate row is open. Not seen: a call through a function pointer whose value comes from data (tables),
a definition in assembly, a variadic callee.
"""
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402
import _only  # noqa: E402
import portflags  # noqa: E402
from _clang import K, rel, scan, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402

TK = ci.TypeKind
PTR = {TK.POINTER, TK.BLOCKPOINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY,
       TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO}
SIGNED = {TK.CHAR_S, TK.SCHAR, TK.SHORT, TK.INT, TK.LONG, TK.LONGLONG}
UNSIGNED = {TK.BOOL, TK.CHAR_U, TK.UCHAR, TK.CHAR16, TK.CHAR32, TK.USHORT, TK.UINT, TK.ULONG, TK.ULONGLONG, TK.WCHAR}
CANDIDATE = ("W-arg", "W-ret", "W-float", "W-missing", "C-arg", "C-ret")
WRAP = (K.PAREN_EXPR, K.UNEXPOSED_EXPR)


def info(t):
    """(kind, bytes, signed, spelling): kind 'i' integer, 'p' pointer, 'f' float, 'v' void, 'o' other."""
    spelled = t.spelling
    t = t.get_canonical()
    k = t.kind
    if k == TK.ENUM:
        under = t.get_declaration().enum_type.get_canonical()
        return ("i", max(t.get_size(), 0), under.kind in SIGNED, spelled)
    if k in SIGNED or k in UNSIGNED:
        return ("i", t.get_size(), k in SIGNED, spelled)
    if k in PTR:
        return ("p", 8, False, spelled)
    if k == TK.FLOAT:
        return ("f", 4, True, spelled)
    if k in (TK.DOUBLE, TK.LONGDOUBLE):
        return ("f", 8, True, spelled)
    if k == TK.VOID:
        return ("v", 0, False, spelled)
    return ("o", max(t.get_size(), 0), False, spelled)


def signature(t):
    """A function type as {"proto", "variadic", "params", "ret"}."""
    t = t.get_canonical()
    proto = t.kind == TK.FUNCTIONPROTO
    return {"proto": proto, "variadic": bool(proto and t.is_function_variadic()),
            "params": [info(a) for a in t.argument_types()] if proto else [], "ret": info(t.get_result())}


def pointed_function(t):
    """The function type behind a function pointer type, else None."""
    t = t.get_canonical()
    if t.kind != TK.POINTER:
        return None
    p = t.get_pointee().get_canonical()
    return p if p.kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO) else None


def fits(src, dest):
    """A load of a value of type `src` leaves it extended as `dest`: only an unsigned one is certain (GCC passes a signed
    short on with `ldrh`, fn_80074188's four arguments)."""
    return not src[2] and (src[1] < dest[1] or (src[1] == dest[1] and not dest[2]))


def clean(e, dest):
    """True when the host register that carries `e` converted to `dest` is extended as `dest` whatever GCC does: a constant,
    a truth value, or a memory load whose own type fits. A local, a parameter, arithmetic or a call result is not."""
    k = e.kind
    if k in WRAP:
        kids = list(e.get_children())
        return len(kids) == 1 and clean(kids[0], dest)
    if k in (K.INTEGER_LITERAL, K.CHARACTER_LITERAL, K.CXX_BOOL_LITERAL_EXPR, K.CXX_UNARY_EXPR):
        return True
    if k == K.UNARY_OPERATOR:
        op = next(iter(e.get_tokens()), None)
        op = op.spelling if op is not None else ""
        if op == "!":
            return True
        kids = list(e.get_children())
        if op == "-" and kids and kids[0].kind == K.INTEGER_LITERAL:
            return True
        if op == "*":
            got = info(e.type)
            return got[0] == "i" and fits(got, dest)
        return False
    if k == K.BINARY_OPERATOR:
        B = ci.BinaryOperator
        op = e.binary_operator
        if op in (B.LT, B.GT, B.LE, B.GE, B.EQ, B.NE, B.LAnd, B.LOr):
            return True
        kids = list(e.get_children())
        if op == B.And and len(kids) == 2:
            mask = _clang.strip(kids[1])
            if mask.kind == K.INTEGER_LITERAL:
                tok = next(iter(mask.get_tokens()), None)
                if tok is not None:
                    value = int(tok.spelling.rstrip("uUlL"), 0)
                    return value < (1 << (dest[1] * 8 - (1 if dest[2] else 0)))
        return False
    if k == K.CONDITIONAL_OPERATOR:
        kids = list(e.get_children())
        return len(kids) == 3 and clean(kids[1], dest) and clean(kids[2], dest)
    if k == K.CSTYLE_CAST_EXPR:
        kids = list(e.get_children())
        got = info(e.type)
        return bool(kids) and got[0] == "i" and fits(got, dest) and clean(kids[-1], got)
    if k == K.DECL_REF_EXPR:
        ref = e.referenced
        if ref is None:
            return False
        if ref.kind == K.ENUM_CONSTANT_DECL:
            return True
        if ref.kind == K.VAR_DECL and (ref.semantic_parent.kind == K.TRANSLATION_UNIT
                                       or ref.storage_class in (ci.StorageClass.STATIC, ci.StorageClass.EXTERN)):
            got = info(e.type)
            return got[0] == "i" and fits(got, dest)
        return False
    if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        got = info(e.type)
        return got[0] == "i" and fits(got, dest)
    return False


def operator_of(e):
    """The spelled operator of a unary or compound-assignment cursor."""
    kids = list(e.get_children())
    toks = list(e.get_tokens())
    if e.kind == K.UNARY_OPERATOR:
        if not toks:
            return ""
        return toks[0].spelling if toks[0].spelling in ("!", "-", "+", "~", "*", "&", "++", "--") else toks[-1].spelling
    end = kids[0].extent.end.offset
    for t in toks:
        if t.extent.start.offset >= end and t.spelling.endswith("=") and t.spelling not in ("==", "<=", ">=", "!="):
            return t.spelling
    return ""


MODULAR = ("+", "-", "*", "&", "|", "^")


def consumed(stack, width, fn_ret):
    """Low bytes of the `width`-byte integer value at the top of `stack` that its context can observe (0: none). Additions,
    subtractions, products and bit operations pass the question on: their low bytes depend only on the low bytes."""
    node = stack[-1][1]
    for i in range(len(stack) - 2, -1, -1):
        parent = stack[i][0]
        k = parent.kind
        if k == K.PAREN_EXPR:
            node = parent
            continue
        if k in (K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            got = info(parent.type)
            if got[0] == "v":
                return 0
            if got[0] != "i":
                return width
            if got[1] < width:
                width = got[1]
            node = parent
            continue
        if k == K.UNARY_OPERATOR:
            op = operator_of(parent)
            if op in ("-", "+", "~", "++", "--"):
                node = parent
                continue
            return width
        if k == K.BINARY_OPERATOR:
            B = ci.BinaryOperator
            op = parent.binary_operator
            kids = list(parent.get_children())
            if len(kids) != 2:
                return width
            left = kids[0] == node
            if op == B.Assign:
                return 0 if left else min(info(kids[0].type)[1], width)
            if op == B.Comma:
                if left:
                    return 0
                node = parent
                continue
            if op in (B.Add, B.Sub, B.Mul, B.And, B.Or, B.Xor) or (op == B.Shl and left):
                got = info(parent.type)
                if got[0] != "i":
                    return width       # pointer arithmetic: the whole value is an index
                if op == B.And:
                    other = _clang.strip(kids[1] if left else kids[0])
                    tok = next(iter(other.get_tokens()), None) if other.kind == K.INTEGER_LITERAL else None
                    if tok is not None:
                        mask = int(tok.spelling.rstrip("uUlL"), 0)
                        width = min(width, (mask.bit_length() + 7) // 8)
                node = parent
                continue
            return width
        if k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kids = list(parent.get_children())
            modular = operator_of(parent)[:-1] in MODULAR
            if len(kids) == 2 and kids[1] == node:
                return min(info(kids[0].type)[1], width) if modular else width
            if not modular:
                return width
            node = parent
            continue
        if k in (K.COMPOUND_STMT, K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT):
            return 0
        if k == K.VAR_DECL:
            got = info(parent.type)
            return min(got[1], width) if got[0] == "i" else width
        if k == K.RETURN_STMT:
            return min(fn_ret[1], width) if fn_ret[0] == "i" else width
        if k == K.FOR_STMT:
            step = node.kind in (K.COMPOUND_ASSIGNMENT_OPERATOR, K.UNARY_OPERATOR, K.CALL_EXPR) or (
                node.kind == K.BINARY_OPERATOR and node.binary_operator == ci.BinaryOperator.Assign)
            return 0 if step else width
        if k in (K.IF_STMT, K.WHILE_STMT, K.DO_STMT):
            kids = list(parent.get_children())
            body = (k == K.IF_STMT and kids and kids[0] != node) or (k == K.WHILE_STMT and kids and kids[-1] == node) \
                or (k == K.DO_STMT and kids and kids[0] == node)
            return 0 if body else width
        if k == K.CALL_EXPR:
            callee = next(iter(parent.get_children()), None)
            args = list(parent.get_arguments())
            if callee is None or node not in args:
                return width
            ft = callee.type.get_canonical()
            ft = pointed_function(ft) or ft
            if ft.kind != TK.FUNCTIONPROTO:
                return width
            params = list(ft.argument_types())
            n = args.index(node)
            got = info(params[n]) if n < len(params) else None
            return min(got[1], width) if got and got[0] == "i" else width    # the inner call has its own row
        return width
    return width


def target_type(stack):
    """The function type a function designator is converted to by its context (None: not visible)."""
    node = stack[-1][1]
    for i in range(len(stack) - 2, -1, -1):
        parent = stack[i][0]
        k = parent.kind
        if k in WRAP or (k == K.UNARY_OPERATOR and pointed_function(parent.type) is not None):
            node = parent
            continue
        if k == K.CSTYLE_CAST_EXPR:
            return pointed_function(parent.type)
        if k == K.VAR_DECL:
            return pointed_function(parent.type)
        if k == K.BINARY_OPERATOR:
            kids = list(parent.get_children())
            if len(kids) == 2 and kids[1] == node:
                return pointed_function(kids[0].type)
            return None
        if k == K.CALL_EXPR:
            args = list(parent.get_arguments())
            callee = next(iter(parent.get_children()), None)
            if callee is None or node not in args:
                return None
            ft = callee.type.get_canonical()
            ft = pointed_function(ft) or ft
            if ft.kind != TK.FUNCTIONPROTO:
                return None
            params = list(ft.argument_types())
            n = args.index(node)
            return pointed_function(params[n]) if n < len(params) else None
        if k == K.INIT_LIST_EXPR:
            kids = list(parent.get_children())
            t = parent.type.get_canonical()
            if node not in kids:
                return None
            n = kids.index(node)
            if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                return pointed_function(t.element_type)
            if t.kind == TK.RECORD:
                fields = list(t.get_fields())
                return pointed_function(fields[n].type) if n < len(fields) else None
            return None
        return None
    return None


def per_file(tu, path):
    errors = sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error)
    here = rel(path)
    defs, calls, convs = [], [], []

    def walk(c, stack, fn):
        k = c.kind
        if k == K.DECL_REF_EXPR and fn.get("params"):
            ref = c.referenced
            for i, p in enumerate(fn["params"]):
                if ref is not None and ref == p:
                    got = info(p.type)
                    width = got[1] if got[0] != "i" else consumed(stack, got[1], fn["ret"])
                    fn["reads"][i] = max(fn["reads"][i], width)
        if k == K.CALL_EXPR:
            kids = list(c.get_children())
            callee = _clang.strip(kids[0]) if kids else None
            while callee is not None and callee.kind in WRAP:
                callee = next(iter(callee.get_children()), None)
            ref = callee.referenced if callee is not None and callee.kind == K.DECL_REF_EXPR else None
            if ref is not None and ref.kind == K.FUNCTION_DECL and not ref.spelling.startswith("__builtin"):
                seen = signature(callee.type)
                nodes = list(c.get_arguments())
                args = [info(a.type) for a in nodes]
                passed = [seen["params"][i] if seen["proto"] and i < len(seen["params"]) else args[i]
                          for i in range(len(args))]
                safe = [passed[i][0] == "i" and clean(a, passed[i]) for i, a in enumerate(nodes)]
                calls.append({"name": ref.spelling, "caller": fn["name"], "file": here, "line": c.location.line,
                              "static": ref.storage_class == ci.StorageClass.STATIC, "sig": seen, "args": args, "safe": safe,
                              "use": consumed(stack, seen["ret"][1], fn["ret"]) if seen["ret"][0] == "i" else 0})
                for a in kids[1:]:
                    walk_in(a, stack, fn)
                return
        if k == K.DECL_REF_EXPR:
            ref = c.referenced
            if ref is not None and ref.kind == K.FUNCTION_DECL:
                to = target_type(stack)
                if to is not None:
                    convs.append({"name": ref.spelling, "caller": fn["name"], "file": here, "line": c.location.line,
                                  "static": ref.storage_class == ci.StorageClass.STATIC, "sig": signature(to),
                                  "to": to.spelling})
        for child in c.get_children():
            walk_in(child, stack, fn)

    def walk_in(child, stack, fn):
        stack.append((child, child))
        walk(child, stack, fn)
        stack.pop()

    for top in tu.cursor.get_children():
        if top.location.file is None or rel(top.location.file.name) != here:
            continue
        fn = {"name": top.spelling, "ret": ("v", 0, False, "void")}
        if top.kind == K.FUNCTION_DECL and top.is_definition():
            sig = signature(top.type)
            params = list(top.get_arguments())
            named = {x.referenced for x in top.walk_preorder() if x.kind == K.DECL_REF_EXPR and x.referenced is not None}
            fn["ret"] = sig["ret"]
            fn["params"], fn["reads"] = params, [0] * len(params)
            returns = [next(iter(x.get_children()), None) for x in top.walk_preorder() if x.kind == K.RETURN_STMT]
            defs.append({"clean_ret": sig["ret"][0] == "i" and all(r is not None and clean(r, sig["ret"]) for r in returns),
                         "name": top.spelling, "file": here, "line": top.location.line,
                         "static": top.storage_class == ci.StorageClass.STATIC, "variadic": sig["variadic"],
                         "params": [info(a.type) for a in params], "used": [a in named for a in params],
                         "pnames": [a.spelling for a in params], "ret": sig["ret"], "reads": fn["reads"]})
        elif top.kind != K.VAR_DECL:
            continue
        stack = [(top, top)]
        walk(top, stack, fn)
    return {"defs": defs, "calls": calls, "convs": convs, "errors": errors, "path": here}


def module_of(path):
    parts = path.split("/")
    if path.startswith("src/rel/"):
        return parts[2]
    return "dol" if path.startswith("src/dol/") else parts[0]


def resolve(ref, defs):
    """The definitions a reference can reach: its own file for a static one, else its module's, else the DOL's."""
    cands = defs.get(ref["name"], [])
    if ref["static"]:
        return [d for d in cands if d["static"] and d["file"] == ref["file"]]
    cands = [d for d in cands if not d["static"]]
    mod = module_of(ref["file"])
    for want in (mod, "dol"):
        got = [d for d in cands if module_of(d["file"]) == want]
        if got:
            return got
    return cands if len({d["file"] for d in cands}) == 1 else []


def judge_call(call, d):
    """[(check, param index or -1, why)] of one call against one definition."""
    rows = []
    sig, args = call["sig"], call["args"]
    for i, want in enumerate(d["params"]):
        if i >= len(args):
            if d["used"][i] and not d["variadic"]:
                rows.append(("W-missing", i, f"parameter {i + 1} `{want[3]} {d['pnames'][i]}` is read by the "
                             f"definition and the call passes {len(args)} argument(s)"))
            continue
        given = sig["params"][i] if sig["proto"] and i < len(sig["params"]) else args[i]
        how = "declared" if sig["proto"] else "promoted, no prototype"
        if want[0] == "i" and given[0] == "i":
            if want[1] > given[1]:
                if d["used"][i]:
                    check = "N-low" if d["reads"][i] <= given[1] else "N-clean" if call["safe"][i] else "W-arg"
                    if check == "W-arg" and want[1] == 8 and given[1] == 4 and not given[2]:
                        check = "N-int64"
                    why = f"parameter {i + 1} is `{want[3]}` in the definition and `{given[3]}` ({how}) at the call"
                    rows.append((check, i, why))
            elif want[1] < 4 and (want[1] < given[1] or want[2] != given[2]):
                rows.append(("N-arg", i, f"parameter {i + 1} is `{want[3]}` in the definition and `{given[3]}` "
                             f"({how}) at the call"))
        elif not sig["proto"] and "p" not in (want[0], given[0]) and "o" not in (want[0], given[0]):
            if (want[0], want[1]) != (given[0], given[1]) and d["used"][i]:
                rows.append(("W-float", i, f"parameter {i + 1} is `{want[3]}` in the definition, the unprototyped "
                             f"call passes `{given[3]}`"))
    seen, real = sig["ret"], d["ret"]
    if seen[0] == "i" and real[0] == "i":
        if seen[1] > real[1]:
            if call["use"] > real[1]:
                rows.append(("N-clean" if d["clean_ret"] else "W-ret", -1, f"the definition returns `{real[3]}`, the call reads `{seen[3]}`"))
        elif real[1] < 4 and seen[1] == real[1] and seen[2] != real[2] and call["use"]:
            rows.append(("S-ret", -1, f"the definition returns `{real[3]}`, the call reads `{seen[3]}`"))
    return rows


def judge_conv(conv, d):
    rows = []
    sig = conv["sig"]
    if sig["proto"] and not d["variadic"]:
        for i, want in enumerate(d["params"]):
            if i >= len(sig["params"]):
                if d["used"][i]:
                    # `(void (*)(void))` stores an address in a generic slot: the caller of the slot casts it back
                    rows.append(("N-generic" if not sig["params"] else "C-arg", i, f"converted to `{conv['to']}`, which does not pass parameter {i + 1} "
                                 f"`{want[3]} {d['pnames'][i]}` that the definition reads"))
                continue
            given = sig["params"][i]
            if want[0] == "i" and given[0] == "i" and want[1] > given[1] and d["used"][i]:
                rows.append(("C-arg", i, f"converted to `{conv['to']}`: parameter {i + 1} is passed as `{given[3]}`, "
                             f"read as `{want[3]}`"))
    seen, real = sig["ret"], d["ret"]
    if seen[0] == "i" and real[0] == "i" and seen[1] > real[1]:
        rows.append(("C-ret", -1, f"converted to `{conv['to']}`: read as `{seen[3]}`, returned as `{real[3]}`"))
    return rows


def analyse(results):
    defs = {}
    for r in results:
        for d in r["defs"]:
            defs.setdefault(d["name"], []).append(d)
    rows = {}
    for kind, judge in (("calls", judge_call), ("convs", judge_conv)):
        for r in results:
            for ref in r[kind]:
                for d in resolve(ref, defs):
                    for check, idx, why in judge(ref, d):
                        key = f"{check}|{ref['file']}|{ref['caller']}|{ref['name']}|{idx}|{why}"
                        extra = {}
                        if idx >= 0 and kind == "calls" and check == "W-arg":
                            sig = ref["sig"]
                            given = sig["params"][idx] if sig["proto"] and idx < len(sig["params"]) else ref["args"][idx]
                            extra = {"given": list(given[:3]), "want": list(d["params"][idx][:3]),
                                     "reg": sum(1 for x in d["params"][:idx] if x[0] != "f")}
                        rows.setdefault(key, {"key": key, "check": check, "file": ref["file"], "line": ref["line"],
                                              "caller": ref["caller"], "fn": ref["name"], "param": idx, "why": why,
                                              "defined": f"{d['file']}:{d['line']}",
                                              "severity": "high" if check in CANDIDATE else "info", **extra})
    return sorted(rows.values(), key=lambda x: (x["severity"], x["check"], x["file"], x["line"], x["key"]))


SIGN_EXTENDS = {"ldrsb": 1, "sxtb": 1, "ldrsh": 2, "sxth": 2}
ZERO_EXTENDS = {"ldrb": 1, "uxtb": 1, "ldrh": 2, "uxth": 2}


def register_writer(listing, callee, reg):
    """For every `bl callee` of a function listing, the last instruction before it that writes w<reg> / x<reg>, register moves
    followed to their source (the scan is linear: a branch target in between is not considered)."""
    ins = []
    for line in listing.splitlines():
        m = re.match(r"\s*[0-9a-f]+:\s+(\S+)\s*(.*)", line)
        if m and not m.group(1).startswith("R_AARCH64"):
            ins.append([m.group(1), m.group(2).split("//")[0].strip(), ""])
        elif ins and "R_AARCH64" in line:
            ins[-1][2] = line.split()[-1]

    def writer(n, want):
        for i in range(n - 1, -1, -1):
            op, args, _ = ins[i]
            if op == "bl":
                if int(want) < 19:
                    return ("call", "value left by a previous call")
                continue
            if op.startswith(("str", "stp", "stur", "cmp", "cmn", "tst", "b.", "cb", "tb", "ret")) or op == "b":
                continue
            first = [a.strip() for a in args.split(",")]
            written = first[:2] if op == "ldp" else first[:1]
            if f"w{want}" in written or f"x{want}" in written:
                source = re.match(r"[wx](\d+)$", first[1]) if op == "mov" and len(first) == 2 else None
                return writer(i, source.group(1)) if source else (op, f"{op} {args}")
        return ("entry", "the caller's own incoming register")

    return [writer(n, str(reg)) for n, (op, _, reloc) in enumerate(ins)
            if op in ("bl", "b") and reloc.split("+")[0] == callee]


def judge_writer(op, text, given):
    """"ok": the instruction leaves the register extended as the passed type `given`; "bad": extended the other way;
    "unknown": nothing says (arithmetic, a move, a full-width load)."""
    size, signed = given[1], given[2]
    if op in SIGN_EXTENDS:
        width = SIGN_EXTENDS[op]
        return "ok" if signed and width <= size else "bad" if width <= size else "unknown"
    if op in ZERO_EXTENDS:
        width = ZERO_EXTENDS[op]
        return "ok" if width < size or (width == size and not signed) else "bad" if width == size else "unknown"
    if op == "mov" and re.search(r"#-?(0x)?[0-9a-f]+", text) or op == "cset":
        return "ok"
    if op == "mov" and re.search(r"[wx]zr", text):
        return "ok"
    return "unknown"


def check_asm(rows, version, port):
    """Adds "asm" (ok / bad / unknown / inlined) to the rows that carry a register, from the port's GCC output."""
    flags = portflags.gcc_flags("aarch64", version, port)
    gcc = Path(os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64")) / "bin/aarch64-none-elf-gcc"
    dump = gcc.with_name("aarch64-none-elf-objdump")
    with tempfile.TemporaryDirectory() as tmp:
        objects = {}
        for r in rows:
            if "reg" not in r:
                continue
            path = r.get("unit") or r["file"]
            if path not in objects:
                obj = Path(tmp) / f"{len(objects)}.o"
                done = subprocess.run([str(gcc), *flags, "-I", "include", "-I", f"build/{version}/include", "-c", path,
                                       "-o", str(obj)], capture_output=True, text=True)
                objects[path] = obj if done.returncode == 0 else None
            obj = objects[path]
            if obj is None:
                r["asm"], r["asm_text"] = "unknown", "the caller's file does not compile"
                continue
            listing = subprocess.run([str(dump), "-dr", "--no-show-raw-insn", f"--section=.text.{r['caller']}", str(obj)],
                                     capture_output=True, text=True).stdout
            sites = register_writer(listing, r["fn"], r["reg"])
            if not sites:
                r["asm"], r["asm_text"] = "inlined", "no call of the callee in the caller's section"
                continue
            verdicts = [(judge_writer(op, text, r["given"]), text) for op, text in sites]
            rank = {"bad": 0, "unknown": 1, "ok": 2}
            worst = min(verdicts, key=lambda v: rank[v[0]])
            r["asm"], r["asm_text"] = worst
            if r["asm"] == "ok":
                r["severity"] = "info"


def set_version(version):
    """The parse defines and include directory of `version` (`_clang.ARGS` is GFZE01's)."""
    if version == "GFZE01":
        return
    old = portflags.version_defines("GFZE01", declspec=False)
    new = portflags.version_defines(version, declspec=False)
    args = [a for a in _clang.ARGS if a not in old] + new
    args = [a.replace("build/GFZE01/include", f"build/{version}/include") for a in args]
    _clang.ARGS[:] = args


def files_of(version, argv):
    files = source_files(_only.read_all([a for a in argv if a != "--regional"]))
    if version != "GFZE01":
        import regunits
        files = sorted(set(files) | {str(u) for u in regunits.dedupe_units(regunits.all_units(version))})
    return files


def triage(rows, path):
    entries = json.loads(path.read_text()) if path.exists() else []
    used = set()
    for r in rows:
        for n, e in enumerate(entries):
            if e["file"] == r["file"] and e["fn"] == r["fn"] and e.get("check", r["check"]) == r["check"] \
                    and e.get("caller", r["caller"]) == r["caller"]:
                r["severity"], r["why_triaged"] = "info", e["why"]
                used.add(n)
                break
    return [e for n, e in enumerate(entries) if n not in used]


SELFTEST = {
    "def.c": """
typedef signed short s16; typedef int s32; typedef unsigned char u8; typedef unsigned int u32; typedef float f32;
s32 out;
void wide(s32 a) { out = a; }
void unread(s32 a) { }
u8 narrow_ret(void) { return out + 1; }
void one_float(f32 x) { out = x; }
void two(s32 a, s32 b) { out = a + b; }
void short_param(s16 a) { out = a; }
void slot(s32 a) { out = a; }
void keep(s32 a) { out = a; }
struct { u8 b[4]; } bytes;
void low(s32 a) { bytes.b[0] = a; bytes.b[1] = (u8) a + 1; if (a & 0xff) out = (u8)(a - 3); }
void index_it(s32 a) { out = bytes.b[a]; }
u8 kept;
u8 loaded_ret(void) { if (out) return 0; return kept; }
""",
    "use.c": """
typedef signed short s16; typedef int s32; typedef unsigned char u8; typedef float f32;
extern void wide(s16 a);
extern void unread(s16 a);
extern s32 narrow_ret(void);
extern void one_float();
extern void two();
extern void short_param(s32 a);
extern void slot(s16 a);
extern void keep(s16 a);
extern void low(u8 a);
extern void index_it(u8 a);
extern s32 loaded_ret(void);
s32 sink; u8 small; void (*hook)(s16); struct { s16 half; u16 other; u8 byte; } rec;
void caller(s32 v) {
    keep(3); keep(rec.byte); keep(v == 1);
    sink = loaded_ret();
    keep(rec.other);
    low(v); index_it(v);
    small = narrow_ret() - 1;
    wide(v);
    unread(v);
    sink = narrow_ret();
    small = narrow_ret();
    sink = (u8) narrow_ret();
    narrow_ret();
    one_float(1.0f);
    two(v);
    short_param(v);
    hook = (void (*)(s16)) slot;
}
""",
}
EXPECT = {("W-arg", "wide"), ("W-ret", "narrow_ret"), ("W-float", "one_float"), ("W-missing", "two"),
          ("N-arg", "short_param"), ("C-arg", "slot"), ("N-clean", "keep"), ("N-clean", "loaded_ret"), ("W-arg", "keep"), ("N-low", "low"), ("W-arg", "index_it")}


def selftest():
    index = ci.Index.create()
    results = []
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp).resolve()
        old = _clang.ROOT
        _clang.ROOT = root
        _clang._rel_memo.clear()
        try:
            for name, text in SELFTEST.items():
                (root / name).write_text(text)
                results.append(per_file(index.parse(str(root / name), args=_clang.ARGS), str(root / name)))
            for r in results:      # one module for both fixtures
                for x in r["defs"] + r["calls"] + r["convs"]:
                    x["file"] = "src/dol/" + x["file"]
            rows = analyse(results)
        finally:
            _clang.ROOT = old
            _clang._rel_memo.clear()
    got = {(r["check"], r["fn"]) for r in rows}
    ret_rows = [r for r in rows if r["check"] == "W-ret"]
    ok = got == EXPECT and len(ret_rows) == 1 and len([r for r in rows if (r["check"], r["fn"]) == ("W-arg", "keep")]) == 1
    for miss in sorted(EXPECT - got):
        print("FAIL missing", miss)
    for extra in sorted(got - EXPECT):
        print("FAIL unexpected", extra)
    # --asm: the shape of the fader defect (a signed short spilled and reloaded with ldrh), a register move, an extension
    listing = """   0:\tldrh\tw19, [sp, #152]
   4:\tbl\t0 <caller>
\t\t\t4: R_AARCH64_CALL26\tother
   8:\tmov\tw1, w19
   c:\tbl\t0 <caller>
\t\t\tc: R_AARCH64_CALL26\tsetter
  10:\tldrsh\tw1, [sp, #152]
  14:\tbl\t0 <caller>
\t\t\t14: R_AARCH64_CALL26\tsetter
"""
    short = ("i", 2, True)
    verdicts = [judge_writer(op, text, short) for op, text in register_writer(listing, "setter", 1)]
    if verdicts != ["bad", "ok"]:
        print("FAIL asm", verdicts)
        ok = False
    print(f"selftest: {len(EXPECT & got)}/{len(EXPECT)} expected rows, {len(got - EXPECT)} unexpected: "
          + ("OK" if ok else "FAIL"))
    return 0 if ok else 1


def main(argv):
    if "--selftest" in argv:
        return selftest()
    version = argv[argv.index("--version") + 1] if "--version" in argv else "GFZE01"
    set_version(version)
    files = files_of(version, argv)
    results = list(scan(files, per_file, label="files", cache=True, salt=version))
    bad = [r["path"] for r in results if r["errors"]]
    rows = analyse(results)
    stale = [] if "--no-triage" in argv else triage(rows, Path(__file__).resolve().with_name("protowidth_triage.json"))
    only = _only.value(argv)
    rows = [r for r in rows if _only.keep(only, r["file"], r["fn"])]
    if "--asm" in argv:
        units = {(rel(p), c["caller"]): p for r, p in zip(results, files) if p != r["path"] for c in r["calls"]}
        for r in rows:
            r["unit"] = units.get((r["file"], r["caller"]))
        check_asm(rows, version, _clang._PORT)
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1))
    shown = rows if "--all" in argv else [r for r in rows if r["severity"] != "info"]
    for r in shown:
        print(f"{r['severity']:4} {r['check']:9} {r['file']}:{r['line']} {r['caller']} -> {r['fn']} "
              f"({r['defined']}): {r['why']}"
              + (f" [asm {r['asm']}: {r['asm_text']}]" if "asm" in r else ""))
    count = {}
    for r in rows:
        count[r["check"]] = count.get(r["check"], 0) + 1
    print(f"{version}: {len(files)} files, {len(bad)} with parse errors, "
          + " ".join(f"{k}={v}" for k, v in sorted(count.items()))
          + f"; {sum(1 for r in rows if r['severity'] != 'info')} open")
    if stale and not only:
        print(f"{len(stale)} triage entr(ies) match no row")
    for p in bad[:10]:
        print("parse errors:", p)
    return 1 if any(r["severity"] != "info" for r in rows) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
