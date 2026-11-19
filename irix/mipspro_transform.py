#!/usr/bin/env python3
"""Mechanical C++11 -> MIPSpro 7.4 (C++98) source transforms, idempotent.

  1. enum NAME : TYPE         -> enum NAME ENUM_BASE(TYPE)
     (ENUM_BASE expands to ": TYPE" everywhere except MIPSpro, where enums
     stay plain int-sized enums; see common/enumbase.h)
  2. #pragma pack(push, N)    -> #ifdef __sgi / #pragma pack(N) / #else / ... / #endif
     #pragma pack(pop)        -> #ifdef __sgi / #pragma pack(0) / #else / ... / #endif

Run from the repository root:  python3 irix/mipspro_transform.py [files...]
Without arguments it processes common/, tiberiandawn/, redalert/, tools/.
"""
import os
import re
import sys

ENUM_RE = re.compile(
    r"^(\s*(?:typedef\s+)?enum(?:\s+[A-Za-z_]\w*)?)\s*:\s*"
    r"((?:unsigned\s+|signed\s+)?(?:char|short|int|long|u?int(?:8|16|32|64)_t))\b"
)
PUSH_RE = re.compile(r"^(\s*)#\s*pragma\s+pack\s*\(\s*push\s*,\s*(\d+)\s*\)")
POP_RE = re.compile(r"^(\s*)#\s*pragma\s+pack\s*\(\s*pop\s*\)")


def include_line(path):
    return '#include "enumbase.h"' if path.startswith("common/") else '#include "common/enumbase.h"'


def transform(path):
    raw = open(path, "rb").read()
    text = raw.decode("latin-1")  # byte-preserving round trip (CP437 comments)
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    out = []
    used_enum_base = False
    sgi_depth = 0  # inside an existing "#ifdef __sgi ... #endif" block
    depth = 0
    for line in lines:
        s = line.strip()
        if re.match(r"#\s*if", s):
            depth += 1
            if re.match(r"#\s*ifdef\s+__sgi\b|#\s*if\s+defined\s*\(\s*__sgi\s*\)", s) and not sgi_depth:
                sgi_depth = depth
        elif re.match(r"#\s*endif", s):
            if sgi_depth == depth:
                sgi_depth = 0
            depth -= 1

        m = ENUM_RE.match(line)
        if m and "ENUM_BASE" not in line:
            line = m.group(1) + " ENUM_BASE(" + re.sub(r"\s+", " ", m.group(2)) + ")" + line[m.end():]
            used_enum_base = True
        elif "ENUM_BASE(" in line:
            used_enum_base = True

        if not sgi_depth:
            m = PUSH_RE.match(line)
            if m:
                ind = m.group(1)
                out += [ind + "#ifdef __sgi", ind + "#pragma pack(%s)" % m.group(2), ind + "#else", line, ind + "#endif"]
                continue
            m = POP_RE.match(line)
            if m:
                ind = m.group(1)
                out += [ind + "#ifdef __sgi", ind + "#pragma pack(0)", ind + "#else", line, ind + "#endif"]
                continue
        out.append(line)

    if used_enum_base and not any("enumbase.h" in l for l in out):
        inc = include_line(path)
        # after the include guard's #define, else before the first #include, else at top
        idx = None
        for i, l in enumerate(out[:200]):
            if re.match(r"\s*#\s*define\s+\w+_H\w*\s*$", l):
                idx = i + 1
                break
        if idx is None:
            for i, l in enumerate(out):
                if re.match(r"\s*#\s*include", l):
                    idx = i
                    break
        if idx is None:
            idx = 0
        out.insert(idx, inc)

    new = nl.join(out).encode("latin-1")
    if new != raw:
        open(path, "wb").write(new)
        return True
    return False


def main():
    files = sys.argv[1:]
    if not files:
        for d in ("common", "tiberiandawn", "redalert", "tools"):
            for root, _, names in os.walk(d):
                for n in names:
                    if n.endswith((".h", ".cpp")) and n != "enumbase.h":
                        files.append(os.path.join(root, n))
    changed = [f for f in sorted(files) if transform(f)]
    for f in changed:
        print("transformed", f)


main()
