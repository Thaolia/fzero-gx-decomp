#!/usr/bin/env python3
"""Cross-thread race audit: state shared between the audio callback thread and the game thread.

Built from M-112 (fn_80067974's voice loop tested `voice[i].state != 0xFF` and then dereferenced
`voice[i].obj`, while a release on the game thread cleared obj before it set state = 0xFF) and
M-113 (the same loop and fn_80064A30 dereferenced voice[i].hdr/note that a note start published
after state; the sound-list unload and the table reset ran unlocked). On the console the AX frame
callback is an interrupt on the game CPU: the retail code relied on OSDisableInterrupts regions or
on store order. The port runs it on its own thread (`ax.c` / `ax_out.c`); OSDisableInterrupts on a
game thread is the only exclusion (`os_sdk.c`). The other callback families (DVD, ARQ, VI, card)
run from the game thread's pump, so the only roots are the AX callbacks: the functions passed to
AXRegisterCallback, AXRegisterAuxACallback and AXRegisterAuxBCallback (`--root NAME` adds more).

Model. libclang parses every file the GFZE01 build compiles (host branch: __MWERKS__ undefined).
Per function: the call edges (direct calls, with "inside an OSDisableInterrupts/OSRestoreInterrupts
region" at the call), and every access to global state, as a path key: `lbl_801A6C80->voice[].obj`
is global lbl_801A6C80, arrow, member voice, any index, member obj. Local pointers initialised or
assigned from one global-rooted expression are followed (`p = &g->voice[i]; p->state`). Each access
records read/write/address, its source order, whether a lock region encloses it, whether the value
read is dereferenced (or used as an index) afterwards, whether it is a condition test, and for a
write whether the value is a null constant.
  callback side = functions reachable from the callback roots;
  game side     = functions reachable from the functions nobody calls (and from functions whose
                  address is taken, other than the callback roots), tracked with the lock state at
                  each call: an access is unlocked when its function is entered with the lock off
                  and no region encloses it. Callback-side accesses are never locked: the console
                  and the port run the callback with interrupts masked.

Classes:
  R-unlocked  a key accessed on the callback side and written on the game side outside any lock
              region (or written on the callback side and read/written unlocked on the game side).
              HIGH: a pointer-valued key whose other side dereferences it (a pointer published or
              cleared without the lock) and no NULL test of the key precedes the dereference there;
              MED: the two sides write it from different functions (lost update), or the other side
              uses the value as an index; a pointer read and handed to a callee counts as a dereference;
              LOW (--all): a scalar written on one side, read on the other, or written by one shared routine.
  R-order     (M-112, M-113) the callback reads field A and then dereferences field B of the same
              object, and an unlocked game-side function writes both: it clears B (NULL constant)
              before it writes A, or it writes A before it publishes B. HIGH when the reader has no
              NULL test of B between its read of A and the dereference; MED (--all) otherwise.
  R-ring      a producer stores a ring entry (`c.L[]`) and then publishes an index or count (`c.I`) of the
              same object; a function on the other thread reads `c.I` and then `c.L[]`, and the producer or
              the consumer calls no barrier (a call named __atomic_*, __sync_*, atomic_*, pthread_mutex_*,
              FZGX_RING_*: the host release store / acquire load). HIGH without; MED (--all) with both.
Both directions are checked (game writes / callback reads, and the reverse: the callback writes a voice
that a game-thread routine then reads). R-order matches array slots by index text inside one function
(`voice[i].state` with `voice[i].obj`); an access through an alias matches any slot. Bare globals are not
paired (only fields of one object). A write the reader guards with a `B == NULL` / `!B` test before every dereference is mitigated and
dropped unless --all (the M-112/M-113 host guards on HEAD).

Not covered: indirect calls (function pointers in tables or members: the callee is not entered),
raw `(u8 *)base + offset` accesses (view casts name no member: the key stops at the cast), state
that reaches the other side through a pointer parameter (only global-rooted paths and their local
aliases are keys), locks other than OSDisable/RestoreInterrupts (flags like `busy`, mutexes),
accesses inside a callee of a locked call whose lock the callee itself drops. A function called from
both sides is on both. The audit reports possible races, not proven ones: a flag read for polling
(`lbl_1_bss_6EAA4 = 0` in the callback) is a LOW row on purpose.

Validated: with the pre-fix texts (`git show 25c73e3b~1:src/dol/sasnd/sasnd_core.c > A.c`,
`git show b954c88a~1:src/dol/sasnd/<f>.c` for sasnd_core/ctrl/voice/fx) it reports R-order on
voice[].obj/state (fn_80067974 against the release) and on voice[].hdr/note against state
(fn_80064A30 against the note start), and nothing HIGH of those on HEAD.

Usage (from the repository root):
    python3 tools/portable/race_audit.py [--only SUBSTR] [--all] [--jobs N] [--json OUT] [--md OUT]
        [--root NAME]... [--file OLD.c=REL/PATH.c]... [--cache DIR]
`--only` filters the reported keys/functions/files by substring (the whole tree is always parsed: the
graph spans files). `--cache DIR` keeps each file's scan keyed by its mtime and size (headers
are not tracked: use a fresh directory after a header edit). `--file OLD.c=REL/PATH.c` parses an old revision in place of REL/PATH.c.
"""
import json
import pickle
import sys
from collections import defaultdict
from pathlib import Path

