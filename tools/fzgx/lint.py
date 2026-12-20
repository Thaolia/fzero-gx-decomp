"""Shiftability and style lint for src/**/*.c.

Rules (docs/CODING_RULES.md):
  A1  no integer literal in 0x80000000..0x817FFFFF (cached RAM) or
      0xC0000000..0xC17FFFFF (uncached) or 0xCC000000..0xCC00FFFF (hardware
      registers) outside include/dolphin/hw_regs.h
  A2  no cast of a literal to a pointer:  (T *)0x...
  A3  assembly bodies require reviewed, span-specific original-assembly evidence
  A5  no constant expression that folds to a GameCube address (the A1 ranges) as the operand of a cast to a pointer, outside the
      `#ifdef __MWERKS__` branch: `(u8 *)((u32)0x8070 << 16)`, `(void *)((u32)(0x00D0) + (0xC000 << 16))` (A1 wants eight hex digits, A2 a
      literal right after the cast: M-146's reset area passed both). Text only: casts to integer types are folded away, a name or a call
      makes the operand non-constant, a macro is not expanded; tools/portable/rawaddr_audit.py (libclang) does the full job.
  B1  the braces of a function or assembly body do not close, even when each `#if` arm is counted on its own (a brace inside only one
      arm of an #ifdef: use a macro). The brace counters of original_assembly.py and the fixup engine read every arm; a body they cannot
      close is reported here with its file and first line instead of crashing the lint.
  S1  no `goto` without a justification comment on the same or previous line
  S2  no `volatile` / codegen-only `union` without a justification comment
A line may opt out with `// fzgx-allow: <rule> <reason>`.
"""

from __future__ import annotations

import re
from pathlib import Path
from typing import Iterable, List, Tuple

from .project import ROOT
from . import original_assembly

HEX_RE = re.compile(r"\b0[xX]([0-9A-Fa-f]{8})\b")
PTR_CAST_RE = re.compile(r"\(\s*[\w\s]+\*\s*\)\s*0[xX][0-9A-Fa-f]+")
PTR_CAST_OPEN_RE = re.compile(r"\(\s*(?:const\s+|volatile\s+)*[A-Za-z_][\w\s]*\*+\s*\)\s*\(")
INT_CAST_RE = re.compile(r"\(\s*(?:unsigned\s+|signed\s+)?(?:u8|u16|u32|s8|s16|s32|uptr|sptr|int|long|short|char)\s*\)")
CONST_EXPR_RE = re.compile(r"^[0-9a-fA-FxX\s()+\-|&<>*]*$")
ALLOW_RE = re.compile(r"fzgx-allow:\s*(\w+(?:,\w+)*)")
RANGES = [(0x80000000, 0x817FFFFF), (0xC0000000, 0xC17FFFFF), (0xCC000000, 0xCC00FFFF)]
EXEMPT = {"include/dolphin/hw_regs.h"}


def _rel(path: Path) -> str:
    try:
        return path.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def allocator_scaffolding(source: str) -> bool:
    """Recognize observed diagnostic tricks, not arbitrary legitimate padding."""
    return any(re.search(r'\blab_pad\s*\[', line.split('//', 1)[0]) or
               'fzgx: keeps the web at its definition' in line
               for line in source.splitlines())


def _group(code: str, i: int) -> str | None:
    """The parenthesised group of `code` that opens at index i, or None when it is not closed on the line."""
    depth = 0
    for j in range(i, len(code)):
        depth += (code[j] == "(") - (code[j] == ")")
        if depth == 0:
            return code[i:j + 1]
    return None


def _fold(expr: str) -> int | None:
    """The 32-bit value of a constant integer expression (hex/decimal literals, + - | & << >> *, integer casts), or None."""
    e = INT_CAST_RE.sub("", expr)
    e = re.sub(r"\b(0[xX][0-9A-Fa-f]+|\d+)[uUlL]+\b", r"\1", e)
    if not CONST_EXPR_RE.match(e) or not re.search(r"\d", e):
        return None
    try:
        v = eval(e, {"__builtins__": {}}, {})  # only digits, hex letters and operators passed CONST_EXPR_RE
    except Exception:  # noqa: BLE001 - a name made of hex letters, a syntax error, a shift by a negative count
        return None
    return v & 0xFFFFFFFF if isinstance(v, int) else None


