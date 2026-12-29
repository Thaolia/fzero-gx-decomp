#!/usr/bin/env python3
"""asmcheck: run the retail PowerPC asm of a function and the host C that stands in for it on the same inputs, and compare.

PAL (and JP) code that has no matching C is written as host-only C read against the retail asm: MWCC does not build it for that
version, so nothing proves it equals the asm. This tool does. It

  1. finds FUNCTION in the live units of build/<V>/config.json (the asm listing gives its bounds; names are looked up through
     config/<V>/<module>/symbols.txt, never through the suffix of a name) and decodes the words of orig/<V>/files/*.rel, the
     relocation records patching every immediate and branch target as the loader does (asmcheck_ppc.py: a small PowerPC
     interpreter, asmcheck_rel.py: the retail side);
  2. compiles the host source with the port's GCC flags (portflags.py, the architecture flags removed: the harness runs on the
     x86-64 build machine, which is LP64 like the Switch) into a harness that includes the TU, defines the objects and the
     callee stubs of the spec, and runs every case in one process;
  3. runs both sides on the same cases and compares, per case: the ordered log of calls to the stubbed callees (name and
     arguments), the return value, and the fields of the objects named in the spec; the asm side also reports every byte it wrote
     outside the stack, the spec objects and the allocated blocks (an effect the spec does not compare).

  python3 tools/portable/asmcheck.py FUNCTION --module M --version GFZP01 --host-source SRC.c [--spec spec.json]
      [--root DIR] [--build-root DIR] [--orig-root DIR] [--host-root DIR] [--cc gcc] [--workdir DIR] [--sample N] [--max-cases N] [--show N]
      [--trace CASE] [--dump CASE] [--aarch64]
  python3 tools/portable/asmcheck.py FUNCTION --module M --version V --skeleton     print a spec skeleton (callees, objects) from the asm

Roots (all read-only; each defaults to the one before): --root = the tree with config/<V>/ (symbols.txt), default the current directory;
--build-root = the build/ directory with <V>/config.json and the asm listings (default ROOT/build; a work copy has none: name the main
tree's); --orig-root = the orig/ directory (default ROOT/orig); --host-root = the tree whose include/, .fzgx/portable and build/<V>/include
the host C is compiled with (default ROOT). A checkout that holds the retail inputs can be --root while the host C and its headers are a
work copy: `--root MAIN_TREE --host-root WORKCOPY --host-source WORKCOPY/src/...`.

Module "main" (the DOL) is accepted for the function itself: its words come from orig/<V>/sys/main.dol, r2 / r13 (the SDA bases) from the
`lis/ori` of __init_registers in that DOL (never a constant of the tool); a version whose DOL is not there is refused with a message.

Exit status: 0 every case equal; 1 a difference (or an unmodelled write); 2 the tool could not run (spec error, the host does not
compile, an unmapped read, a callee without a stub, a function-pointer call the spec does not know) or the function uses an opcode
the interpreter does not model (the message names the opcode and the address). It never writes into the repository: scratch files
go to --workdir (default a temporary directory, removed unless --keep).

SPEC (JSON; every key but "function" is optional; unknown keys are an error)
  "function": {"host": "fn_8_2494",             C name of the host function (default: FUNCTION)
               "args": [{"kind": "s32", "value": "$a"}, ...],   in order; value: a number, "$var" (a case input), or for
                                                 kind "ptr" {"obj": "label", "off": 0} / null (NULL); more than 8 integer or 8 float
                                                 arguments go to the stack as the EABI says (8(r1) up)
               "variadic": true,                the function takes `...`: CR1.EQ is set when a float argument is passed (its prologue's
                                                 `bne cr1` decides whether f1..f8 are saved)
               "ret": "void"}                   void s8 u8 s16 u16 s32 u32 f32 f64 ptr (compared masked to the width)
  "inputs":  {"var": [v, v, ...] | {"range": [lo, hi, step]} | {"random": n, "min": a, "max": b, "seed": s, "float": false}, ...}
                                                 the cross product of the lists is the set of cases; numbers are ints or floats,
                                                 strings "0x1F" accepted
  "cases":   [{"var": v, ...}, ...]              explicit cases (added to the product; a lone "cases" has no product)
  "objects": {"label": {                         every memory object the function reads, writes or points to
        "retail": "symbol"                       symbols.txt name (default: the label); "module": "main_rel" | "main" (the DOL)
        "at": "main_rel:.bss:0x7031C"            or an explicit place; main: "main:0x801A9B58". Used when symbols.txt lacks the
                                                 name; the asm operands of the function name relocation targets too ("relocation"),
                                                 and a name that symbols.txt and the relocations place differently is an error
        "size": 12                               bytes (default: symbols.txt "size:")
        "host": "lbl_1_bss_7031C"                C lvalue of the whole object (default: the label)
        "define": true | "c_decl": "float x;"    the harness defines it (extern in the TU: `__typeof__(host) host;`) | verbatim
        "const": true                            read-only on the host: never restored between cases
        "scratch": true, "size": 3               memory the harness owns (an argument buffer): retail at the end of the heap, the host
                                                 defines it ("c_decl": "unsigned char buf[3];")
        "alloc": 1                               not a named object: the 1st block the function's callees allocate
                                                 ("host" then uses "@" for the block pointer: "(*(Obj *)@)")
        "stride": {"retail": 20, "host": "sizeof(Opt)"}   pointers print as label[index]+rest, so LP64 element sizes do not show
        "init_from_retail": true                 host fields start with the retail bytes, decoded typed (never copied raw)
        "check_initial": true                    compare host and retail contents before any case
        "fields": {"unk_6": {"off": 6, "kind": "s16", "host": "$.unk_6"}, ...}}}
                                                 kinds s8 u8 s16 u16 s32 u32 f32 f64 ptr func, bytes (needs "len"), cstr (needs
                                                 "len"); "$" is the object's host expression; "host" defaults to "$.<name>" (for
                                                 bytes/cstr: the address of the object plus "off"); ptr/func fields compare by
                                                 the label they point at, so the host layout (LP64 pointers) is free
  "seeds":   [{"object": "label", "field": "unk_6", "value": "$mode"}, ...]    typed stores before the call, both sides
  "compare": ["label", ...]                      objects whose fields are compared after the call (default: all with fields)
  "callees": {"retail_symbol": {                 every function the asm calls (a call with no entry stops the tool)
        "module": "main_rel" | "main", "host": "c_name" (default: the symbol),
        "at": "main_rel:.text:0x4A140"           place of a callee that symbols.txt and the relocations lack (a PAL function that only the asm
                                                 listing names; an intra-REL `bl` has no relocation: its target and name are read from the
                                                 branch itself, then from the `# .text:0x.. | 0xADDR |` comments of the module's listings)
        "args": ["s32", "f32", "ptr", "str", "func", "ign", {"kind": "pkt", "fields": [{"off": 0, "kind": "s32", "host_off": 0}, ...]}, ...],
                 logged on both sides; ints from r3.., floats from f1.., then the caller's stack (8(r1) up: 4-byte slots, doubles 8-aligned);
                 "ign": the register is skipped (not logged); "pkt": the argument is
                 a pointer to a struct and the listed fields (retail "off", host "host_off" defaults to "off"; kinds s8..u32 f32 f64 ptr
                 func) are logged in order, NULL as one "NULL". With "byval": true (needs "proto") the host callee takes the struct by
                 value (GXColor, FontColor: the EABI passes a struct by pointer, so the retail side is read the same way)
                 {"kind": "out", "fields": [{"off": 0, "kind": "u32", "value": "$v", "host_off": 0}, ...], "log": "none"|"ptr"|"old"}: the
                 argument is a pointer the callee STORES through: each field is stored at the pointer on both sides (a NULL pointer: nothing),
                 value = number | "$var" | {"values": [..]} / {"counter": [start, step]} (by call number) | {"obj"|"func": label} | null (pointer
                 kinds); "log": nothing (default), the pointer's label, or the fields before the stores ("old": an in / out record)
                 "fmt": the printf format of a variadic callee (needs a "proto" ending in ...): the FORMATTED TEXT is logged, so calls
                 with different conversions compare ("%s" labels and "%02d" numbers of one callee); no ll
                 {"kind": "va", "args": ["s32", "f64", "str", ...]}: the argument is an EABI va_list pointer; the listed kinds (s32 u32 f32 f64
                 ptr str) are read from it (register save area, then the overflow area) and logged; the host stub's parameter is a
                 __builtin_va_list (give a "proto" that names it) read with va_arg
        "effect": "memset" | "memcpy"            the stub also does it (args: dst, value | src, size; returns dst), on both sides
        "host_defined": true                     the host TU DEFINES this function itself: its definition is renamed ac_def_<name> in a copy of the
                                                 TU, so the TU's callers reach this stub (the TU needs a prototype; give a matching "proto")
        "ret": "void" | kind,  "returns": 5 | "$var" | {"values": [..]} (cycled) | {"counter": [start, step]}
                 | {"alloc": {"size_arg": 1, "host_min": 128}}  (a zeroed block; later objects with "alloc": N see it)
                 | {"obj"|"func": "label", "off": 0}  (a pointer to a spec object / function: ret "ptr")
        "proto": "void f(int a, ...)"            C prototype when the TU's own declaration is not what the kinds give
                                                 (variadic: the kinds after the fixed parameters are read with va_arg)}}
  "funcs":   {"label": {"host": "fn_8_E440", "retail": "fn_8_E440", "module": "title"}}   function addresses that are logged or
                                                 stored (kind "func"); printed as the label
  "normalize": [{"side": "host"|"retail"|"both", "pattern": "size=80", "replace": "size=64"}]   regexes on the logged call lines
                                                 (the host sizeof differences); a line that becomes "" is DROPPED (retail-only helper calls:
                                                 `__cvt_fp2unsigned`)
  "unregistered": "error" | "ok"                 a pointer into no spec object / func / block (a stack buffer, a returned text pointer) is a
                                                 difference ("error", default); "ok": it prints as <unregistered> on both sides, is not compared
                                                 by value and is counted in the report (NULL against non-NULL still differs)
  "ignore_writes": ["lbl_x", ...]                symbols.txt names whose writes (the symbol the written address falls in) are known and not
                                                 compared; the report names the symbol to write here
  "includes": ["path.h"], "host_prelude": "C code", "float_tol": 0, "max_steps": 2000000
  "fifo": true                                   the function writes the GX pipe (0xCC008000): every retail store to it, and every host
                                                 fzgx_platform_gx_write_{u8,u16,u32,f32} call, is logged in order with the calls, as
                                                 gx_w8 / gx_w16 / gx_w32(bits) (an f32 logs its bit pattern: the pipe takes bytes)

What is NOT proven (state it when you report a pass): only the listed cases; callees are stubs, so their effects are only what the
spec's returns and logs say; floats compare exactly unless float_tol; host x86-64 SSE, not the Switch's AArch64 (an fma contraction
there is not tested); memory the spec does not name is not compared on the host side; interpreter model limits are in
asmcheck_ppc.py (no XER.SO/OV, no FPSCR, no quantized paired singles (GQR != 0), no fres/frsqrte); a host callee
the spec does not stub traps the harness and stops the run; a callee that the host TU itself DEFINES needs "host_defined" (its definition is
renamed in a copy of the TU; one defined in an included header is not found); object contents other than the spec's seeds come from
the retail files (a REL's .data, the DOL), zeros for .bss. The frame helpers (_savegpr_N ...) are executed, not stubbed: a function that
calls them is checked with the real register saves.
"""
import argparse
import difflib
import itertools
import json
import math
import os
import random
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True   # read-only on the repository: no __pycache__ next to the tools
sys.path.insert(0, HERE)
import asmcheck_ppc as P  # noqa: E402
import asmcheck_rel as R  # noqa: E402


class SpecError(Exception):
    pass


INT_KINDS = {"s8": (1, True, "signed char"), "u8": (1, False, "unsigned char"), "s16": (2, True, "short"), "u16": (2, False, "unsigned short"),
             "s32": (4, True, "int"), "u32": (4, False, "unsigned int")}
FLT_KINDS = {"f32": (4, "float"), "f64": (8, "double")}
ARG_KINDS = set(INT_KINDS) | set(FLT_KINDS) | {"ptr", "str", "func", "ign", "pkt", "out", "va", "fmt"}
FMT_CONV = re.compile(r"%([-+ #0]*)(\*|\d+)?(\.\d*)?(hh|h|ll|l)?([diuxXcsfFeEgG%])")
VA_KINDS = {"s32", "u32", "f32", "f64", "ptr", "str"}      # what a "va" argument can read: one 32-bit register word, a double, a pointer, a string
PKT_KINDS = set(INT_KINDS) | set(FLT_KINDS) | {"ptr", "func"}
GPR_ARGS, FPR_ARGS = 8, 8      # EABI: r3..r10 and f1..f8; every further argument goes to the stack, from 8(r1) of the caller
FIELD_KINDS = set(INT_KINDS) | set(FLT_KINDS) | {"ptr", "func", "bytes", "cstr"}
TOP_KEYS = {"function", "inputs", "cases", "objects", "seeds", "compare", "callees", "funcs", "normalize", "ignore_writes", "includes",
            "host_prelude", "float_tol", "max_steps", "notes", "unregistered", "fifo"}