sys.setrecursionlimit(20000)
sys.path.insert(0, str(Path(__file__).resolve().parent))

if __name__ == "__main__" and ("-h" in sys.argv or "--help" in sys.argv):
    print(__doc__)
    raise SystemExit(0)

import _clang as C  # noqa: E402
from _clang import K, ci, rel, strip  # noqa: E402
from stack_audit import binop, unop  # noqa: E402

TK = ci.TypeKind
CB_REGISTER = {"AXRegisterCallback", "AXRegisterAuxACallback", "AXRegisterAuxBCallback"}
LOCK_ON = {"OSDisableInterrupts"}
LOCK_OFF = {"OSRestoreInterrupts"}
# a call spelled like one of these orders the stores around it for another core (host-side barrier)
BARRIER_PREFIX = ("__atomic_", "__sync_", "atomic_", "__dmb", "__dsb", "pthread_mutex_", "FZGX_RING_")

def _aliases(names):
    """Names plus the symbols `#define NAME fn_XXXXXXXX` maps them to in include/."""
    import re
    out = set(names)
    pat = re.compile(r"^\s*#\s*define\s+(\w+)\s+(\w+)\s*$", re.M)
    for h in (C.ROOT / "include").rglob("*.h"):
        for m in pat.finditer(h.read_text(errors="replace")):
            if m.group(1) in names:
                out.add(m.group(2))
    return out


CB_REGISTER = _aliases(CB_REGISTER)
LOCK_ON = _aliases(LOCK_ON)
LOCK_OFF = _aliases(LOCK_OFF)
PTR_TYPEDEFS = ("uptr", "sptr", "intptr_t", "uintptr_t")
EXTRA_ROOTS = set()
EXTRA_DIRS = []
SUBST = {}


def lab(path):
    return SUBST.get(path) or rel(path) or path


def is_ptr(t):
    c = t.get_canonical()
    if c.kind == TK.POINTER:
        return True
    while t.kind == TK.TYPEDEF:
        d = t.get_declaration()
        if d.spelling in PTR_TYPEDEFS:
            return True
        t = d.underlying_typedef_type
    return False


def global_var(ref):
    """A VAR_DECL with static storage duration (file scope or static local), not const."""
    if ref is None or ref.kind != K.VAR_DECL:
        return False
    if ref.semantic_parent is not None and ref.semantic_parent.kind in (K.TRANSLATION_UNIT,):
        return True
    return ref.storage_class in (ci.StorageClass.STATIC, ci.StorageClass.EXTERN)


def vkey(d):
    return (d.spelling, d.location.line, d.location.column)