def _mwcc_only(lines: List[str]) -> List[bool]:
    """For each line: it sits in an `#ifdef __MWERKS__` branch (or the `#else` of `#ifndef __MWERKS__`), i.e. the original, which the
    host build never sees. Conditions other than __MWERKS__ do not count."""
    out: List[bool] = []
    stack: List[tuple] = []  # (is an __MWERKS__ test, the current branch is the MWCC one)
    for line in lines:
        m = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)", line)
        if m:
            kind, arg = m.group(1), m.group(2)
            if kind in ("ifdef", "ifndef", "if"):
                mw = "__MWERKS__" in arg
                inverted = kind == "ifndef" or bool(re.match(r"\s*!\s*defined", arg))
                stack.append((mw, mw and not inverted))
            elif kind == "else" and stack and stack[-1][0]:
                stack[-1] = (True, not stack[-1][1])
            elif kind == "endif" and stack:
                stack.pop()
        out.append(any(branch for _, branch in stack))
    return out


def lint_file(path: Path) -> List[Tuple[str, int, str]]:
    if _rel(path) in EXEMPT:
        return []
    findings: List[Tuple[str, int, str]] = []
    text = path.read_text(errors="replace")
    lines = text.splitlines()
    if path.suffix == '.c':
        findings.extend(original_assembly.findings(path, text))
    mwcc_only = _mwcc_only(lines)
    for i, line in enumerate(lines, 1):
        code = line.split("//", 1)[0]
        allow = {r for m in ALLOW_RE.finditer(line) for r in m.group(1).split(",")}  # every allow comment on the line
        prev = lines[i - 2] if i >= 2 else ""
        justified = "//" in line or "//" in prev or "/*" in line or "/*" in prev
        for m in HEX_RE.finditer(code):
            v = int(m.group(1), 16)
            if v == 0x80000000:
                continue  # the sign-bit mask, not an address (nothing is addressed at the RAM base itself)
            if any(lo <= v <= hi for lo, hi in RANGES) and "A1" not in allow:
                findings.append(("A1", i, f"hardcoded address 0x{v:08X}; use a symbol"))
        if PTR_CAST_RE.search(code) and "A2" not in allow:
            findings.append(("A2", i, "literal cast to pointer; declare an extern symbol"))
        if not mwcc_only[i - 1] and "A5" not in allow:
            for m in PTR_CAST_OPEN_RE.finditer(code):
                grp = _group(code, m.end() - 1)
                v = _fold(grp) if grp else None
                if v is not None and any(lo <= v <= hi for lo, hi in RANGES):
                    findings.append(("A5", i, f"constant expression folds to the address 0x{v:08X} under a pointer cast; use a symbol"))
                    break
        # Preserve the existing direct-header check; scoped source approvals do
        # not create an implicit exemption for every .h file.
        if path.suffix != '.c' and re.search(r'\b(?:asm|__asm__)\s*(?:volatile\s*)?\{', code):
            findings.append(("A3", i, "inline assembly body outside reviewed C-source spans"))
        if re.search(r"\bgoto\b", code) and not justified and "S1" not in allow:
            findings.append(("S1", i, "goto without a justification comment"))
        if re.search(r"\bvolatile\b", code) and not justified and "S2" not in allow:
            findings.append(("S2", i, "volatile without a justification comment"))
    return findings


def lint_paths(paths: Iterable[Path]) -> List[Tuple[str, str, int, str]]:
    out: List[Tuple[str, str, int, str]] = []
    for p in paths:
        files = [p] if p.is_file() else sorted(p.rglob("*.c")) + sorted(p.rglob("*.h"))
        for f in files:
            for rule, line, msg in lint_file(f):
                out.append((_rel(f), rule, line, msg))
    return out