def cint(kind):
    return INT_KINDS[kind][2]


def num(v):
    if isinstance(v, str):
        return int(v, 0)
    return v


def wrap(kind, v):
    n, sg, _ = INT_KINDS[kind]
    v = int(v) & ((1 << (8 * n)) - 1)
    return v - (1 << (8 * n)) if sg and v >> (8 * n - 1) else v


def chk_keys(d, allowed, ctx):
    bad = set(d) - set(allowed)
    if bad:
        raise SpecError("%s: unknown key(s) %s (allowed: %s)" % (ctx, ", ".join(sorted(bad)), ", ".join(sorted(allowed))))


# ---------------------------------------------------------------------------------------------------------------------------------
# spec
# ---------------------------------------------------------------------------------------------------------------------------------
class Field:
    def __init__(self, name, d, obj):
        chk_keys(d, {"off", "kind", "host", "len"}, "object %s field %s" % (obj.label, name))
        self.name, self.obj = name, obj
        self.off = num(d.get("off", 0))
        self.kind = d.get("kind")
        if self.kind not in FIELD_KINDS:
            raise SpecError("object %s field %s: kind %r (one of %s)" % (obj.label, name, self.kind, ", ".join(sorted(FIELD_KINDS))))
        self.len = num(d["len"]) if "len" in d else None
        if self.kind in ("bytes", "cstr") and not self.len:
            raise SpecError("object %s field %s: kind %s needs \"len\"" % (obj.label, name, self.kind))
        self.host = d.get("host")


class Obj:
    def __init__(self, label, d, default_module):
        chk_keys(d, {"retail", "module", "at", "size", "host", "define", "c_decl", "const", "alloc", "scratch", "stride", "init_from_retail",
                     "check_initial", "fields"}, "object " + label)
        self.label = label
        self.retail = d.get("retail", label)
        self.module = d.get("module", default_module)
        self.at = d.get("at")
        self.size = num(d["size"]) if "size" in d else None
        self.host = d.get("host", label if "alloc" not in d else None)
        self.define = bool(d.get("define", False))
        self.c_decl = d.get("c_decl")
        self.const = bool(d.get("const", False))
        self.alloc = d.get("alloc")
        self.scratch = bool(d.get("scratch", False))
        if self.scratch and self.size is None:
            raise SpecError("object %s: \"scratch\" needs \"size\"" % label)
        self.stride = d.get("stride")
        self.init_from_retail = bool(d.get("init_from_retail", False))
        self.check_initial = bool(d.get("check_initial", False))
        self.fields = {}
        for fn, fd in d.get("fields", {}).items():
            self.fields[fn] = Field(fn, fd, self)
        if self.alloc is not None and (not self.host or "@" not in self.host):
            raise SpecError("object %s: an \"alloc\" object needs a \"host\" expression with @ for the block pointer" % label)
        if self.define and not re.match(r"^[A-Za-z_]\w*$", self.host or ""):
            raise SpecError("object %s: \"define\" needs a plain identifier as host (use c_decl otherwise)" % label)
        self.addr = None


class PktField:
    def __init__(self, d, ctx):
        chk_keys(d, {"off", "kind", "host_off"}, ctx)
        self.kind = d.get("kind")
        if self.kind not in PKT_KINDS:
            raise SpecError("%s: kind %r (one of %s)" % (ctx, self.kind, ", ".join(sorted(PKT_KINDS))))
        self.off = num(d.get("off", 0))
        self.host_off = num(d["host_off"]) if "host_off" in d else self.off


class OutField:
    """One value a callee stores through a pointer argument: retail `off` and host `host_off` (default: the same) from the pointer, the kind of
    the store and the value (a number, "$var", {"values": [..]} / {"counter": [start, step]} cycled by call, {"obj"|"func": label} or null = NULL)."""
    def __init__(self, d, ctx):
        chk_keys(d, {"off", "kind", "host_off", "value"}, ctx)
        self.kind = d.get("kind")
        if self.kind not in PKT_KINDS:
            raise SpecError("%s: kind %r (one of %s)" % (ctx, self.kind, ", ".join(sorted(PKT_KINDS))))
        self.off = num(d.get("off", 0))
        self.host_off = num(d["host_off"]) if "host_off" in d else self.off
        if "value" not in d:
            raise SpecError("%s: \"value\" is required" % ctx)
        self.value = d["value"]
        v = self.value
        if isinstance(v, dict):
            chk_keys(v, {"values", "counter", "obj", "func", "off"}, ctx + " value")
            if sum(k in v for k in ("values", "counter", "obj", "func")) != 1:
                raise SpecError("%s: a value dict has exactly one of values / counter / obj / func" % ctx)
            if ("obj" in v or "func" in v) and self.kind not in ("ptr", "func"):
                raise SpecError("%s: {obj|func} values go with kind ptr or func" % ctx)
        elif v is None and self.kind not in ("ptr", "func"):
            raise SpecError("%s: null is a pointer value (kind ptr or func)" % ctx)


class Callee:
    def __init__(self, name, d, default_module):
        chk_keys(d, {"module", "host", "args", "ret", "returns", "proto", "at", "effect", "host_defined"}, "callee " + name)
        self.name = name
        self.module = d.get("module", default_module)
        self.host = d.get("host", name)
        self.at = d.get("at")
        self.host_defined = bool(d.get("host_defined", False))
        self.effect = d.get("effect")
        if self.effect not in (None, "memset", "memcpy"):
            raise SpecError("callee %s: effect %r (memset or memcpy)" % (name, self.effect))
        self.args, self.pkts, self.outs, self.outlog, self.vas = [], {}, {}, {}, {}
        self.byval = set()      # "pkt" arguments the HOST prototype takes by value (the EABI passes a struct by pointer)
        for i, k in enumerate(d.get("args", [])):
            if isinstance(k, dict):
                chk_keys(k, {"kind", "fields", "log", "args", "byval"}, "callee %s arg %d" % (name, i))
                if k.get("byval"):
                    if k.get("kind") != "pkt" or not d.get("proto"):
                        raise SpecError("callee %s arg %d: \"byval\" is for a \"pkt\" argument of a callee with a \"proto\" naming the struct type" % (name, i))
                    self.byval.add(i)
                if k.get("kind") == "va" and "args" in k and not set(k) - {"kind", "args"}:
                    if not set(k["args"]) <= VA_KINDS:
                        raise SpecError("callee %s arg %d: a \"va\" argument reads kinds from %s" % (name, i, ", ".join(sorted(VA_KINDS))))
                    self.vas[i] = list(k["args"])
                elif k.get("kind") == "pkt" and k.get("fields") and "log" not in k and "args" not in k:
                    self.pkts[i] = [PktField(f, "callee %s arg %d field" % (name, i)) for f in k["fields"]]
                elif k.get("kind") == "out" and k.get("fields"):
                    self.outs[i] = [OutField(f, "callee %s arg %d field" % (name, i)) for f in k["fields"]]
                    self.outlog[i] = k.get("log", "none")
                    if self.outlog[i] not in ("none", "ptr", "old"):
                        raise SpecError("callee %s arg %d: \"log\" is \"none\" (default), \"ptr\" (the label of the pointer) or \"old\" (the fields before the stores)" % (name, i))
                else:
                    raise SpecError("callee %s arg %d: a struct argument is {\"kind\": \"pkt\", \"fields\": [{\"off\", \"kind\"}, ...]}; a pointer the callee stores "
                                    "through is {\"kind\": \"out\", \"fields\": [{\"off\", \"kind\", \"value\"}, ...], \"log\": \"none\"|\"ptr\"|\"old\"}; a va_list "
                                    "is {\"kind\": \"va\", \"args\": [\"s32\", \"f64\", ...]}" % (name, i))
                k = k["kind"]
            if k not in ARG_KINDS or (k == "pkt" and i not in self.pkts) or (k == "out" and i not in self.outs) or (k == "va" and i not in self.vas):
                raise SpecError("callee %s: arg kind %r (one of %s; \"pkt\" / \"out\" only as a dict with \"fields\")" % (name, k, ", ".join(sorted(ARG_KINDS))))
            self.args.append(k)
        if "fmt" in self.args and (self.args.count("fmt") != 1 or not str(d.get("proto", "")).rstrip(" ;)").endswith("...")):
            raise SpecError("callee %s: \"fmt\" is the one printf format argument of a variadic callee: give a \"proto\" ending in ...)" % name)
        self.ret = d.get("ret", "void")
        if self.ret != "void" and self.ret not in INT_KINDS and self.ret not in FLT_KINDS and self.ret != "ptr":
            raise SpecError("callee %s: ret kind %r" % (name, self.ret))
        self.returns = d.get("returns")
        self.proto = d.get("proto")
        if self.effect:
            if len(self.args) < 3 or self.ret not in ("void", "ptr"):
                raise SpecError("callee %s: effect %s needs three arguments (dst, value|src, size) and ret void or ptr (it returns dst)" % (name, self.effect))
        elif self.ret != "void" and self.returns is None:
            raise SpecError("callee %s: ret %s needs \"returns\"" % (name, self.ret))
        if isinstance(self.returns, dict):
            chk_keys(self.returns, {"values", "counter", "alloc", "obj", "func", "off"}, "callee %s returns" % name)
            if ("obj" in self.returns or "func" in self.returns) and self.ret != "ptr":
                raise SpecError("callee %s: returns {obj|func} needs ret \"ptr\"" % name)
        self.addr = None
        self.nfixed = None
        if self.proto:
            self.fixed_names, self.variadic = parse_proto(self.proto, (self.host, name))
            self.nfixed = len(self.fixed_names)
            if not self.variadic and len(self.args) != self.nfixed:
                raise SpecError("callee %s: proto has %d parameters, args lists %d" % (name, self.nfixed, len(self.args)))
            if self.variadic and len(self.args) < self.nfixed:
                raise SpecError("callee %s: variadic proto with %d fixed parameters, args lists %d" % (name, self.nfixed, len(self.args)))

    def flat_kinds(self):
        """Kinds of the logged values after the name: one per argument, none for "ign" (and for an "out" unless it logs "ptr"), one per field of a "pkt" (NULL logs one "NULL")."""
        out = []
        for i, k in enumerate(self.args):
            if k == "pkt":
                out.extend(f.kind for f in self.pkts[i])
            elif k == "va":
                out.extend(self.vas[i])
            elif k == "out":
                if self.outlog[i] == "ptr":
                    out.append("ptr")
                elif self.outlog[i] == "old":
                    out.extend(f.kind for f in self.outs[i])
            elif k != "ign":
                out.append("str" if k == "fmt" else k)
        return out


def parse_proto(proto, names):
    """Fixed parameter names of a C prototype that names the callee's HOST function (or, for older specs, its retail name)."""
    names = (names,) if isinstance(names, str) else names
    m = None
    for nm in names:
        m = re.match(r"^\s*(.*?)\b%s\s*\((.*)\)\s*$" % re.escape(nm), proto, re.S)
        if m:
            break
    if not m:
        raise SpecError("callee %s: proto must be a C prototype naming the host function with named parameters (%r)" % (names[0], proto))
    inner = m.group(2).strip()
    if inner in ("", "void"):
        return [], False
    callee, names, variadic = names[-1], [], False
    depth, cur = 0, ""
    parts = []
    for ch in inner:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    for p in parts:
        p = p.strip()
        if p == "...":
            variadic = True
            continue
        name = param_name(p)
        if name is None:
            raise SpecError("callee %s: proto parameter %r has no name" % (callee, p))
        names.append(name)
    return names, variadic


TYPE_WORDS = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "_Bool", "bool"}
QUALIFIERS = {"const", "volatile", "restrict", "__restrict", "register"}


def param_name(p):
    """The name a C parameter declaration gives, or None: a type written in several words (`unsigned int`, `struct Foo *`,
    `const u8 *`) is not a name."""
    m = re.search(r"\(\s*(?:\*\s*(?:(?:const|volatile)\s+)*)+(\w*)\s*(?:\[[^\]]*\]\s*)*\)", p)    # (*cb)(...), (*rows)[4]
    if m:
        return m.group(1) or None
    ids = [w for w in re.findall(r"[A-Za-z_]\w*", re.sub(r"\[.*?\]", "", p)) if w not in QUALIFIERS]
    typed = False
    for i, w in enumerate(ids):
        if w in ("struct", "union", "enum"):
            del ids[i:i + 2]        # the keyword and its tag are the type
            typed = True
            break
    if not ids or ids[-1] in TYPE_WORDS or (len(ids) < 2 and not typed):
        return None
    return ids[-1]