class FnScan:
    """Accesses and calls of one function body, in evaluation order."""

    def __init__(self, fn):
        self.fn = fn
        self.accs = []
        self.calls = []
        self.addr_fns = []
        self.regs = []
        self.seq = 0
        self.locked = 0
        self.alias = {}   # var key -> (place key, is_addr) or None (ambiguous / unknown)
        self.cond = 0

    # ---- aliases -------------------------------------------------------------------------
    def collect_aliases(self):
        for _ in range(2):
            self._walk_alias(self.fn)

    def _note(self, var, val):
        k = vkey(var)
        if val is None:
            self.alias[k] = None
        elif k in self.alias and self.alias[k] != val:
            self.alias[k] = None
        elif k not in self.alias:
            self.alias[k] = val

    def _walk_alias(self, c):
        for d in c.get_children():
            if d.kind == K.VAR_DECL and d.semantic_parent is not None and d.semantic_parent.kind == K.FUNCTION_DECL \
                    and d.storage_class != ci.StorageClass.STATIC and is_ptr(d.type):
                init = [x for x in d.get_children() if x.kind not in (K.TYPE_REF, K.PARM_DECL)]
                if init:
                    self._note(d, self.value_of(init[-1]))
            elif d.kind == K.BINARY_OPERATOR and binop(d) == "=":
                kids = list(d.get_children())
                lhs = strip(kids[0]) if kids else None
                if lhs is not None and lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None \
                        and lhs.referenced.kind == K.VAR_DECL and not global_var(lhs.referenced):
                    self._note(lhs.referenced, self.value_of(kids[1]))
            elif d.kind in (K.COMPOUND_ASSIGNMENT_OPERATOR, K.UNARY_OPERATOR):
                kids = list(d.get_children())
                v = strip(kids[0]) if kids else None
                if v is not None and v.kind == K.DECL_REF_EXPR and v.referenced is not None \
                        and v.referenced.kind == K.VAR_DECL and (d.kind == K.COMPOUND_ASSIGNMENT_OPERATOR
                                                                  or unop(d) in ("++", "--", "post++", "post--")):
                    self._note(v.referenced, None)
            self._walk_alias(d)

    def value_of(self, e):
        """(place key, is_addr) describing the pointer value of expression e, or None."""
        e = self.skip(e)
        if e is None:
            return None
        if e.kind == K.UNARY_OPERATOR and unop(e) == "&":
            kids = list(e.get_children())
            p = self.place(kids[0], dry=True) if kids else None
            return (p, True) if p else None
        if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            kids = list(e.get_children())
            for x in kids:
                if is_ptr(self.skip(x).type) or self.skip(x).type.get_canonical().kind in C.PTRISH:
                    return self.value_of(x)
            return None
        t = e.type.get_canonical()
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            p = self.place(e, dry=True)
            return (p + "[]", True) if p else None
        if is_ptr(e.type):
            if e.kind == K.DECL_REF_EXPR and e.referenced is not None and not global_var(e.referenced):
                a = self.alias.get(vkey(e.referenced))
                return a
            p = self.place(e, dry=True)
            return (p, False) if p else None
        return None

    def skip(self, c):
        while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            kids = [x for x in c.get_children() if x.kind != K.TYPE_REF]
            if not kids:
                break
            c = kids[-1]
        return c

    # ---- places --------------------------------------------------------------------------
    def ptr_key(self, e, ctx):
        """(key, is_addr) of the pointee base of pointer expression e; records the load of e."""
        e = self.skip(e)
        if e is None:
            return None
        if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            kids = list(e.get_children())
            r = None
            for x in kids:
                xs = self.skip(x)
                if r is None and (is_ptr(xs.type) or xs.type.get_canonical().kind in C.PTRISH):
                    r = self.ptr_key(x, ctx)
                else:
                    ctx["subs"].append((x, False))
            return r
        if e.kind == K.UNARY_OPERATOR and unop(e) == "&":
            kids = list(e.get_children())
            p = self.place_ctx(kids[0], ctx) if kids else None
            return (p, True) if p else None
        t = e.type.get_canonical()
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            p = self.place_ctx(e, ctx)
            return (p + "[]", True) if p else None
        if e.kind == K.DECL_REF_EXPR and e.referenced is not None and not global_var(e.referenced):
            a = self.alias.get(vkey(e.referenced))
            if a is not None:
                ctx.setdefault("sig", []).append("?")   # an alias hides the index it was made with
            return a
        p = self.place_ctx(e, ctx)
        if p is None:
            return None
        ctx["derefs"].append((p, e.type))
        return (p, False)

    def place_ctx(self, e, ctx):
        e = self.skip(e)
        if e is None:
            return None
        if e.kind == K.DECL_REF_EXPR:
            r = e.referenced
            if global_var(r):
                ctx["const"] = ctx.get("const", False) or self.is_const(r.type)
                return r.spelling
            return None
        if e.kind == K.MEMBER_REF_EXPR:
            kids = list(e.get_children())
            if not kids:
                return None
            base = kids[0]
            bt = self.skip(base).type.get_canonical()
            arrow = bt.kind == TK.POINTER
            if arrow:
                pk = self.ptr_key(base, ctx)
                if pk is None:
                    return None
                k, addr = pk
                return k + ("." if addr else "->") + e.spelling
            p = self.place_ctx(base, ctx)
            return None if p is None else p + "." + e.spelling
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(e.get_children())
            if len(kids) < 2:
                return None
            base, idx = kids[0], kids[1]
            ctx["subs"].append((idx, True))
            ctx.setdefault("sig", []).append("".join(t.spelling for t in idx.get_tokens()))
            bt = self.skip(base).type.get_canonical()
            if bt.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                p = self.place_ctx(base, ctx)
                return None if p is None else p + "[]"
            pk = self.ptr_key(base, ctx)
            if pk is None:
                return None
            k, addr = pk
            return k if addr else k + "[]"
        if e.kind == K.UNARY_OPERATOR and unop(e) == "*":
            kids = list(e.get_children())
            pk = self.ptr_key(kids[0], ctx) if kids else None
            if pk is None:
                return None
            k, addr = pk
            return k if addr else k + "[]"
        return None

    @staticmethod
    def is_const(t):
        c = t.get_canonical()
        while c.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            c = c.element_type
        return c.is_const_qualified()

    def place(self, e, dry=False):
        ctx = {"subs": [], "derefs": []}
        saved = (self.accs, self.seq)
        p = self.place_ctx(e, ctx)
        if dry:
            self.accs, self.seq = saved
        return p

    # ---- recording -----------------------------------------------------------------------
    def rec(self, key, mode, line, typ, deref=False, idx=False, cond=False, val=None, sig=()):
        self.seq += 1
        self.accs.append({"seq": self.seq, "key": key, "mode": mode, "line": line, "locked": self.locked > 0,
                          "ptr": is_ptr(typ), "deref": deref, "idx": idx, "cond": cond, "val": val,
                          "sig": tuple(sig)})

    def access(self, e, mode, val=None, idx=False, deref=False):
        """Record the access of lvalue e; returns True when e is a global-rooted path."""
        ctx = {"subs": [], "derefs": []}
        key = self.place_ctx(e, ctx)
        if key is None or ctx.get("const"):
            return False
        line = e.location.line
        for sub, is_idx in ctx["subs"]:
            self.visit(sub, "r", idx=is_idx)
        for pk, pt in ctx["derefs"]:
            self.rec(pk, "r", line, pt, deref=True, sig=ctx.get("sig", ()))
        t = self.skip(e).type
        c = t.get_canonical()
        if c.kind in (TK.RECORD, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            if mode == "a":
                self.rec(key, "a", line, t, sig=ctx.get("sig", ()))
            elif mode != "r":
                self.rec(key, mode, line, t, val=val, sig=ctx.get("sig", ()))
            return True
        if self.is_const(t):
            return True
        self.rec(key, mode, line, t, deref=deref, idx=idx, cond=self.cond > 0 and mode == "r" and not deref, val=val,
                 sig=ctx.get("sig", ()))
        return True

    # ---- traversal -----------------------------------------------------------------------
    def visit(self, c, mode="r", idx=False):
        k = c.kind
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            kids = [x for x in c.get_children() if x.kind != K.TYPE_REF]
            if kids:
                self.visit(kids[-1], mode, idx)
            return
        if k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (k == K.UNARY_OPERATOR and unop(c) == "*"):
            if self.access(c, mode, idx=idx):
                return
            for x in c.get_children():
                self.visit(x, "r")
            return
        if k == K.UNARY_OPERATOR:
            op = unop(c)
            kids = list(c.get_children())
            if op == "&" and kids:
                if not self.access(kids[0], "a"):
                    self.visit(kids[0], "r")
                return
            if op in ("++", "--", "post++", "post--") and kids:
                if not self.access(kids[0], "rw"):
                    self.visit(kids[0], "rw")
                return
            for x in kids:
                self.visit(x, "r")
            return
        if k == K.BINARY_OPERATOR and binop(c) == "=":
            kids = list(c.get_children())
            if len(kids) == 2:
                self.visit(kids[1], "r")
                self.write(kids[0], kids[1], "w")
                return
        if k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kids = list(c.get_children())
            if len(kids) == 2:
                self.visit(kids[1], "r")
                self.write(kids[0], kids[1], "rw")
                return
        if k == K.CALL_EXPR:
            self.call(c)
            return
        if k == K.IF_STMT or k == K.WHILE_STMT or k == K.CONDITIONAL_OPERATOR or k == K.SWITCH_STMT:
            kids = list(c.get_children())
            if kids:
                self.cond += 1
                self.visit(kids[0])
                self.cond -= 1
                for x in kids[1:]:
                    self.visit(x)
            return
        if k == K.DO_STMT:
            kids = list(c.get_children())
            for x in kids[:-1]:
                self.visit(x)
            if kids:
                self.cond += 1
                self.visit(kids[-1])
                self.cond -= 1
            return
        if k == K.VAR_DECL:
            for x in c.get_children():
                if x.kind != K.TYPE_REF:
                    self.visit(x, "r")
            return
        if k == K.FOR_STMT:
            for x in c.get_children():
                self.visit(x)
            return
        for x in c.get_children():
            self.visit(x, "r")

    def write(self, lhs, rhs, mode):
        r = self.skip(rhs)
        val = "other"
        if r is not None and r.kind == K.INTEGER_LITERAL:
            val = "null" if any(t.spelling.rstrip("uUlL") in ("0", "0x0") for t in r.get_tokens()) else "const"
        elif r is not None and r.kind in (K.INTEGER_LITERAL, K.FLOATING_LITERAL, K.CHARACTER_LITERAL):
            val = "const"
        elif r is not None and r.kind == K.DECL_REF_EXPR and r.spelling == "NULL":
            val = "null"
        if not self.access(lhs, mode, val=val):
            self.visit(lhs, mode)

    def call(self, c):
        kids = list(c.get_children())
        if not kids:
            return
        callee = self.skip(kids[0])
        ref = callee.referenced if callee is not None and callee.kind == K.DECL_REF_EXPR else None
        name = c.spelling
        args = kids[1:]
        if ref is not None and ref.kind == K.FUNCTION_DECL:
            usr = ref.get_usr()
            for a in args:
                s = self.skip(a)
                if s is not None and s.kind == K.DECL_REF_EXPR and s.referenced is not None \
                        and s.referenced.kind == K.FUNCTION_DECL:
                    self.addr_fns.append(s.referenced.get_usr())
                    if ref.spelling in CB_REGISTER or ref.spelling in EXTRA_ROOTS:
                        self.regs.append(s.referenced.get_usr())
                else:
                    n = len(self.accs)
                    self.visit(a, "r")
                    sa = self.skip(a)
                    # a pointer loaded from global state and handed to a callee is used (M-114: the
                    # NULL voice reached AXSetVoiceState): count it as a dereference
                    if sa is not None and sa.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) \
                            and len(self.accs) > n and self.accs[-1]["ptr"] and self.accs[-1]["mode"] == "r":
                        self.accs[-1]["deref"] = True
                        self.accs[-1]["cond"] = False
            self.calls.append({"usr": usr, "name": ref.spelling, "line": c.location.line, "locked": self.locked > 0})
            if ref.spelling in LOCK_ON:
                self.locked += 1
            elif ref.spelling in LOCK_OFF:
                self.locked = max(0, self.locked - 1)
            return
        # indirect call: the callee expression is a (deref) read; arguments are reads
        self.visit(kids[0], "r")
        for a in args:
            self.visit(a, "r")


