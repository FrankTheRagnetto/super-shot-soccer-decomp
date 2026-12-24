#!/usr/bin/env python3
"""save_matched.py <c dir> <pass tsv> <out dir> [--cc 2.95.2] [--append] — the identical pieces of a pass, made small enough to keep in
the repo: every MATCH line's C file without the declarations its function never names (m2c puts the whole
program's prototypes in every draft; a declaration nobody names changes no byte). Writes <out>/<func>.c and
<out>/matched.tsv (name, words, flags; header names gcc-<cc>; --append keeps the pieces already there and
never overwrites one). Prove it afterwards: psxkit.batch on <out> must say MATCH for all."""
import os, re, sys

DECL = re.compile(r"^[A-Za-z_][^;{}]*?\b(\w+)\s*(?:\(|\[|;|=)")  # one-line declaration: its first declared name


M2C_CRASH = re.compile(r"\n/\*\nInternal error in function .*?\*/\n?", re.S)  # m2c's traceback on a glued neighbour: not code


def trim(src, name):
    src = M2C_CRASH.sub("\n", src)
    m = re.search(rf"^[^\n;]*\b{name}\s*\([^\n;]*$", src, re.M)
    if not m:
        return src
    head, body = src[:m.start()], src[m.start():]
    used = set(re.findall(r"\w+", body))
    # a name used only inside a macro the function expands is used too (1/12: 65D94's DRAW lost D_800D5950)
    cont = False
    for line in head.splitlines():
        if cont or line.lstrip().startswith("#define"):
            used |= set(re.findall(r"\w+", line))
        cont = (cont or line.lstrip().startswith("#define")) and line.rstrip().endswith("\\")
    keep, depth = [], 0
    for line in head.splitlines(keepends=True):
        s = line.strip()
        # several declarations on one line: the line stays if any of them is used
        names = [m.group(1) for m in (DECL.match(x.strip() + ";") for x in s.split(";") if x.strip()) if m]
        d = DECL.match(s)
        # inside braces (a struct's fields, an earlier function) every line stays: a dropped field changes the
        # struct's size (29/11: Slot lost `s32 pad[4];`, the build went 16/29)
        if (depth or s.startswith(("typedef", "#")) or not s.endswith(";") or not d or s.startswith("struct")
                or any(n in used for n in names)):
            keep.append(line)
        depth += line.count("{") - line.count("}")
    return "".join(keep) + body


def main():
    cdir, tsv, out = sys.argv[1:4]
    cc = sys.argv[sys.argv.index("--cc") + 1] if "--cc" in sys.argv else "2.95.2"
    os.makedirs(out, exist_ok=True)
    mt = os.path.join(out, "matched.tsv")
    old = open(mt).read().splitlines(keepends=True)[1:] if "--append" in sys.argv and os.path.exists(mt) else []
    have = {l.split("\t")[0] for l in old}
    rows = []
    for l in open(tsv):
        p = l.rstrip("\n").split("\t")
        if len(p) >= 5 and p[3] == "MATCH":
            name = p[0]
            if name in have:
                continue
            open(os.path.join(out, name + ".c"), "w").write(trim(open(os.path.join(cdir, name + ".c")).read(), name))
            rows.append(f"{name}\t{p[1]}\t{p[4]}\n")
    open(mt, "w").write(f"# name\twords\tflags (gcc {cc} PSX + maspsx --dont-expand-li)\n" + "".join(sorted(old + rows)))
    print(len(rows), "new pieces,", len(old) + len(rows), "in", mt)


if __name__ == "__main__":
    main()