class Spec:
    def __init__(self, d, function, module):
        chk_keys(d, TOP_KEYS, "spec")
        fd = d.get("function", {})
        chk_keys(fd, {"host", "args", "ret", "variadic"}, "spec.function")
        self.host_fn = fd.get("host", function)
        self.variadic = bool(fd.get("variadic", False))
        self.args = fd.get("args", [])
        for a in self.args:
            chk_keys(a, {"kind", "value"}, "function arg")
            if a.get("kind") not in ARG_KINDS - {"str", "func", "ign", "pkt", "fmt"}:
                raise SpecError("function arg kind %r: s8..u32, f32, f64 or ptr" % a.get("kind"))
        self.ret = fd.get("ret", "void")
        if self.ret != "void" and self.ret not in INT_KINDS and self.ret not in FLT_KINDS and self.ret != "ptr":
            raise SpecError("function ret kind %r" % self.ret)
        self.inputs = d.get("inputs", {})
        self.cases = d.get("cases", [])
        self.objects = {k: Obj(k, v, module) for k, v in d.get("objects", {}).items()}
        self.seeds = d.get("seeds", [])
        for s in self.seeds:
            chk_keys(s, {"object", "field", "value"}, "seed")
            o = self.objects.get(s.get("object"))
            if o is None or s.get("field") not in o.fields:
                raise SpecError("seed %r: unknown object/field" % s)
            if o.fields[s["field"]].kind in ("bytes", "cstr"):
                raise SpecError("seed %r: bytes/cstr fields cannot be seeded" % s)
        self.compare = d.get("compare")
        if self.compare is None:
            self.compare = [k for k, o in self.objects.items() if o.fields]
        for c in self.compare:
            if c not in self.objects:
                raise SpecError("compare: unknown object %r" % c)
        self.callees = {k: Callee(k, v, module) for k, v in d.get("callees", {}).items()}
        self.funcs = {}
        for k, v in d.get("funcs", {}).items():
            chk_keys(v, {"host", "retail", "module"}, "func " + k)
            self.funcs[k] = {"host": v.get("host", k), "retail": v.get("retail", k), "module": v.get("module", module), "addr": None}
        self.normalize = d.get("normalize", [])
        for n in self.normalize:
            chk_keys(n, {"side", "pattern", "replace"}, "normalize")
        self.ignore_writes = set(d.get("ignore_writes", []))
        self.unregistered = d.get("unregistered", "error")
        if self.unregistered not in ("error", "ok"):
            raise SpecError("unregistered: \"error\" or \"ok\"")
        self.unreg_cases = 0
        self.includes = d.get("includes", [])
        self.prelude = d.get("host_prelude", "")
        self.fifo = bool(d.get("fifo", False))
        self.tol = float(d.get("float_tol", 0))
        self.max_steps = int(d.get("max_steps", 2000000))
        for a in self.args:
            if a["kind"] == "ptr" and isinstance(a.get("value"), dict):
                if a["value"].get("obj") not in self.objects:
                    raise SpecError("function arg: unknown object %r" % a["value"].get("obj"))

    def case_vars(self):
        names = set(self.inputs)
        for c in self.cases:
            names |= set(c)
        return sorted(names)

    def gen_cases(self, sample, max_cases):
        axes = {}
        for k, v in self.inputs.items():
            if isinstance(v, list):
                axes[k] = [num(x) for x in v]
            elif isinstance(v, dict) and "range" in v:
                lo, hi = num(v["range"][0]), num(v["range"][1])
                st = num(v["range"][2]) if len(v["range"]) > 2 else 1
                axes[k] = list(range(lo, hi + 1, st))
            elif isinstance(v, dict) and "random" in v:
                r = random.Random(v.get("seed", 1))
                lo, hi = num(v["min"]), num(v["max"])
                axes[k] = [(r.uniform(lo, hi) if v.get("float") else r.randint(lo, hi)) for _ in range(int(v["random"]))]
            else:
                raise SpecError("input %s: a list, {\"range\":..} or {\"random\":..}" % k)
        out = []
        if axes:
            keys = sorted(axes)
            total = 1
            for k in keys:
                total *= len(axes[k])
            if total > max_cases and not sample:
                raise SpecError("%d cases from the product of inputs (--max-cases %d): shrink the lists or pass --sample N" % (total, max_cases))
            for combo in itertools.product(*[axes[k] for k in keys]):
                out.append(dict(zip(keys, combo)))
        for c in self.cases:
            out.append({k: num(v) for k, v in c.items()})
        if not out:
            out = [{}]
        if sample and len(out) > sample:
            out = random.Random(1).sample(out, sample)
        names = self.case_vars()
        for c in out:
            for n in names:
                c.setdefault(n, 0)
        return out



def mask_c(text):
    """`text` with comments, string / character literals and preprocessor directive lines blanked (same length, newlines kept)."""
    out = list(text)
    i, n, bol = 0, len(text), True
    while i < n:
        c = text[i]
        if c == "\n":
            bol = True
            i += 1
            continue
        if c in " \t" and bol:
            i += 1
            continue
        if bol and c == "#":      # a directive, with its backslash continuations
            while i < n and not (text[i] == "\n" and text[i - 1] != "\\"):
                if text[i] != "\n":
                    out[i] = " "
                i += 1
            continue
        bol = False
        if text.startswith("//", i):
            while i < n and text[i] != "\n":
                out[i] = " "
                i += 1
        elif text.startswith("/*", i):
            e = text.find("*/", i + 2)
            e = n if e < 0 else e + 2
            for k in range(i, e):
                if text[k] != "\n":
                    out[k] = " "
            i = e
        elif c in "\"'":
            k = i + 1
            while k < n and text[k] != c and text[k] != "\n":
                k += 2 if text[k] == "\\" else 1
            for j in range(i, min(k + 1, n)):
                out[j] = " "
            i = k + 1
        else:
            i += 1
    return "".join(out)


def definition_spans(text, name):
    """[(start, end)] of the identifier `name` where it DEFINES a function in `text`: `name ( ... ) {` outside comments, strings and directives
    (a prototype ends with `;`, a call is followed by anything else). The parameter list may hold nested parentheses."""
    m = mask_c(text)
    spans = []
    for mm in re.finditer(r"(?<![\w$])%s(?![\w$])" % re.escape(name), m):
        j = mm.end()
        while j < len(m) and m[j].isspace():
            j += 1
        if j >= len(m) or m[j] != "(":
            continue
        depth = 0
        while j < len(m):
            depth += (m[j] == "(") - (m[j] == ")")
            j += 1
            if depth == 0:
                break
        while j < len(m) and m[j].isspace():
            j += 1
        if j < len(m) and m[j] == "{":
            spans.append((mm.start(), mm.end()))
    return spans


def rename_definitions(text, names, protos=None):
    """The host TU with the definition of every callee in `names` renamed `ac_def_<name>` (calls and prototypes keep the name, so the harness
    stub with that name is what the TU's own functions call) and {name: number of definitions renamed}. A TU whose helper is defined above its
    caller with no prototype of its own (the usual static helper) would have nothing to call once the definition is renamed: the callee's
    spec "proto" is declared before the definition (at the start of its statement: after the previous `;` or `}`)."""
    counts = {}
    for nm in names:
        spans = definition_spans(text, nm)
        counts[nm] = len(spans)
        proto = ((protos or {}).get(nm) or "").strip().rstrip(";")
        for s, e in reversed(spans):
            if proto:
                m = mask_c(text)
                at = max(m.rfind(";", 0, s), m.rfind("}", 0, s)) + 1
                text, s, e = text[:at] + "\n" + proto + ";\n" + text[at:], s + len(proto) + 3, e + len(proto) + 3
            text = text[:s] + "ac_def_" + text[s:e] + text[e:]
    return text, counts


# ---------------------------------------------------------------------------------------------------------------------------------
# resolution of names against the retail data
# ---------------------------------------------------------------------------------------------------------------------------------
REF = re.compile(r"([A-Za-z_][\w$]*)(?:\+0x([0-9A-Fa-f]+))?@(?:ha|l|h)\b|^b[a-z.+-]*\s+([A-Za-z_][\w$]*)(?:\+0x([0-9A-Fa-f]+))?\s*$")


BRANCH = re.compile(r"^bl?\s+([A-Za-z_][\w$]*)\s*$")