def file_scan(tu, path):
    out = {}
    addr = []
    regs = []
    for c in tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition():
            continue
        f = c.location.file
        if f is None or rel(f.name) is None and not str(f.name).startswith(tuple(EXTRA_DIRS or ["\0"])):
            continue
        usr = c.get_usr()
        if usr in out:
            continue
        body = [x for x in c.get_children() if x.kind == K.COMPOUND_STMT]
        if not body:
            continue
        sc = FnScan(c)
        sc.collect_aliases()
        sc.visit(body[0])
        out[usr] = {"name": c.spelling, "file": f.name, "line": c.location.line, "accs": sc.accs,
                    "calls": sc.calls, "static": c.storage_class == ci.StorageClass.STATIC}
        addr += sc.addr_fns
        regs += sc.regs
    return {"fns": out, "addr": addr, "regs": regs}


# ---- analysis ------------------------------------------------------------------------------
def split_key(key):
    """(container, leaf) of a path key: the last `.member` / `->member` component."""
    i = max(key.rfind("."), key.rfind("->"))
    if i < 0:
        return "", key
    return key[:i], key[i:].lstrip(".->")


def analyse(fns, addr, regs):
    callers = defaultdict(set)
    for u, f in fns.items():
        for cl in f["calls"]:
            if cl["usr"] in fns:
                callers[cl["usr"]].add(u)
    cb_roots = {r for r in regs if r in fns}
    for u, f in fns.items():
        if f["name"] in EXTRA_ROOTS:
            cb_roots.add(u)
    cb = set()
    todo = list(cb_roots)
    while todo:
        u = todo.pop()
        if u in cb:
            continue
        cb.add(u)
        for cl in fns[u]["calls"]:
            if cl["usr"] in fns:
                todo.append(cl["usr"])
    roots = {u for u in fns if not callers.get(u) and u not in cb_roots}
    roots |= {a for a in addr if a in fns and a not in cb_roots}
    # (function, entered locked)
    seen = set()
    todo = [(u, False) for u in roots]
    while todo:
        st = todo.pop()
        if st in seen:
            continue
        seen.add(st)
        u, lk = st
        for cl in fns[u]["calls"]:
            if cl["usr"] in fns:
                todo.append((cl["usr"], lk or cl["locked"]))
    game_free = {u for (u, lk) in seen if not lk}
    return cb_roots, cb, game_free


def same_slot(a, b):
    """Two accesses name the same array slot (identical index text, or one went through an alias)."""
    return a["sig"] == b["sig"] or "?" in a["sig"] or "?" in b["sig"]


def mitigated(f, acc):
    """A condition test of the same key (not itself dereferenced) precedes acc in function f."""
    return any(a["key"] == acc["key"] and a["mode"] == "r" and a["cond"] and not a["deref"] and a["seq"] < acc["seq"]
               and same_slot(a, acc) for a in f["accs"])


def site(fns, u, a):
    f = fns[u]
    return {"fn": f["name"], "file": lab(f["file"]), "line": a["line"], "mode": a["mode"], "locked": a["locked"],
            "deref": a["deref"], "idx": a["idx"], "val": a["val"]}


def prio(sites):
    """Writers first, then dereferences: the lines worth reading come first in a report."""
    return sorted(sites, key=lambda x: (x[1]["mode"] not in ("w", "rw"), not x[1]["deref"]))


def find(fns, cb_roots, cb, game_free, show_all):
    by_key = defaultdict(lambda: {"cb": [], "g": []})
    for u, f in fns.items():
        for a in f["accs"]:
            if u in cb:
                by_key[a["key"]]["cb"].append((u, a))
            if u in game_free and not a["locked"]:
                by_key[a["key"]]["g"].append((u, a))
    res = []
    for key, d in by_key.items():
        cbs, gs = d["cb"], d["g"]
        if not cbs or not gs:
            continue
        cbw = [x for x in cbs if x[1]["mode"] in ("w", "rw")]
        gw = [x for x in gs if x[1]["mode"] in ("w", "rw")]
        if not cbw and not gw:
            continue
        # pairs that are the very same access (shared helper) are not a race by themselves
        gset = {(u, a["line"]) for u, a in gs}
        if all((u, a["line"]) in gset for u, a in cbs) and not (cbw and gw):
            continue
        ptr_key = any(a["ptr"] for _, a in cbs + gs)
        # a pointer key written on one side and dereferenced on the other
        pub = []
        for ws, rs, who in ((gw, cbs, "game writes, callback dereferences"), (cbw, gs, "callback writes, game dereferences")):
            if not ws or not ptr_key:
                continue
            derefs = [(u, a) for u, a in rs if a["deref"] and a["mode"] == "r"]
            if not derefs:
                continue
            bad = [(u, a) for u, a in derefs if not mitigated(fns[u], a)]
            pub.append((who, bad, derefs))
        idxuse = [(u, a) for u, a in (cbs if gw else gs) if a["idx"]]
        extra = []
        root_ptr = "." not in key and "->" not in key and "[" not in key
        if any(p[1] for p in pub) and root_ptr:
            rank = "MED"   # a global pointer itself: usually set once at init, before the callback is registered
            extra = ["root pointer: check it is only set before the callback runs"]
        elif any(p[1] for p in pub):
            rank = "HIGH"
        elif pub:
            rank = "MITIGATED"
        elif cbw and gw and {u for u, _ in cbw} != {u for u, _ in gw}:
            rank = "MED"   # both sides write, from different functions (a shared writer is LOW: one routine, two threads)
        elif idxuse:
            rank = "MED"
        else:
            rank = "LOW"
        if rank == "MITIGATED" and not show_all:
            continue
        if rank == "LOW" and not show_all:
            continue
        what = [p[0] for p in pub] + extra
        res.append({"class": "R-unlocked", "rank": rank, "key": key, "why": what,
                    "ptr": ptr_key,
                    "callback": [site(fns, u, a) for u, a in prio(cbs)[:6]],
                    "game": [site(fns, u, a) for u, a in prio(gs)[:6]],
                    "n_callback": len(cbs), "n_game": len(gs),
                    "game_writers": sorted({fns[u]["name"] for u, a in gw})[:12],
                    "callback_writers": sorted({fns[u]["name"] for u, a in cbw})[:12]})
    # R-order, both directions: (writer set, reader set, writer accesses kept, reader accesses kept)
    seen_o = set()
    for wset, rset, wfree, rfree, wside in ((game_free, cb, True, False, "game"), (cb, game_free, False, True, "callback")):
        writers = defaultdict(list)   # container -> [(function, {leaf: [writes]})]
        for u in wset:
            cont = defaultdict(lambda: defaultdict(list))
            for a in fns[u]["accs"]:
                if a["mode"] in ("w", "rw") and not (wfree and a["locked"]):
                    c, leaf = split_key(a["key"])
                    cont[c][leaf].append(a)
            for c, leaves in cont.items():
                if len(leaves) >= 2:
                    writers[c].append((u, leaves))
        for u in rset:
            f = fns[u]
            reads = [a for a in f["accs"] if a["mode"] == "r" and not (rfree and a["locked"])]
            for b in reads:
                if not b["deref"]:
                    continue
                cb_c, b_leaf = split_key(b["key"])
                if not cb_c or cb_c not in writers:   # bare globals: not an object's fields
                    continue
                for a in reads:
                    if a["seq"] >= b["seq"] or a is b or a["deref"]:
                        continue
                    a_c, a_leaf = split_key(a["key"])
                    if a_c != cb_c or a_leaf == b_leaf or not same_slot(a, b):
                        continue
                    for wu, leaves in writers[cb_c]:
                        if a_leaf not in leaves or b_leaf not in leaves:
                            continue
                        # index names differ between functions: match slots inside the writer only
                        wa = [x for x in leaves[a_leaf] if any(same_slot(x, y) for y in leaves[b_leaf])]
                        wb = [y for y in leaves[b_leaf] if any(same_slot(x, y) for x in leaves[a_leaf])]
                        if not wa or not wb:
                            continue
                        clear = all(x["val"] == "null" for x in wb)
                        if clear:
                            unsafe = min(x["seq"] for x in wb) < max(x["seq"] for x in wa)
                            how = f"{b_leaf} cleared before {a_leaf} is set"
                        else:
                            unsafe = min(x["seq"] for x in wa) < min(x["seq"] for x in wb)
                            how = f"{a_leaf} set before {b_leaf} is published"
                        if not unsafe:
                            continue
                        mit = mitigated(f, b)
                        if mit and not show_all:
                            continue
                        sid = (u, wu, cb_c, a_leaf, b_leaf, mit)   # one row per reader/writer function pair
                        if sid in seen_o:
                            continue
                        seen_o.add(sid)
                        rside = "callback" if wside == "game" else "game"
                        rs = [site(fns, u, a), site(fns, u, b)]
                        ws = [site(fns, wu, x) for x in (wa + wb)[:6]]
                        res.append({"class": "R-order", "rank": "MED" if mit else "HIGH",
                                    "key": cb_c + "{" + a_leaf + "," + b_leaf + "}",
                                    "why": [how, f"{wside} thread writes, {rside} thread reads",
                                            "reader tests NULL before deref" if mit else "reader derefs without NULL test"],
                                    "ptr": True,
                                    "callback": rs if rside == "callback" else ws,
                                    "game": ws if rside == "callback" else rs,
                                    "n_callback": len(rs) if rside == "callback" else len(wa) + len(wb),
                                    "n_game": len(ws) if rside == "callback" else len(rs),
                                    "game_writers": [fns[wu]["name"]] if wside == "game" else [],
                                    "callback_writers": [fns[wu]["name"]] if wside == "callback" else []})
    # R-ring: a producer stores a ring entry (`c.L[]`) and then publishes an index/count field (`c.I`) of the
    # same object; a consumer on the other thread reads `c.I` and then the entry. Without a release store in the
    # producer and an acquire load in the consumer the index can become visible first on a weakly ordered core
    # (AArch64; the console's in-order core never showed it).
    def barrier(u):
        return any(cl["name"].startswith(BARRIER_PREFIX) for cl in fns[u]["calls"])

    seen_r = set()
    for wset, rset, wfree, rfree, wside in ((game_free, cb, True, False, "game"), (cb, game_free, False, True, "callback")):
        for wu in wset:
            wacc = [a for a in fns[wu]["accs"] if a["mode"] in ("w", "rw") and not (wfree and a["locked"])]
            for e in wacc:
                c, leaf = split_key(e["key"])
                if not c or not e["key"].endswith("[]"):
                    continue
                pubs = [x for x in wacc if x["seq"] > e["seq"] and split_key(x["key"])[0] == c
                        and "[" not in split_key(x["key"])[1] and split_key(x["key"])[1] != leaf]
                for ix in pubs:
                    ileaf = split_key(ix["key"])[1]
                    for ru in rset:
                        if ru == wu:
                            continue
                        racc = [a for a in fns[ru]["accs"] if a["mode"] == "r" and not (rfree and a["locked"])]
                        ri = [a for a in racc if a["key"] == ix["key"]]
                        rent = [a for a in racc if a["key"] == e["key"] and any(i["seq"] < a["seq"] for i in ri)]
                        if not ri or not rent:
                            continue
                        mit = barrier(wu) and barrier(ru)
                        if mit and not show_all:
                            continue
                        sid = (wu, ru, c, leaf, ileaf)
                        if sid in seen_r:
                            continue
                        seen_r.add(sid)
                        rside = "callback" if wside == "game" else "game"
                        ws = [site(fns, wu, e), site(fns, wu, ix)]
                        rs = [site(fns, ru, ri[0]), site(fns, ru, rent[0])]
                        lack = "writer and reader" if not barrier(wu) and not barrier(ru) else "writer" if not barrier(wu) else "reader"
                        res.append({"class": "R-ring", "rank": "MED" if mit else "HIGH",
                                    "key": c + "{" + leaf + "," + ileaf + "}",
                                    "why": [f"{leaf} stored, then {ileaf} published", f"{wside} thread writes, {rside} thread reads",
                                            "barrier in both" if mit else "no release/acquire barrier in " + lack],
                                    "ptr": False,
                                    "callback": rs if rside == "callback" else ws,
                                    "game": ws if rside == "callback" else rs,
                                    "n_callback": 2, "n_game": 2,
                                    "game_writers": [fns[wu]["name"]] if wside == "game" else [],
                                    "callback_writers": [fns[wu]["name"]] if wside == "callback" else []})
    order = {"HIGH": 0, "MED": 1, "MITIGATED": 2, "LOW": 3}
    res.sort(key=lambda r: (order[r["rank"]], r["class"] != "R-order", -(r["n_callback"] + r["n_game"]), r["key"]))
    return res