def plain_branch_target(info, off, txt):
    """(name, text offset or DOL address) of a `b` / `bl` NAME of the function's asm that leaves the function, read from the instruction
    itself: a branch inside one module has no relocation record. None for anything else."""
    m = BRANCH.match(txt)
    if not m:
        return None
    w = info["words"][(off - info["start"]) // 4]
    if w >> 26 != 18 or (w >> 1) & 1:
        return None
    disp = w & 0x03FFFFFC
    if disp & 0x02000000:
        disp -= 0x04000000
    tgt = off + disp
    if info["start"] <= tgt < info["start"] + info["size"]:
        return None
    return m.group(1), tgt


class Names(dict):
    """reloc_names result; `plain` = the names whose target came from the branch instruction, not from a relocation record."""
    def __init__(self):
        super().__init__()
        self.plain = set()


def reloc_names(info, mod):
    """{operand name in the asm: set of fake target addresses}: the join of the asm operands with the relocation records of the function,
    and, for a `bl` / `b` that has no record (a call inside the module, every call of a DOL function), the target the branch itself encodes."""
    out = Names()
    base = 0 if info["module"] == "main" else R.base_of(mod.id, 1)
    for off, (txt, _) in info.get("asm", {}).items():
        rb, rh = mod.text_relocs.get(off), mod.text_relocs.get(off + 2)
        r = rb if (rb is not None and rb.type in (10, 11)) else rh
        if r is None:
            pb = plain_branch_target(info, off, txt) if rb is None else None
            if pb:
                out.setdefault(pb[0], set()).add((base + pb[1]) & P.M32)
                out.plain.add(pb[0])
            continue
        m = REF.search(txt)
        if not m:
            continue
        name = m.group(1) or m.group(3)
        add = int(m.group(2) or m.group(4) or "0", 16)
        out.setdefault(name, set()).add((mod.target(r) - add) & P.M32)
    return out


def resolve_symbol(retail, module, name, at, rnames, ctx):
    """address of a symbol: symbols.txt, else the function's own relocations, else an explicit "at"; a conflict is an error."""
    got = None
    via = []
    if at:
        mm = re.match(r"^(\w+):(?:\.(\w+):)?0x([0-9A-Fa-f]+)$", at)
        if not mm:
            raise SpecError("%s: \"at\" is module:.section:0xOFFSET (or main:0xADDRESS)" % ctx)
        if mm.group(1) == "main":
            got = int(mm.group(3), 16)
        else:
            got = R.base_of(retail.ids_of(mm.group(1)), R.SEC_NAMES["." + mm.group(2)]) + int(mm.group(3), 16)
        via.append("at")
    r = retail.resolve(module, name)
    sz = None
    if r is not None:
        a, sz = r
        if got is not None and got != a:
            raise SpecError("%s: \"at\" gives %#x but symbols.txt places %s at %#x" % (ctx, got, name, a))
        got = a
        via.append("symbols.txt")
    rel = rnames.get(name)
    if rel:
        if len(rel) > 1:
            raise SpecError("%s: the asm uses %s for %d different relocation targets (%s)" % (ctx, name, len(rel), ", ".join("%#x" % x for x in sorted(rel))))
        t = next(iter(rel))
        if got is not None and got != t:
            raise SpecError("%s: STALE NAME: symbols.txt/at place %s at %s, but the function's relocations refer to %s through that name" %
                            (ctx, name, retail.name_at(got), retail.name_at(t)))
        got = t
        via.append("branch" if name in getattr(rnames, "plain", ()) else "relocation")
    if got is None:
        got = retail.listing_addr(module, name)     # a PAL name that only the asm listing carries
        if got is not None:
            via.append("asm listing")
    if got is None:
        raise SpecError("%s: %r is not in config/%s/%s/symbols.txt, the function's asm does not refer to it and no asm listing of the module "
                        "defines it: give \"retail\": the symbol name or \"at\": \"module:.section:0xOFFSET\"" % (ctx, name, retail.version, module))
    return got, sz, "+".join(via)


# ---------------------------------------------------------------------------------------------------------------------------------
# the retail side
# ---------------------------------------------------------------------------------------------------------------------------------
def fmt_val(v):
    if isinstance(v, float):
        if v != v:
            return "nan"
        s = "%.9g" % v      # 9 digits are exact for a single; a double that does not survive them prints with 17 (the lines are compared as text)
        return s if float(s) == v else "%.17g" % v
    if isinstance(v, str):
        return json.dumps(v)
    if v is None:
        return "NULL"
    return str(v)


def fmt_event(ev):
    return "%s(%s)" % (ev[0], ", ".join(fmt_val(a) for a in ev[1:]))


GX_PIPE = 0xCC008000     # the write-gather pipe (GX_FIFO_BASE): a port, not memory


class PipeMem(P.Mem):
    """Mem of one run of a "fifo" spec: a store to the GX pipe is an event of the call log, not a memory write."""

    def __init__(self, retail, events):
        P.Mem.__init__(self, retail)
        self.events = events

    def wr(self, a, n, v):
        if a == GX_PIPE:
            self.events.append(["gx_w%d" % (8 * n), v & ((1 << (8 * n)) - 1)])
        else:
            P.Mem.wr(self, a, n, v)


class RetailSide:
    def __init__(self, retail, spec, info, mod, fn_start):
        self.retail, self.spec, self.info, self.mod = retail, spec, info, mod
        self.start = fn_start
        self.code = P.decode(info["words"], fn_start, info["start"], mod.text_relocs, mod.target, info.get("asm"))
        self.cb = P.Callbacks(self._stubs(), fn_start, fn_start + 4 * len(info["words"]))
        self.asm_by_pc = {fn_start + (o - info["start"]): t for o, (t, _) in info.get("asm", {}).items()}
        self.spec_ranges = [(o.addr, o.addr + o.size) for o in spec.objects.values() if o.alloc is None]
        self.sda = retail.sda_bases() if info["module"] == "main" else None   # a REL addresses its data through relocations, not r2 / r13
        self.trace = False

    def printf(self, st, fmt, gi, fi, so):
        """The text a "fmt" callee formats: the conversions of `fmt` read from the registers / stack that follow the fixed arguments."""
        def word():
            nonlocal gi, so
            if gi < 3 + GPR_ARGS:
                v = st.r[gi]
                gi += 1
            else:
                v = st.mem.rd((st.r[1] + so) & P.M32, 4)
                so += 4
            return v

        def double():
            nonlocal fi, so
            if fi <= FPR_ARGS:
                v = P.b2f(st.f[fi])
                fi += 1
            else:
                so = (so + 7) & ~7
                v = P.b2f(st.mem.rd((st.r[1] + so) & P.M32, 8))
                so += 8
            return v

        def one(m):
            flags, width, prec, length, conv = m.groups()
            if conv == "%":
                return "%"
            if length == "ll":
                raise SpecError("fmt: %ll conversions are not modelled")
            args = []
            if width == "*":
                args.append(wrap("s32", word()))
            if conv in "fFeEgG":
                args.append(double())
            elif conv == "s":
                p = word()
                args.append("(null)" if p == 0 else st.mem.cstr(p).decode("latin1"))
            elif conv == "c":
                args.append(chr(word() & 0xFF))
            elif conv in "di":
                args.append(wrap({"h": "s16", "hh": "s8"}.get(length, "s32"), word()))
                conv = "d"
            else:
                args.append(wrap({"h": "u16", "hh": "u8"}.get(length, "u32"), word()))
                conv = "d" if conv == "u" else conv
            return ("%" + flags + (width or "") + (prec or "") + conv) % tuple(args)

        return FMT_CONV.sub(one, fmt)

    # -- stubs
    def _stubs(self):
        out = {}
        for c in self.spec.callees.values():
            out[c.addr] = self._make_stub(c)
        return out

    def _make_stub(self, c):
        def stub(st):
            run = self.run
            vals, gi, fi, so = [], 3, 1, 8
            byarg = []      # the value of each ARGUMENT (a "pkt" logs several values, "ign" none): "alloc" names an argument
            n = run["calls"].get(c.name, 0)
            fmt_at = None
            for ai, k in enumerate(c.args):
                if k in FLT_KINDS:
                    vararg = c.nfixed is not None and ai >= c.nfixed      # a variadic double is promoted: f32 is read as a double
                    if fi <= FPR_ARGS:
                        x = P.b2f(st.f[fi])
                        fi += 1
                    elif k == "f64" or vararg:
                        so = (so + 7) & ~7
                        x = P.b2f(st.mem.rd((st.r[1] + so) & P.M32, 8))
                        so += 8
                    else:
                        x = struct.unpack(">f", st.mem.rd((st.r[1] + so) & P.M32, 4).to_bytes(4, "big"))[0]
                        so += 4
                    vals.append(P.to_single(x) if k == "f32" else x)
                    byarg.append(vals[-1])
                else:
                    if gi < 3 + GPR_ARGS:
                        raw = st.r[gi]
                        gi += 1
                    else:
                        raw = st.mem.rd((st.r[1] + so) & P.M32, 4)      # the caller's parameter area starts at 8(r1)
                        so += 4
                    if k == "ign":
                        byarg.append(raw)
                    elif k == "pkt":
                        vals.extend(self.pktvals(st.mem, raw, c.pkts[ai]))
                        byarg.append(raw)
                    elif k == "va":
                        vals.extend(self.va_values(st.mem, raw, c.vas[ai]))
                        byarg.append(raw)
                    elif k == "out":
                        if c.outlog[ai] == "ptr":
                            vals.append(self.plabel(raw))
                        elif c.outlog[ai] == "old":
                            vals.extend(["NULL"] if raw == 0 else [self.rd_kind(st.mem, f.kind, (raw + f.off) & P.M32) for f in c.outs[ai]])
                        byarg.append(raw)
                    elif k in INT_KINDS:
                        vals.append(wrap(k, raw))
                        byarg.append(vals[-1])
                    elif k == "str":
                        vals.append(None if raw == 0 else st.mem.cstr(raw).decode("latin1"))
                        byarg.append(raw)
                    elif k == "fmt":
                        fmt_at = len(vals)
                        vals.append(None if raw == 0 else st.mem.cstr(raw).decode("latin1"))
                        byarg.append(raw)
                    else:
                        vals.append(self.plabel(raw))
                        byarg.append(raw)
            if fmt_at is not None and vals[fmt_at] is not None:
                vals[fmt_at] = self.printf(st, vals[fmt_at], gi, fi, so)
            run["events"].append([c.name] + vals)
            run["calls"][c.name] = n + 1
            for ai, fl in c.outs.items():       # the callee's stores through its pointer arguments (a NULL pointer: none)
                if byarg[ai]:
                    for f in fl:
                        self.wr_kind(st.mem, f.kind, (byarg[ai] + f.off) & P.M32, self.out_value(f, n))
            if c.effect:
                dst, v, size = st.r[3], st.r[4], st.r[5]
                if size > 1 << 20:
                    raise P.EmuError("callee %s: %s of %d bytes" % (c.name, c.effect, size))
                if c.effect == "memset":
                    for i in range(size):
                        st.mem.wr((dst + i) & P.M32, 1, v & 0xFF)
                else:
                    data = st.mem.bytes_at(v, size)
                    for i in range(size):
                        st.mem.wr((dst + i) & P.M32, 1, data[i])
                return None if c.ret == "void" else ("i", dst)
            if c.ret == "void":
                return None
            r = c.returns
            if isinstance(r, dict) and "alloc" in r:
                size = byarg[r["alloc"]["size_arg"]]
                a = (run["heap"] + 31) & ~31
                run["heap"] = a + max(size, 1)
                run["blocks"].append((a, size))
                return ("i", a)
            if isinstance(r, dict) and ("obj" in r or "func" in r):
                return ("i", self.value_of(r, run["case"]) & P.M32)
            if isinstance(r, dict) and "values" in r:
                v = num(r["values"][n % len(r["values"])])
            elif isinstance(r, dict) and "counter" in r:
                v = num(r["counter"][0]) + num(r["counter"][1]) * n
            elif isinstance(r, str) and r.startswith("$"):
                v = run["case"][r[1:]]
            else:
                v = num(r)
            if c.ret in FLT_KINDS:
                return ("f", P.to_single(float(v)) if c.ret == "f32" else float(v))
            if c.ret == "ptr":
                return ("i", int(v))
            return ("i", wrap(c.ret, v) & P.M32)
        return stub

    def pktvals(self, mem, a, fields):
        """Values of the fields of the struct at `a` (a "pkt" argument), in order; a NULL pointer is the single value "NULL"."""
        if a == 0:
            return ["NULL"]
        return [self.rd_kind(mem, f.kind, (a + f.off) & P.M32) for f in fields]

    def va_values(self, mem, a, kinds):
        """The values a callee reads from the EABI va_list at `a` ({u8 gpr, u8 fpr, pad, overflow area, register save area}: 8 GPR words
        then 8 FPR doubles): integers and pointers one word, doubles from the FPR slots then the 8-aligned overflow area."""
        gpr, fpr, ovf, rsa = mem.rd(a, 1), mem.rd(a + 1, 1), mem.rd(a + 4, 4), mem.rd(a + 8, 4)
        out = []
        for k in kinds:
            if k in FLT_KINDS:
                if fpr < FPR_ARGS:
                    ea = rsa + 4 * GPR_ARGS + 8 * fpr
                    fpr += 1
                else:
                    ovf = (ovf + 7) & ~7
                    ea = ovf
                    ovf += 8
                x = P.b2f(mem.rd(ea & P.M32, 8))
                out.append(P.to_single(x) if k == "f32" else x)
                continue
            if gpr < GPR_ARGS:
                ea = rsa + 4 * gpr
                gpr += 1
            else:
                ea = ovf
                ovf += 4
            raw = mem.rd(ea & P.M32, 4)
            out.append(wrap(k, raw) if k in INT_KINDS else None if k == "str" and raw == 0 else mem.cstr(raw).decode("latin1") if k == "str" else self.plabel(raw))
        return out

    def out_value(self, f, n):
        """The value an "out" field stores at the n-th call (0-based): the number, a case variable, the n-th of a list, a counter, an address."""
        v = f.value
        if isinstance(v, str) and v.startswith("$"):
            return self.run["case"][v[1:]]
        if isinstance(v, dict) and "values" in v:
            return num(v["values"][n % len(v["values"])])
        if isinstance(v, dict) and "counter" in v:
            return num(v["counter"][0]) + num(v["counter"][1]) * n
        return self.value_of(v, self.run["case"])

    # -- pointer labels (the C harness implements the same rules)
    def plabel(self, a):
        if a == 0:
            return "NULL"
        for k, f in self.spec.funcs.items():
            if f["addr"] == a:
                return k
        for o in self.spec.objects.values():
            if o.alloc is None and o.addr <= a < o.addr + o.size:
                return self._lab(o.label, a - o.addr, o.stride["retail"] if o.stride else 0)
        for i, (b, n) in enumerate(self.run["blocks"]):
            if b <= a < b + max(n, 1):
                return self._lab("block%d" % (i + 1), a - b, 0)
        return "<unregistered>"

    @staticmethod
    def _lab(name, off, stride):
        if stride:
            s = "%s[%d]" % (name, off // stride)
            return s + ("+%#x" % (off % stride) if off % stride else "")
        return name + ("+%#x" % off if off else "")

    # -- typed memory
    def rd_kind(self, mem, kind, addr, length=None):
        if kind in INT_KINDS:
            n, sg, _ = INT_KINDS[kind]
            return wrap(kind, mem.rd(addr, n))
        if kind == "f32":
            return P.to_single(struct.unpack(">f", mem.rd(addr, 4).to_bytes(4, "big"))[0])
        if kind == "f64":
            return P.b2f(mem.rd(addr, 8))
        if kind in ("ptr", "func"):
            return self.plabel(mem.rd(addr, 4))
        if kind == "bytes":
            return mem.bytes_at(addr, length).hex()
        if kind == "cstr":
            b = mem.bytes_at(addr, length)
            return b.split(b"\0", 1)[0].hex()
        raise AssertionError(kind)

    def wr_kind(self, mem, kind, addr, v):
        if kind in INT_KINDS:
            mem.wr(addr, INT_KINDS[kind][0], int(v) & ((1 << (8 * INT_KINDS[kind][0])) - 1))
        elif kind == "f32":
            mem.wr(addr, 4, struct.unpack(">I", struct.pack(">f", P.to_single(float(v))))[0])
        elif kind == "f64":
            mem.wr(addr, 8, P.f2b(float(v)))
        else:
            mem.wr(addr, 4, int(v) & P.M32)

    def value_of(self, spec_value, case):
        if isinstance(spec_value, str) and spec_value.startswith("$"):
            return case[spec_value[1:]]
        if isinstance(spec_value, dict):
            if "func" in spec_value:
                return self.spec.funcs[spec_value["func"]]["addr"]
            o = self.spec.objects[spec_value["obj"]]
            return o.addr + num(spec_value.get("off", 0))
        if spec_value is None:
            return 0
        return num(spec_value)

    def obj_base(self, o):
        if o.alloc is None:
            return o.addr
        bl = self.run["blocks"]
        return bl[o.alloc - 1][0] if len(bl) >= o.alloc else None

    def snapshot(self, mem, labels):
        out = {}
        for lab in labels:
            o = self.spec.objects[lab]
            b = self.obj_base(o)
            if b is None:
                out[lab] = None
                continue
            out[lab] = {f.name: self.rd_kind(mem, f.kind, b + f.off, f.len) for f in o.fields.values()}
        return out

    def initial(self):
        mem = P.Mem(self.retail)
        self.run = {"blocks": [], "events": [], "calls": {}, "heap": R.HEAP_BASE, "case": {}}
        return self.snapshot(mem, [k for k, o in self.spec.objects.items() if o.check_initial])

    # -- one case
    def run_case(self, case, trace=None):
        self.run = run = {"blocks": [], "events": [], "calls": {}, "heap": R.HEAP_BASE, "case": case}
        mem = PipeMem(self.retail, run["events"]) if self.spec.fifo else P.Mem(self.retail)
        st = P.State(mem)
        st.r[1] = R.STACK_TOP - 0x200
        if self.sda:
            st.r[2], st.r[13] = self.sda
        mem.wr(st.r[1], 4, 0)
        st.trace = trace
        for s in self.spec.seeds:
            o = self.spec.objects[s["object"]]
            f = o.fields[s["field"]]
            self.wr_kind(mem, f.kind, self.obj_base(o) + f.off, self.value_of(s["value"], case))
        gi, fi, so = 3, 1, 8
        for a in self.spec.args:
            v = self.value_of(a.get("value"), case)
            k = a["kind"]
            if k in FLT_KINDS:
                if fi <= FPR_ARGS:
                    st.f[fi] = P.f2b(P.to_single(float(v)) if k == "f32" else float(v))
                    fi += 1
                elif k == "f64" or self.spec.variadic:        # parameter area of the caller: 8(r1) up, doubles 8-aligned
                    so = (so + 7) & ~7
                    mem.wr(st.r[1] + so, 8, P.f2b(float(v)))
                    so += 8
                else:
                    self.wr_kind(mem, "f32", st.r[1] + so, v)
                    so += 4
            else:
                x = (wrap(k, v) if k in INT_KINDS else int(v)) & P.M32
                if gi < 3 + GPR_ARGS:
                    st.r[gi] = x
                    gi += 1
                else:
                    mem.wr(st.r[1] + so, 4, x)
                    so += 4
        if self.spec.variadic:       # a variadic callee's prologue saves f1..f8 only when the caller set CR1.EQ (an FPR argument is passed)
            st.cr = (st.cr & ~(1 << 25) & P.M32) | ((1 << 25) if fi > 1 else 0)
        P.run(st, self.code, self.start, self.cb, self.spec.max_steps)
        ret = None
        k = self.spec.ret
        if k in FLT_KINDS:
            ret = P.b2f(st.f[1])
            ret = P.to_single(ret) if k == "f32" else ret
        elif k in INT_KINDS:
            ret = wrap(k, st.r[3])
        elif k == "ptr":
            ret = self.plabel(st.r[3])
        objs = self.snapshot(mem, self.spec.compare)
        extra = self._extra_writes(mem)
        return {"ev": run["events"], "ret": ret, "o": objs, "extra": extra, "steps": st.steps}

    def _extra_writes(self, mem):
        """{symbol (module section): [lowest offset, highest offset, bytes]} written outside the stack, spec objects and blocks."""
        out = {}
        for a in mem.ov:
            if R.STACK_BASE <= a < R.STACK_TOP:
                continue
            if any(b <= a < b + max(n, 1) for b, n in self.run["blocks"]):
                continue
            if any(lo <= a < hi for lo, hi in self.spec_ranges):
                continue
            r = self.retail.sym_of(a)
            sym, delta, where = r if r else ("?%#x" % (a & ~0xFF), a & 0xFF, "")
            if sym in self.spec.ignore_writes:
                continue
            e = out.setdefault("%s (%s)" % (sym, where) if where else sym, [delta, delta, 0])
            e[0], e[1], e[2] = min(e[0], delta), max(e[1], delta), e[2] + 1
        return out


# ---------------------------------------------------------------------------------------------------------------------------------
# the host side
# ---------------------------------------------------------------------------------------------------------------------------------
LIBC = r'''
extern int ac_printf(const char *, ...) __asm__("printf");
extern int ac_vsnprintf(char *, unsigned long, const char *, __builtin_va_list) __asm__("vsnprintf");
extern void *ac_calloc(unsigned long, unsigned long) __asm__("calloc");
extern double ac_strtod(const char *, char **) __asm__("strtod");
extern void *ac_fopen(const char *, const char *) __asm__("fopen");
extern char *ac_fgets(char *, int, void *) __asm__("fgets");
/* byte loops through volatile pointers, not libc: a spec callee may be named memset / memcpy and then IS the stub in this program */
static void ac_fill(void *d, int v, unsigned long n) { volatile unsigned char *p = (volatile unsigned char *)d; while (n--) *p++ = (unsigned char)v; }
static void ac_copy(void *d, const void *s, unsigned long n) {
    if (!(((unsigned long)d | (unsigned long)s) & 7)) {
        volatile unsigned long *w = (volatile unsigned long *)d; const volatile unsigned long *r = (const volatile unsigned long *)s;
        for (; n >= 8; n -= 8) *w++ = *r++;
        d = (void *)w; s = (const void *)r;
    }
    { volatile unsigned char *p = (volatile unsigned char *)d; const volatile unsigned char *q = (const volatile unsigned char *)s; while (n--) *p++ = *q++; }
}
static char ac_ob[1 << 20];
static unsigned long ac_on;
static void ac_ap(const char *fmt, ...) {
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    ac_on += ac_vsnprintf(ac_ob + ac_on, sizeof ac_ob - ac_on, fmt, ap);
    __builtin_va_end(ap);
}
static void ac_js(const unsigned char *s) {
    ac_ap("\"");
    for (; *s; s++) {
        if (*s >= 0x20 && *s < 0x7F && *s != '"' && *s != '\\') ac_ap("%c", *s); else ac_ap("\\u%04x", *s);
    }
    ac_ap("\"");
}
static void ac_hex(const unsigned char *p, unsigned long n) {
    unsigned long i;
    ac_ap("\"");
    for (i = 0; i < n; i++) ac_ap("%02x", p[i]);
    ac_ap("\"");
}
static void ac_flt(double d, int prec) {
    if (d != d) ac_ap("\"nan\""); else if (d - d != 0) ac_ap(d > 0 ? "\"inf\"" : "\"-inf\""); else ac_ap(prec == 9 ? "%.9g" : "%.17g", d);
}
struct ac_reg { const char *label; const void *p; unsigned long size; unsigned long stride; };
struct ac_fn { const char *label; const void *p; };
static const struct ac_reg *ac_objs; static int ac_nobjs;
static const struct ac_fn *ac_fns; static int ac_nfns;
static void *ac_blk[32]; static unsigned long ac_blksz[32]; static int ac_nblk;
static void ac_plabel(const void *p) {
    int i;
    unsigned long a = (unsigned long)p;
    if (!p) { ac_ap("\"NULL\""); return; }
    for (i = 0; i < ac_nfns; i++) if (ac_fns[i].p == p) { ac_ap("\"%s\"", ac_fns[i].label); return; }
    for (i = 0; i < ac_nobjs; i++) {
        unsigned long b = (unsigned long)ac_objs[i].p;
        if (a >= b && a < b + ac_objs[i].size) {
            unsigned long off = a - b, s = ac_objs[i].stride;
            if (s) { ac_ap("\"%s[%lu]", ac_objs[i].label, off / s); if (off % s) ac_ap("+%#lx", off % s); ac_ap("\""); }
            else if (off) ac_ap("\"%s+%#lx\"", ac_objs[i].label, off); else ac_ap("\"%s\"", ac_objs[i].label);
            return;
        }
    }
    for (i = 0; i < ac_nblk; i++) {
        unsigned long b = (unsigned long)ac_blk[i], n = ac_blksz[i] ? ac_blksz[i] : 1;
        if (a >= b && a < b + n) { ac_ap("\"block%d", i + 1); if (a != b) ac_ap("+%#lx", a - b); ac_ap("\""); return; }
    }
    ac_ap("\"<unregistered>\"");
}
static int ac_nev;
static void ac_ev_open(const char *name) { ac_ap(ac_nev++ ? ",[" : "["); ac_js((const unsigned char *)name); }
static void ac_ev_close(void) { ac_ap("]"); }
static void ac_ev_i(long long v) { ac_ap(",%lld", v); }
static void ac_ev_f(double v, int prec) { ac_ap(","); ac_flt(v, prec); }
static void ac_ev_p(const void *p) { ac_ap(","); ac_plabel(p); }
static void ac_ev_s(const char *s) { ac_ap(","); if (!s) ac_ap("null"); else ac_js((const unsigned char *)s); }
static void *ac_alloc(long size, long hmin) {
    unsigned long n = size > hmin ? size : hmin;
    void *p = ac_calloc(1, n < 64 ? 64 : n);
    ac_blk[ac_nblk] = p; ac_blksz[ac_nblk] = size; ac_nblk++;
    return p;
}
static void *ac_blkp(int n) { return ac_nblk >= n ? ac_blk[n - 1] : 0; }
static double ac_V[@NVARS@ + 1];
static void ac_reset(void) { ac_on = 0; ac_ob[0] = 0; }
'''


class HostSide:
    def __init__(self, spec, info_name, vars_, retail_objs):
        self.spec, self.vars, self.fn = spec, vars_, info_name
        self.vidx = {v: i for i, v in enumerate(vars_)}

    # -- C text helpers
    def cval(self, kind, v):
        """C expression of a spec value of an argument/seed kind."""
        if isinstance(v, str) and v.startswith("$"):
            if v[1:] not in self.vidx:
                raise SpecError("unknown input variable %s" % v)
            x = "ac_V[%d]" % self.vidx[v[1:]]
        elif isinstance(v, dict):
            if "func" in v:
                return "(void *)(%s)" % self.spec.funcs[v["func"]]["host"]
            o = self.spec.objects[v["obj"]]
            if o.alloc is not None:
                return "(void *)((char *)ac_blkp(%d) + %d)" % (o.alloc, num(v.get("off", 0)))
            return "(void *)((char *)&(%s) + %d)" % (o.host, num(v.get("off", 0)))
        elif v is None:
            return "((void *)0)" if kind in ("ptr", "func") else "0"
        else:
            v = num(v)
            x = float(v).hex() if isinstance(v, float) else "%dLL" % v
            if isinstance(v, float):
                x = "(double)" + x
        if kind in INT_KINDS:
            return "(%s)(long long)(%s)" % (cint(kind), x) if "ac_V" in x else "(%s)(%s)" % (cint(kind), x)
        if kind == "f32":
            return "(float)(%s)" % x
        if kind == "f64":
            return "(double)(%s)" % x
        return "(void *)(unsigned long)(%s)" % x

    def fexpr(self, f):
        o = f.obj
        base = "(%s)" % (o.host.replace("@", "ac_blkp(%d)" % o.alloc) if o.alloc is not None else o.host)
        if f.host:
            return f.host.replace("$", base)
        if f.kind in ("bytes", "cstr"):
            return "((const unsigned char *)&%s + %d)" % (base, f.off)
        return "%s.%s" % (base, f.name)

    def jfield(self, f):
        e = self.fexpr(f)
        k = f.kind
        out = '    ac_ap("\\"%s\\":");\n' % f.name
        if k in INT_KINDS:
            out += '    ac_ap("%%lld", (long long)(%s)(%s));\n' % (cint(k), e)
        elif k == "f32":
            out += '    ac_flt((double)(float)(%s), 9);\n' % e
        elif k == "f64":
            out += '    ac_flt((double)(%s), 17);\n' % e
        elif k in ("ptr", "func"):
            out += '    ac_plabel((const void *)(%s));\n' % e
        elif k == "bytes":
            out += '    ac_hex((const unsigned char *)(%s), %d);\n' % (e, f.len)
        else:
            out += '    { const unsigned char *ac_s = (const unsigned char *)(%s); unsigned long ac_n = 0; while (ac_n < %d && ac_s[ac_n]) ac_n++; ac_hex(ac_s, ac_n); }\n' % (e, f.len)
        return out

    def jobj(self, o):
        body = "".join(self.jfield(f) + ('    ac_ap(",");\n' if i < len(o.fields) - 1 else "") for i, f in enumerate(o.fields.values()))
        pre = "    if (!ac_blkp(%d)) { ac_ap(\"null\"); } else {\n" % o.alloc if o.alloc is not None else "    {\n"
        return pre + '    ac_ap("{");\n' + body + '    ac_ap("}");\n    }\n'

    def val_c(self, v, kind, cn):
        """C expression of an "out" value at the call whose 1-based counter is `cn`: lists cycle and counters count as on the retail side."""
        if isinstance(v, dict) and "values" in v:
            vals = ", ".join(float(num(x)).hex() if kind in FLT_KINDS else "%dLL" % num(x) for x in v["values"])
            return "({ static const %s ac_t[] = {%s}; ac_t[(%s - 1) %% %d]; })" % ("double" if kind in FLT_KINDS else "long long", vals, cn, len(v["values"]))
        if isinstance(v, dict) and "counter" in v:
            return "(%dLL + %dLL * (%s - 1))" % (num(v["counter"][0]), num(v["counter"][1]), cn)
        return self.cval(kind, v)

    def stub_c(self, c):
        proto = c.proto
        ct = {"void": "void", "ptr": "void *"}
        ct.update({k: cint(k) for k in INT_KINDS})
        ct.update({k: v[1] for k, v in FLT_KINDS.items()})
        ptype = {k: cint(k) for k in INT_KINDS}
        ptype.update({k: v[1] for k, v in FLT_KINDS.items()})
        ptype.update({"ptr": "void *", "func": "void *", "str": "const char *", "pkt": "const void *", "out": "void *", "va": "__builtin_va_list", "ign": "long"})
        pre = ""
        for ai, fl in c.pkts.items():
            pre += self.pkt_c(c, ai, fl)
        for ai, fl in c.outs.items():
            if c.outlog[ai] == "old":
                pre += self.pkt_c(c, ai, fl)
        for ai, ks in c.vas.items():
            pre += self.va_c(c, ai, ks)
        if proto:
            head = proto.strip()
            names = list(c.fixed_names)
            variadic = c.variadic
            if c.host != c.name:
                head = re.sub(r"\b%s\b" % re.escape(c.name), c.host, head)
        else:
            names = ["a%d" % i for i in range(len(c.args))]
            head = "%s %s(%s)" % (ct[c.ret], c.host, ", ".join("%s %s" % (ptype[k], n) for k, n in zip(c.args, names)) or "void")
            variadic = False
        body = '    ac_ev_open("%s");\n' % c.name
        outs = []
        if variadic:
            body = "    __builtin_va_list ac_ap_;\n" + body
        for i, k in enumerate(c.args):
            if i < len(names):
                n = names[i]
            else:
                n = "ac_x%d" % i
                t = {"f32": "double", "f64": "double", "ptr": "void *", "func": "void *", "str": "const char *", "pkt": "void *", "out": "void *", "va": "__builtin_va_list", "ign": "long"}.get(k, "int")
                if i == len(names):
                    body += "    __builtin_va_start(ac_ap_, %s);\n" % names[-1]
                body += "    %s %s = __builtin_va_arg(ac_ap_, %s);\n" % (t, n, t)
            if k == "ign":
                pass
            elif k == "va":
                body += "    ac_va_%s_%d(%s);\n" % (re.sub(r"\W", "_", c.name), i, n)
            elif k == "out":
                if c.outlog[i] == "ptr":
                    body += "    ac_ev_p((const void *)%s);\n" % n
                elif c.outlog[i] == "old":
                    body += "    ac_pkt_%s_%d((const void *)%s);\n" % (re.sub(r"\W", "_", c.name), i, n)
                outs.append((n, c.outs[i]))
            elif k == "pkt":
                body += "    ac_pkt_%s_%d((const void *)%s%s);\n" % (re.sub(r"\W", "_", c.name), i, "&" if i in c.byval else "", n)
            elif k in INT_KINDS:
                body += "    ac_ev_i((long long)(%s)%s);\n" % (cint(k), n)
            elif k == "f32":
                body += "    ac_ev_f((double)(float)%s, 9);\n" % n
            elif k == "f64":
                body += "    ac_ev_f((double)%s, 17);\n" % n
            elif k == "str":
                body += "    ac_ev_s((const char *)%s);\n" % n
            elif k == "fmt":
                body += ("    { char ac_b[2048]; __builtin_va_list ac_f; __builtin_va_start(ac_f, %s);\n"
                         "      __builtin_vsnprintf(ac_b, sizeof ac_b, (const char *)%s, ac_f); __builtin_va_end(ac_f); ac_ev_s(%s ? ac_b : 0); }\n"
                         % (names[-1], n, n))
            else:
                body += "    ac_ev_p((const void *)%s);\n" % n
        if variadic and len(c.args) > len(names):
            body += "    __builtin_va_end(ac_ap_);\n"
        body += "    ac_ev_close();\n"
        r = c.returns
        cn = "ac_cc_" + re.sub(r"\W", "_", c.name)
        body += "    %s++;\n" % cn
        for pn, fl in outs:      # the callee's stores through a pointer argument, after the log (a NULL pointer: none)
            body += "    if (%s) {\n" % pn
            for f in fl:
                T = cint(f.kind) if f.kind in INT_KINDS else FLT_KINDS[f.kind][1] if f.kind in FLT_KINDS else "void *"
                body += "        { %s ac_o = (%s)(%s); __builtin_memcpy((char *)%s + %d, &ac_o, sizeof ac_o); }\n" % (T, T, self.val_c(f.value, f.kind, cn), pn, f.host_off)
            body += "    }\n"
        if c.effect == "memset":
            body += "    ac_fill((void *)%s, (int)(long)%s, (unsigned long)(unsigned)(long)%s);\n" % tuple(names[:3])
        elif c.effect == "memcpy":
            body += "    ac_copy((void *)%s, (const void *)%s, (unsigned long)(unsigned)(long)%s);\n" % tuple(names[:3])
        if c.effect:
            if c.ret != "void":
                body += "    return (void *)%s;\n" % names[0]
        elif c.ret != "void":
            T = ct[c.ret]
            if isinstance(r, dict) and ("obj" in r or "func" in r):
                body += "    return (%s)%s;\n" % (T, self.cval("ptr", r))
            elif isinstance(r, dict) and "alloc" in r:
                si = r["alloc"]["size_arg"]
                if si >= len(names):
                    raise SpecError("callee %s: alloc size_arg %d is not a named parameter (give a proto)" % (c.name, si))
                body += "    return (%s)ac_alloc((long)%s, %d);\n" % (T, names[si], r["alloc"].get("host_min", 0))
            elif isinstance(r, dict) and "values" in r:
                vals = ", ".join((float(num(x)).hex() if c.ret in FLT_KINDS else "%dLL" % num(x)) for x in r["values"])
                body += "    { static const %s ac_v[] = {%s}; return (%s)ac_v[(%s - 1) %% %d]; }\n" % (
                    "double" if c.ret in FLT_KINDS else "long long", vals, T, cn, len(r["values"]))
            elif isinstance(r, dict) and "counter" in r:
                body += "    return (%s)(%dLL + %dLL * (%s - 1));\n" % (T, num(r["counter"][0]), num(r["counter"][1]), cn)
            elif isinstance(r, str) and r.startswith("$"):
                body += "    return (%s)%sac_V[%d];\n" % (T, "" if c.ret in FLT_KINDS else "(long long)", self.vidx[r[1:]])
            else:
                v = num(r)
                body += "    return (%s)%s;\n" % (T, (float(v).hex() if isinstance(v, float) or c.ret in FLT_KINDS else "%dLL" % v))
        return "%sstatic unsigned %s;\n%s {\n%s}\n" % (pre, cn, head, body), cn

    def va_c(self, c, ai, kinds):
        """C logger of one "va" argument: the listed kinds read with va_arg from a copy of the list, logged like the retail side's values."""
        out = "static void ac_va_%s_%d(__builtin_va_list ap) {\n    __builtin_va_list cp;\n    __builtin_va_copy(cp, ap);\n" % (re.sub(r"\W", "_", c.name), ai)
        for k in kinds:
            if k in ("s32", "u32"):
                out += "    ac_ev_i((long long)(%s)__builtin_va_arg(cp, %s));\n" % (cint(k), cint(k))
            elif k in FLT_KINDS:
                out += "    ac_ev_f(%s__builtin_va_arg(cp, double)%s, %d);\n" % ("(double)(float)" if k == "f32" else "", "", 9 if k == "f32" else 17)
            elif k == "str":
                out += "    ac_ev_s(__builtin_va_arg(cp, const char *));\n"
            else:
                out += "    ac_ev_p(__builtin_va_arg(cp, void *));\n"
        return out + "    __builtin_va_end(cp);\n}\n"

    def pkt_c(self, c, ai, fields):
        """C logger of one "pkt" argument: the listed fields read at their HOST offsets, logged like the retail side's values."""
        out = "static void ac_pkt_%s_%d(const void *p) {\n    if (!p) { ac_ev_p(0); return; }\n" % (re.sub(r"\W", "_", c.name), ai)
        for f in fields:
            k = f.kind
            t = cint(k) if k in INT_KINDS else FLT_KINDS[k][1] if k in FLT_KINDS else "void *"
            out += "    { %s v; __builtin_memcpy(&v, (const char *)p + %d, sizeof v); " % (t, f.host_off)
            out += ("ac_ev_i((long long)v);" if k in INT_KINDS else "ac_ev_f((double)v, %d);" % (9 if k == "f32" else 17) if k in FLT_KINDS else "ac_ev_p(v);") + " }\n"
        return out + "}\n"

    def harness(self, source_path, includes, init_vals):
        spec = self.spec
        o = []
        o.append("/* generated by tools/portable/asmcheck.py: do not edit */\n")
        o.append('#include "%s"\n' % source_path)
        for inc in includes:
            o.append('#include "%s"\n' % inc)
        o.append(LIBC.replace("@NVARS@", str(len(self.vars))))
        o.append("/* host_prelude */\n%s\n" % spec.prelude)
        for ob in spec.objects.values():
            if ob.c_decl:
                o.append(ob.c_decl + "\n")
            elif ob.define:
                o.append("__typeof__(%s) %s;\n" % (ob.host, ob.host))
        if spec.fifo:
            for w, T in (("u8", "unsigned char"), ("u16", "unsigned short"), ("u32", "unsigned int"), ("f32", "float")):
                bits = "unsigned int b; __builtin_memcpy(&b, &v, sizeof b);" if w == "f32" else "unsigned int b = v;"
                o.append('void fzgx_platform_gx_write_%s(%s v) { %s ac_ev_open("gx_w%s"); ac_ev_i((long long)b); ac_ev_close(); }\n'
                         % (w, T, bits, "32" if w == "f32" else w[1:]))
        cnames = []
        for c in spec.callees.values():
            s, cn = self.stub_c(c)
            o.append(s)
            cnames.append(cn)
        named = [x for x in spec.objects.values() if x.alloc is None]
        o.append("static const struct ac_reg ac_reg_tab[] = {\n")
        for x in named:
            size = "sizeof(%s)" % x.host
            stride = x.stride["host"] if x.stride else "0"
            o.append('    {"%s", (const void *)&(%s), %s, (unsigned long)(%s)},\n' % (x.label, x.host, size, stride))
        o.append("    {0, 0, 0, 0}};\n")
        o.append("static const struct ac_fn ac_fn_tab[] = {\n")
        for k, f in spec.funcs.items():
            o.append('    {"%s", (const void *)(%s)},\n' % (k, f["host"]))
        o.append("    {0, 0}};\n")
        # restore
        restore = [x for x in named if not x.const and (x.fields and (x.label in spec.compare or any(s["object"] == x.label for s in spec.seeds)))]
        for i, x in enumerate(restore):
            o.append("static unsigned char ac_snap%d[sizeof(%s)];\n" % (i, x.host))
        o.append("static void ac_restore(void) {\n")
        for i, x in enumerate(restore):
            o.append("    ac_copy((void *)&(%s), ac_snap%d, sizeof(%s));\n" % (x.host, i, x.host))
        o.append("}\n")
        o.append("static void ac_snapshot(void) {\n")
        for i, x in enumerate(restore):
            o.append("    ac_copy(ac_snap%d, (const void *)&(%s), sizeof(%s));\n" % (i, x.host, x.host))
        o.append("}\n")
        o.append("static void ac_dump_objs(int init) {\n    int first = 1; (void)first;\n    ac_ap(\"{\");\n")
        o.append("    if (init) {\n")
        sep = ""
        for x in spec.objects.values():
            if x.check_initial:
                o.append('    ac_ap("%s\\"%s\\":");\n' % (sep, x.label))
                o.append(self.jobj(x))
                sep = ","
        o.append("    } else {\n")
        sep = ""
        for lab in spec.compare:
            x = spec.objects[lab]
            o.append('    ac_ap("%s\\"%s\\":");\n' % (sep, x.label))
            o.append(self.jobj(x))
            sep = ","
        o.append("    }\n    ac_ap(\"}\");\n}\n")
        # main
        rt = spec.ret
        o.append("int main(int argc, char **argv) {\n    char line[8192];\n    void *fp;\n    int i;\n")
        o.append("    ac_objs = ac_reg_tab; ac_nobjs = sizeof(ac_reg_tab) / sizeof(ac_reg_tab[0]) - 1;\n")
        o.append("    ac_fns = ac_fn_tab; ac_nfns = sizeof(ac_fn_tab) / sizeof(ac_fn_tab[0]) - 1;\n")
        for (lab, fname), v in init_vals:
            f = spec.objects[lab].fields[fname]
            e = self.fexpr(f)
            if f.kind in INT_KINDS:
                o.append("    %s = (%s)%dLL;\n" % (e, cint(f.kind), v))
            elif f.kind in FLT_KINDS:
                o.append("    %s = (%s)%s;\n" % (e, FLT_KINDS[f.kind][1], float(v).hex()))
        o.append("    ac_snapshot();\n")
        o.append("    if (argc < 2) return 2;\n")
        o.append("    ac_reset(); ac_dump_objs(1); ac_printf(\"{\\\"init\\\":%s}\\n\", ac_ob);\n")
        o.append("    fp = ac_fopen(argv[1], \"r\");\n    if (!fp) return 3;\n")
        o.append("    while (ac_fgets(line, sizeof line, fp)) {\n        char *q = line; long idx;\n")
        o.append("        idx = (long)ac_strtod(q, &q);\n")
        o.append("        for (i = 0; i < %d; i++) ac_V[i] = ac_strtod(q, &q);\n" % len(self.vars))
        o.append("        ac_reset(); ac_nev = 0; ac_nblk = 0;\n")
        for cn in cnames:
            o.append("        %s = 0;\n" % cn)
        o.append("        ac_restore();\n")
        for s in spec.seeds:
            f = spec.objects[s["object"]].fields[s["field"]]
            e = self.fexpr(f)
            o.append("        %s = (__typeof__(%s))(%s);\n" % (e, e, self.cval(f.kind if f.kind in INT_KINDS or f.kind in FLT_KINDS else "ptr", s["value"])))
        args = ", ".join(self.cval(a["kind"], a.get("value")) for a in spec.args)
        call = "%s(%s)" % (spec.host_fn, args)
        if rt == "void":
            o.append("        %s;\n" % call)
        elif rt in INT_KINDS:
            o.append("        %s ac_r = %s;\n" % (cint(rt), call))
        elif rt in FLT_KINDS:
            o.append("        %s ac_r = %s;\n" % (FLT_KINDS[rt][1], call))
        else:
            o.append("        void *ac_r = (void *)%s;\n" % call)
        o.append('        ac_printf("{\\"i\\":%ld,\\"ev\\":[%s],\\"ret\\":", idx, ac_ob);\n        ac_reset();\n')
        if rt == "void":
            o.append('        ac_ap("null");\n')
        elif rt in INT_KINDS:
            o.append('        ac_ap("%lld", (long long)ac_r);\n')
        elif rt in FLT_KINDS:
            o.append("        ac_flt((double)ac_r, %d);\n" % (9 if rt == "f32" else 17))
        else:
            o.append("        ac_plabel(ac_r);\n")
        o.append('        ac_printf("%s,\\"o\\":", ac_ob);\n        ac_reset();\n        ac_dump_objs(0);\n        ac_printf("%s}\\n", ac_ob);\n')
        o.append("    }\n    return 0;\n}\n")
        return "".join(o)


# ---------------------------------------------------------------------------------------------------------------------------------
# build and run the harness
# ---------------------------------------------------------------------------------------------------------------------------------
def host_flags(root, version, port, arch=False):
    out = subprocess.run([sys.executable, os.path.join(HERE, "portflags.py"), "--shell", "--version", version, "--port", port] +
                         ([] if arch else ["--exclude", "arch"]) + ["--exclude", "-w"], capture_output=True, text=True, cwd=root)
    if out.returncode:
        raise SpecError("portflags.py failed: %s" % out.stderr.strip()[:300])
    return shlex.split(out.stdout)


def build_host(a, harness_c, work, root, srcdir, callee_names=()):
    root = os.path.abspath(a.host_root or root)      # the tree whose headers and port flags the host C sees (the work copy), not the retail one
    port = os.environ.get("FZGX_PORT") or os.path.join(root, ".fzgx", "portable", "port")
    fl = host_flags(root, a.version, port)
    inc = ["-I", os.path.join(root, "include"), "-I", os.path.join(root, ".fzgx", "portable", "port_include", a.version),
           "-I", os.path.join(root, "build", a.version, "include"), "-I", srcdir]
    for d in a.include:
        inc += ["-I", d]
    # the port's -Werror=implicit-function-declaration stays; the harness code is ours, the TU is compiled as the port compiles it
    cc = shlex.split(a.cc)
    if a.aarch64:
        g = os.path.join(os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64"), "bin", "aarch64-none-elf-gcc")
        r = subprocess.run([g] + host_flags(root, a.version, port, True) + ["-w"] + inc + ["-c", harness_c, "-o", os.path.join(work, "harness_a64.o")],
                           capture_output=True, text=True, cwd=root)
        print("  AArch64 compile of the same harness with the port's exact flags (%s): %s" % (os.path.basename(g), "OK" if r.returncode == 0 else
              "FAIL\n" + "\n".join(r.stderr.splitlines()[:20])))
    obj = os.path.join(work, "harness.o")
    exe = os.path.join(work, "harness")
    r = subprocess.run(cc + fl + ["-w"] + inc + ["-c", harness_c, "-o", obj], capture_output=True, text=True, cwd=root)
    if r.returncode:
        hint = ""
        redef = sorted(set(re.findall(r"(?:redefinition of|conflicting types for) \W?(\w+)\W", r.stderr)) & set(callee_names))
        if redef:
            hint = ("\nhint: if %s is a callee of the spec that the host source defines itself, give its entry \"host_defined\": true (the stub then replaces the "
                    "definition) and a \"proto\" that matches the declaration the source has" % ", ".join(redef))
        raise SpecError("the host source does not compile with the port's flags (%s):\n%s%s" % (" ".join(cc), "\n".join(r.stderr.splitlines()[:40]), hint))
    kinds = {}
    rr = subprocess.run(["objdump", "-r", obj], capture_output=True, text=True)
    for ln in rr.stdout.splitlines():
        m = re.match(r"^[0-9a-f]+\s+(R_\w+)\s+([A-Za-z_][\w.$]*)", ln)
        if m:
            kinds.setdefault(m.group(2), set()).add(m.group(1))
    extra = os.path.join(work, "stubs_auto.c")
    names = []
    for _ in range(4):
        r = subprocess.run(cc + ["-o", exe, obj] + names_obj(names, work, cc) + ["-Wl,--gc-sections"], capture_output=True, text=True, cwd=root)
        if r.returncode == 0:
            return exe, names
        und = sorted(set(re.findall(r"undefined reference to `([^']+)'", r.stderr)))
        if not und:
            raise SpecError("the harness does not link:\n%s" % "\n".join(r.stderr.splitlines()[:30]))
        names = sorted(set(names) | set(und))
        src = ["/* generated: symbols the host source references and the spec does not define */\n",
               'extern long ac_write(int, const void *, unsigned long) __asm__("write");\nextern void ac_exit(int) __asm__("_exit");\n',
               'static void ac_trap(const char *n, unsigned long l) { ac_write(2, "asmcheck: the host called ", 26); ac_write(2, n, l);'
               ' ac_write(2, ", which the harness does not stub (add it to the spec callees)\\n", 63); ac_exit(97); }\n']
        for n in names:
            if any("PLT" in k for k in kinds.get(n, ())):
                src.append('void %s(void) { ac_trap("%s", %d); }\n' % (n, n, len(n)))
            else:
                src.append("char %s[65536] __attribute__((aligned(16)));\n" % n)
        open(extra, "w").write("".join(src))
    raise SpecError("the harness does not link after generating stubs for: %s" % ", ".join(names))


def names_obj(names, work, cc):
    if not names:
        return []
    extra = os.path.join(work, "stubs_auto.c")
    o = os.path.join(work, "stubs_auto.o")
    r = subprocess.run(cc + ["-O0", "-c", extra, "-o", o], capture_output=True, text=True)
    if r.returncode:
        raise SpecError("generated stubs do not compile:\n" + r.stderr[:2000])
    return [o]


# ---------------------------------------------------------------------------------------------------------------------------------
# comparison
# ---------------------------------------------------------------------------------------------------------------------------------
def norm_host(spec, res):
    """Host values to the retail representation (typed): f32 rounded to single, ints wrapped, "nan"/"inf" strings to floats."""
    def fl(x, k):
        if isinstance(x, str):
            if x not in ("nan", "inf", "-inf"):
                return x      # "NULL" of a pkt argument
            x = float(x)
        x = float(x)          # the host prints 1e10 as 10000000000, which JSON reads back as an int
        return P.to_single(x) if k == "f32" else x
    ev = []
    for e in res["ev"]:
        kinds = ["u32"] if spec.fifo and e[0].startswith("gx_w") else spec.callees[e[0]].flat_kinds()
        # every logged value is kept: an event longer than the spec's kinds shows as a difference, it is not cut to the argument count
        ev.append([e[0]] + [fl(v, kinds[i]) if i < len(kinds) and kinds[i] in FLT_KINDS else v for i, v in enumerate(e[1:])])
    ret = res["ret"]
    if spec.ret in FLT_KINDS and ret is not None:
        ret = fl(ret, spec.ret)
    elif spec.ret in INT_KINDS:
        ret = wrap(spec.ret, ret)
    objs = {}
    for lab, d in res["o"].items():
        if d is None:
            objs[lab] = None
            continue
        o = spec.objects[lab]
        objs[lab] = {k: (fl(v, o.fields[k].kind) if o.fields[k].kind in FLT_KINDS else v) for k, v in d.items()}
    return {"ev": ev, "ret": ret, "o": objs}


def feq(a, b, tol):
    if isinstance(a, float) or isinstance(b, float):
        if isinstance(a, str) or isinstance(b, str):
            return a == b
        if a != a and b != b:
            return True
        if a == b:
            return True
        return tol > 0 and abs(a - b) <= tol * max(abs(a), abs(b), 1e-30)
    return a == b


def lines_of(spec, evs, side):
    out = []
    for e in evs:
        s = fmt_event(e)
        for n in spec.normalize:
            if n.get("side", "both") in (side, "both"):
                s = re.sub(n["pattern"], n["replace"], s)
        if s != "":      # a rule that empties the line removes the event (a retail-only helper call has no host counterpart)
            out.append(s)
    return out


def compare_case(spec, case, rs, hs):
    diffs = []
    rl, hl = lines_of(spec, rs["ev"], "retail"), lines_of(spec, hs["ev"], "host")
    if rl != hl:
        diffs.append(("calls", rl, hl))
    if not feq(rs["ret"], hs["ret"], spec.tol):
        diffs.append(("ret", rs["ret"], hs["ret"]))
    for lab in spec.compare:
        a, b = rs["o"].get(lab), hs["o"].get(lab)
        if a is None or b is None:
            if a != b:
                diffs.append(("obj", lab, "(allocated block)", "present" if a is not None else "absent", "present" if b is not None else "absent"))
            continue
        for fn in spec.objects[lab].fields:
            if not feq(a[fn], b[fn], spec.tol):
                diffs.append(("field", lab, fn, a[fn], b[fn]))
    unreg = False
    for side, d in (("retail", rs), ("host", hs)):
        text = json.dumps([d["ev"], d["ret"], d["o"]])
        if "<unregistered>" in text:
            if spec.unregistered == "error":
                diffs.append(("unregistered", side))
            else:
                unreg = True
    spec.unreg_cases += unreg
    return diffs


def show_val(kind, v):
    if isinstance(v, int) and kind in INT_KINDS:
        n = INT_KINDS[kind][0]
        return "%d (%#x)" % (v, v & ((1 << (8 * n)) - 1))
    return fmt_val(v)


def report_case(spec, idx, case, diffs, out):
    ins = ", ".join("%s=%s" % (k, v) for k, v in case.items()) or "(no inputs)"
    out.append("CASE %d  %s" % (idx, ins))
    for d in diffs:
        if d[0] == "calls":
            out.append("  call log differs:")
            if len(d[1]) <= 8 and len(d[2]) <= 8:
                out.append("    retail asm: %s" % (", ".join(d[1]) or "(no calls)"))
                out.append("    host C    : %s" % (", ".join(d[2]) or "(no calls)"))
            else:
                for ln in difflib.unified_diff(d[1], d[2], "retail asm", "host C", lineterm="", n=1):
                    out.append("    " + ln)
        elif d[0] == "ret":
            out.append("  return value: retail %s   host %s" % (show_val(spec.ret, d[1]), show_val(spec.ret, d[2])))
        elif d[0] == "field":
            k = spec.objects[d[1]].fields[d[2]].kind
            out.append("  %s.%s: retail %s   host %s" % (d[1], d[2], show_val(k, d[3]), show_val(k, d[4])))
        elif d[0] == "obj":
            out.append("  %s: retail %s   host %s" % (d[1], d[3], d[4]))
        elif d[0] == "unregistered":
            out.append("  a pointer on the %s side points into no registered object (add it to the spec objects/funcs)" % d[1])


# ---------------------------------------------------------------------------------------------------------------------------------
def skeleton(retail, module, name, info, mod):
    callees, objs = {}, {}
    base = 0 if module == "main" else R.base_of(mod.id, 1)
    mem = P.Mem(retail)
    for off, (txt, _) in info["asm"].items():
        rb, rh = mod.text_relocs.get(off), mod.text_relocs.get(off + 2)
        tgt = None
        if rb is not None and rb.type in (10, 11):
            m = re.search(r"^b\S*\s+([A-Za-z_][\w$]*)", txt)
            if m:
                tgt, nm = mod.target(rb), m.group(1)
        elif rb is None:
            pb = plain_branch_target(info, off, txt)
            if pb:
                nm, tgt = pb[0], (base + pb[1]) & P.M32
        if tgt is not None:
            if P.frame_helper(mem, tgt):      # an MWCC frame helper is executed inline: not a callee
                continue
            w = R.window_of(tgt)
            tmn = retail.names_by_id.get(w[0], "?") if w else "main"
            callees[nm] = {"module": tmn, "args": ["TODO"], "ret": "void", "_at": retail.name_at(tgt)}
        elif rh is not None:
            m = REF.search(txt)
            if m and m.group(1):
                objs[m.group(1)] = {"retail": m.group(1), "module": retail.names_by_id.get(rh.tmod, "main"), "_at": retail.name_at(mod.target(rh) - int(m.group(2) or "0", 16)),
                                    "size": "TODO", "host": m.group(1), "fields": {"TODO": {"off": 0, "kind": "u32"}}}
    note = "skeleton: '_at' keys show where the relocation records place each name (symbols.txt names can be stale); fill in TODOs"
    if module == "main":
        note += "; the DOL has no relocation records: objects are not listed (their addresses are in the words), name them from symbols.txt or \"at\""
    return {"function": {"host": name, "args": [], "ret": "void"}, "inputs": {"TODO": [0]}, "objects": objs, "callees": callees, "notes": note}


def selftest():
    """A callee "proto" goes through Spec() as main() loads it: every parameter must be named, and the refusal is a SpecError that names
    the callee (r940: it was a NameError, and a type of several words was taken for a name)."""
    def load(proto, n):
        return Spec({"callees": {"f": {"module": "main", "args": ["ptr"] * n, "proto": proto}}}, "fn", "main").callees["f"].fixed_names

    named = [("void f(u32 x[4])", ["x"]), ("void f(struct Foo *p)", ["p"]), ("void f(const void * const p, unsigned n)", ["p", "n"]),
             ("void f(void (*cb)(int), int n)", ["cb", "n"]), ("u8 *f(unsigned long n, union U u)", ["n", "u"]),
             ("void f(void *d, const u8 (*rows)[4])", ["d", "rows"]), ("void f(Foo_t *a, s32 (*tbl[2])(void))", ["a", "tbl"]), ("void f(void)", [])]
    unnamed = [("void f(u32 a0, f32)", 2), ("void f(u8 *)", 1), ("void f(int, int)", 2), ("void f(unsigned int)", 1),
               ("void f(struct Foo *)", 1), ("void f(const u8 *)", 1), ("void f(void (*)(int))", 1), ("void f(unsigned long long)", 1)]
    bad = []
    for proto, want in named:
        try:
            got = load(proto, len(want))
        except Exception as e:  # noqa: BLE001
            got = "%s: %s" % (type(e).__name__, e)
        if got != want:
            bad.append("%r: expected names %s, got %s" % (proto, want, got))
    for proto, n in unnamed:
        try:
            bad.append("%r: expected a SpecError, got names %s" % (proto, load(proto, n)))
        except SpecError as e:
            if "callee f" not in str(e) or "has no name" not in str(e):
                bad.append("%r: SpecError without the callee or the reason: %s" % (proto, e))
        except Exception as e:  # noqa: BLE001
            bad.append("%r: crashed with %s: %s" % (proto, type(e).__name__, e))
    for x in bad:
        print("FAIL " + x)
    print("asmcheck: --selftest: %d checks, %d failed" % (len(named) + len(unnamed), len(bad)))
    return 1 if bad else 0


def main(argv=None):
    if "--selftest" in (sys.argv[1:] if argv is None else argv):
        return selftest()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("function")
    ap.add_argument("--module", required=True)
    ap.add_argument("--version", required=True, choices=["GFZE01", "GFZP01", "GFZJ01"])
    ap.add_argument("--host-source")
    ap.add_argument("--spec")
    ap.add_argument("--root", default=os.getcwd(), help="the tree with config/<V>/ (default: the current directory)")
    ap.add_argument("--build-root", help="the build/ directory that holds <V>/config.json and the asm listings (default ROOT/build)")
    ap.add_argument("--orig-root", help="the orig/ directory that holds <V>/files/*.rel and <V>/sys/main.dol (default ROOT/orig)")
    ap.add_argument("--host-root", help="the tree whose include/, .fzgx/portable and build/<V>/include the host C is compiled with (default ROOT)")
    ap.add_argument("--cc", default="gcc")
    ap.add_argument("--include", action="append", default=[])
    ap.add_argument("--workdir")
    ap.add_argument("--keep", action="store_true")
    ap.add_argument("--sample", type=int, default=0)
    ap.add_argument("--max-cases", type=int, default=200000)
    ap.add_argument("--show", type=int, default=5)
    ap.add_argument("--trace", type=int, help="print the retail instructions executed in case N")
    ap.add_argument("--dump", type=int, help="print both sides' logs, return value and objects of case N (the evidence behind a PASS)")
    ap.add_argument("--skeleton", action="store_true")
    ap.add_argument("--aarch64", action="store_true", help="also compile the harness with the port's AArch64 toolchain (compile only; the run is x86-64)")
    a = ap.parse_args(argv)
    work = a.workdir or tempfile.mkdtemp(prefix="asmcheck_")
    os.makedirs(work, exist_ok=True)
    try:
        return _main(a, work)
    except (SpecError, R.RetailError) as e:
        print("asmcheck: ERROR: %s" % e, file=sys.stderr)
        return 2
    except P.Unsupported as e:
        print("asmcheck: UNSUPPORTED opcode(s) in %s: the interpreter does not model them, so this function cannot be verified yet:" % a.function, file=sys.stderr)
        for addr, w, m, why in e.items:
            print("  %s%#x  word %08X  %s -- %s" % ("" if a.module == "main" else "text+", addr if a.module == "main" else addr - R.base_of(_MODID["id"], 1), w, m, why), file=sys.stderr)
        return 2
    except P.EmuError as e:
        print("asmcheck: the asm run stopped: %s" % e, file=sys.stderr)
        return 2
    finally:
        if not a.keep and not a.workdir:
            shutil.rmtree(work, ignore_errors=True)


_MODID = {}


def _main(a, work):
    root = os.path.abspath(a.root)
    retail = R.Retail(root, a.version, a.build_root, a.orig_root)
    dol = a.module == "main"
    _MODID["id"] = retail.ids_of(a.module)
    info = retail.locate(a.module, a.function)
    mod = retail.module(a.module)
    fn_start = info["start"] if dol else R.base_of(retail.ids_of(a.module), 1) + info["start"]
    print("asmcheck: %s %s %s: %s%#x size %#x, unit %s (%s), found by %s" % (a.version, a.module, a.function, "" if dol else ".text+", info["start"],
                                                                        info["size"], info.get("unit"), info.get("source"), info["how"]))
    if a.skeleton:
        print(json.dumps(skeleton(retail, a.module, a.function, info, mod), indent=2))
        return 0
    if not a.host_source:
        raise SpecError("--host-source is required")
    src = os.path.abspath(a.host_source)
    if not os.path.exists(src):
        raise SpecError("%s does not exist" % src)
    spec_d = json.load(open(a.spec)) if a.spec else {}
    spec = Spec(spec_d, a.function, a.module)
    hostsrc = src
    dnames = [c.host for c in spec.callees.values() if c.host_defined]
    if dnames:       # the TU defines these callees itself: the stub must be the only definition, so the TU's own are renamed (its calls reach the stub)
        text, counts = rename_definitions(open(src).read(), dnames, {c.host: c.proto for c in spec.callees.values() if c.host_defined})
        for nm in dnames:
            if not counts[nm]:
                raise SpecError("callee %s: \"host_defined\" but %s has no definition of %s (a macro, or a definition inside an included header?)" % (nm, src, nm))
        hostsrc = os.path.join(work, "host_tu" + os.path.splitext(src)[1])
        open(hostsrc, "w").write('#line 1 "%s"\n' % src + text)
        print("  host-defined callee(s) %s: the TU's definition is renamed ac_def_*, the spec's stub is called instead" % ", ".join("%s (%d)" % (nm, counts[nm]) for nm in dnames))
    rn = reloc_names(info, mod)
    # resolve names
    nscratch = 0
    for o in spec.objects.values():
        if o.alloc is not None:
            continue
        if o.scratch:
            o.addr = R.HEAP_BASE + 0xE0000 + 0x1000 * nscratch
            nscratch += 1
            print("  object %-24s scratch memory at the end of the heap, %d bytes (the host side defines its own)" % (o.label, o.size))
            continue
        o.addr, sz, via = resolve_symbol(retail, o.module, o.retail, o.at, rn, "object %s" % o.label)
        if o.size is None:
            o.size = sz
        if o.size is None:
            raise SpecError("object %s: no size (symbols.txt has none for %s): give \"size\"" % (o.label, o.retail))
        print("  object %-24s %-34s %s [%s]" % (o.label, retail.name_at(o.addr), "%d bytes" % o.size, via))
    mem0 = P.Mem(retail)
    for c in spec.callees.values():
        c.addr, _, via = resolve_symbol(retail, c.module, c.name, c.at, rn, "callee %s" % c.name)
        print("  callee %-24s %-34s [%s]" % (c.name, retail.name_at(c.addr), via))
        if P.frame_helper(mem0, c.addr):
            print("  note: callee %s is an MWCC frame helper: it is executed inline (no log event, no register is poisoned); its spec entry is unused" % c.name)
    for k, f in spec.funcs.items():
        f["addr"], _, via = resolve_symbol(retail, f["module"], f["retail"], None, rn, "func %s" % k)
        print("  func   %-24s %-34s [%s]" % (k, retail.name_at(f["addr"]), via))
    for name, tg in rn.items():
        if all(P.frame_helper(mem0, t) for t in tg):
            continue        # _savegpr_N / _restgpr_N...: part of the function, nothing to name
        if not any(c.addr in tg for c in spec.callees.values()) and not any(o.addr is not None and any(o.addr <= t < o.addr + o.size for t in tg) for o in spec.objects.values()) \
                and not any(f["addr"] in tg for f in spec.funcs.values()):
            print("  note: the asm refers to %s (%s), which the spec does not name" % (name, ", ".join(retail.name_at(t) for t in tg)))
    for o in spec.objects.values():
        if not dol and o.alloc is None and not o.scratch and not any(o.addr <= t < o.addr + o.size for tg in rn.values() for t in tg) and o.fields:
            print("  note: no relocation of %s refers to object %s (a pointer taken elsewhere, or a stale name?)" % (a.function, o.label))
    cases = spec.gen_cases(a.sample, a.max_cases)
    vars_ = spec.case_vars()
    # retail side
    rs_ = RetailSide(retail, spec, info, mod, fn_start)
    # host side
    hs = HostSide(spec, a.function, vars_, None)
    init_vals = []
    for o in spec.objects.values():
        if o.init_from_retail:
            mem = P.Mem(retail)
            rs_.run = {"blocks": []}
            for f in o.fields.values():
                if f.kind in INT_KINDS or f.kind in FLT_KINDS:
                    init_vals.append(((o.label, f.name), rs_.rd_kind(mem, f.kind, o.addr + f.off)))
    srcdir = os.path.dirname(src)
    hc = os.path.join(work, "harness.c")
    open(hc, "w").write(hs.harness(hostsrc, spec.includes, init_vals))
    exe, auto = build_host(a, hc, work, root, srcdir, [c.host for c in spec.callees.values()])
    if auto:
        print("  host symbols the source references and the spec does not define (generated, trap if called / zero data): %s" % ", ".join(auto))
    cf = os.path.join(work, "cases.txt")
    with open(cf, "w") as f:
        for i, c in enumerate(cases):
            f.write("%d %s\n" % (i, " ".join(repr(float(c[v])) for v in vars_)))
    r = subprocess.run([exe, cf, "x"], capture_output=True, text=True)
    if r.returncode:
        raise SpecError("the host harness stopped with status %d: %s" % (r.returncode, (r.stderr.strip() or "(no message; a crash on the host side)")[:500]))
    lines = r.stdout.splitlines()
    hinit = json.loads(lines[0])["init"]
    hres = {}
    for ln in lines[1:]:
        d = json.loads(ln)
        hres[d["i"]] = d
    if len(hres) != len(cases):
        raise SpecError("the host ran %d of %d cases" % (len(hres), len(cases)))
    # initial image
    bad = 0
    out = []
    ri = rs_.initial()
    for lab, rv in ri.items():
        hv = hinit.get(lab)
        for fn in spec.objects[lab].fields:
            hvv = hv[fn]
            k = spec.objects[lab].fields[fn].kind
            if k in FLT_KINDS:      # the host prints an f32 with 9 digits: back to the single the retail side holds
                hvv = float(hvv) if isinstance(hvv, str) else hvv
                hvv = P.to_single(hvv) if k == "f32" else hvv
            if not feq(rv[fn], hvv, spec.tol):
                bad += 1
                out.append("INITIAL %s.%s: retail %s   host %s" % (lab, fn, fmt_val(rv[fn]), fmt_val(hvv)))
    # cases
    nbad, shown = 0, 0
    extra_total = {}
    trace_lines = []
    for i, c in enumerate(cases):
        tr = None
        if a.trace == i:
            def tr(pc, st, tl=trace_lines):
                tl.append("    %#x  %s" % (pc - fn_start + info["start"], rs_.asm_by_pc.get(pc, "?")))
        rr = rs_.run_case(c, tr)
        hh = norm_host(spec, hres[i])
        diffs = compare_case(spec, c, rr, hh)
        if a.dump == i:
            out.append("DUMP of case %d  inputs %s  (%d retail instructions)" % (i, c, rr["steps"]))
            for side, d in (("retail asm", rr), ("host C   ", hh)):
                out.append("  %s: calls %s; ret %s; objects %s" % (side, [fmt_event(e) for e in d["ev"]], fmt_val(d["ret"]), json.dumps(d["o"])))
        for nm, e in rr["extra"].items():
            extra_total.setdefault(nm, (i, e))
        if diffs:
            nbad += 1
            if shown < a.show:
                report_case(spec, i, c, diffs, out)
                shown += 1
    if trace_lines:
        out.append("TRACE of case %d (text offset, asm):" % a.trace)
        out.extend(trace_lines)
    if extra_total:
        out.append("UNMODELLED WRITES: the retail asm wrote outside the stack, the spec objects and the allocated blocks (add the object to the spec or to ignore_writes):")
        for nm, (i, e) in sorted(extra_total.items()):
            out.append("  %s +%#x..+%#x, %d byte(s) (first case that wrote it: %d)" % (nm, e[0], e[1], e[2], i))
    if nbad > shown:
        out.append("... %d more differing case(s) not shown (--show N)" % (nbad - shown))
    if spec.unreg_cases:
        out.append("note: %d case(s) log a pointer into no registered object (unregistered: ok): those pointers are not compared by value" % spec.unreg_cases)
    print("\n".join(out))
    verdict = "PASS" if not nbad and not bad and not extra_total else "FAIL"
    print("asmcheck: %s: %s (%s %s %s): %d case(s), %d differ, %d initial-image difference(s), %d unmodelled write target(s); host C %s, retail asm %s%#x"
          % (verdict, a.function, a.version, a.module, spec.host_fn, len(cases), nbad, bad, len(extra_total), os.path.basename(src), "" if dol else ".text+", info["start"]))
    return 0 if verdict == "PASS" else 1


if __name__ == "__main__":
    sys.exit(main())