def fmt_site(s):
    flags = ("D" if s["deref"] else "") + ("I" if s["idx"] else "") + ("L" if s["locked"] else "")
    return f"{s['fn']} {s['file']}:{s['line']} {s['mode']}{('/' + flags) if flags else ''}"


def render(r):
    lines = [f"[{r['rank']}] {r['class']} {r['key']}" + (f"  ({'; '.join(r['why'])})" if r["why"] else "")]
    lines.append("    callback: " + ", ".join(fmt_site(s) for s in r["callback"]) + (f" (+{r['n_callback'] - len(r['callback'])})" if r["n_callback"] > len(r["callback"]) else ""))
    lines.append("    game:     " + ", ".join(fmt_site(s) for s in r["game"]) + (f" (+{r['n_game'] - len(r['game'])})" if r["n_game"] > len(r["game"]) else ""))
    return "\n".join(lines)


def main():
    argv = sys.argv[1:]

    def opts(name):
        return [argv[i + 1] for i, a in enumerate(argv) if a == name]

    show_all = "--all" in argv
    EXTRA_ROOTS.update(opts("--root"))
    files = [str(C.ROOT / f) for f in C.source_files(argv, data=True)] if "--only" not in argv else \
        [str(C.ROOT / f) for f in C.source_files([], data=True)]
    for spec in opts("--file"):
        old, relname = spec.split("=", 1)
        target = str((C.ROOT / relname).resolve())
        files = [f for f in files if str(Path(f).resolve()) != target]
        files.append(str(Path(old).resolve()))
        SUBST[str(Path(old).resolve())] = relname
        EXTRA_DIRS.append(str(Path(old).resolve().parent) + "/")
    fns, addr, regs = {}, [], []
    cache = Path(opts("--cache")[0]) if opts("--cache") else None
    todo, results = [], {}
    for f in files:
        if cache is not None:
            st = Path(f).stat()
            cf = cache / (f.replace("/", "_") + f"_{st.st_mtime_ns}_{st.st_size}.pickle")
            if cf.exists():
                results[f] = pickle.loads(cf.read_bytes())
                continue
        todo.append(f)
    for f, r in zip(todo, C.scan(todo, file_scan, label="files", cache=True,
                                 salt=(sorted(SUBST.items()), sorted(EXTRA_ROOTS), EXTRA_DIRS,
                                       sorted(CB_REGISTER), sorted(LOCK_ON), sorted(LOCK_OFF)))):
        results[f] = r
        if cache is not None:
            st = Path(f).stat()
            cache.mkdir(parents=True, exist_ok=True)
            (cache / (f.replace("/", "_") + f"_{st.st_mtime_ns}_{st.st_size}.pickle")).write_bytes(pickle.dumps(r))
    for f in files:
        r = results[f]
        for u, f in r["fns"].items():
            fns.setdefault(u, f)
        addr += r["addr"]
        regs += r["regs"]
    cb_roots, cb, game_free = analyse(fns, addr, regs)
    res = find(fns, cb_roots, cb, game_free, show_all)
    only = opts("--only")
    if only:
        res = [r for r in res if only[0] in r["key"] or any(only[0] in s["file"] or only[0] in s["fn"] for s in r["callback"] + r["game"])]
    meta = {"callback_roots": sorted(fns[u]["name"] for u in cb_roots), "callback_functions": len(cb),
            "game_unlocked_functions": len(game_free), "functions": len(fns)}
    print(f"callback roots: {', '.join(meta['callback_roots']) or 'NONE'}; callback-side functions {len(cb)}; "
          f"game-side (unlocked entry) {len(game_free)}; functions {len(fns)}")
    for r in res:
        print(render(r))
    cnt = defaultdict(int)
    for r in res:
        cnt[(r["class"], r["rank"])] += 1
    print(f"{len(res)} finding(s): " + ", ".join(f"{k[0]} {k[1]} {v}" for k, v in sorted(cnt.items())))
    if opts("--json"):
        Path(opts("--json")[0]).write_text(json.dumps({"meta": meta, "findings": res}, indent=1))
    if opts("--md"):
        md = ["# Race audit (callback thread vs game thread)", "", f"Callback roots: {', '.join(meta['callback_roots'])}", ""]
        for r in res:
            md.append(f"- **{r['rank']} {r['class']}** `{r['key']}` {'; '.join(r['why'])}")
            md.append(f"  - callback: {', '.join(fmt_site(s) for s in r['callback'])}")
            md.append(f"  - game: {', '.join(fmt_site(s) for s in r['game'])}")
        Path(opts("--md")[0]).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
