#!/usr/bin/env python3
"""ai_prep.py <split work> <draft dir> <out dir> <func>... — one folder per piece for a helper writing C by hand:
<out>/<func>/<func>.c (the m2c draft, or an empty body if m2c failed), target.s (the original words of that
function only), m2c_macros.h and, when the function has a `switch`, jtbl.s: each of its jump tables cut to the
entries that land inside the function, with the case number and the offset in target.s. Check a piece with ai_check.sh <out>/<func>/<func>.c (exit 0 = MATCH)."""
import os, re, shutil, sys

LINE = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+\.word\s+(0x[0-9A-F]{8}|\w+)")


def jump_tables(work):
    """{jtbl name: [(vram, entry word or symbol), ...]} from every `dlabel jtbl_…` up to the next label."""
    out = {}
    for root, _, files in os.walk(os.path.join(work, "asm")):
        for fn in files:
            if not fn.endswith(".s"):
                continue
            cur = None
            for line in open(os.path.join(root, fn)):
                st = line.strip()
                if st.startswith(("dlabel ", "glabel ", "jlabel ", "nonmatching ", "endlabel ", "enddlabel ")):
                    cur = st.split()[1] if st.startswith("dlabel jtbl_") else None
                    if cur:
                        out[cur] = []
                    continue
                m = LINE.search(line) if cur else None
                if m:
                    out[cur].append((int(m.group(1), 16), m.group(2)))
    return out


def jtbl_text(body, tables):
    """The jump tables a function reads, cut to the run of entries inside its own range: the switch's cases."""
    vrams = [int(m.group(1), 16) for m in (re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", l) for l in body) if m]
    if not vrams:
        return ""
    lo, hi = vrams[0], vrams[-1] + 4
    text = []
    for t in sorted(set(re.findall(r"%(?:hi|lo)\((jtbl_[0-9A-F]{8})\)", "".join(body)))):
        cases = []
        for _, e in tables.get(t, []):
            v = int(e, 16) if e.startswith("0x") else None
            if v is None or not lo <= v < hi:
                break
            cases.append(v)
        if not cases:
            continue
        text.append(f"# {t}: {len(cases)} entries (switch on 0..{len(cases) - 1}); case -> offset in target.s")
        text += [f"  case {k:3d} -> +{v - lo:04X}  (0x{v:08X})" for k, v in enumerate(cases)]
    return "\n".join(text) + "\n" if text else ""



def main():
    work, drafts, out, names = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
    tables = jump_tables(work)
    asm = {}
    for root, _, files in os.walk(os.path.join(work, "asm")):
        for fn in files:
            if fn.endswith(".s"):
                name, buf = None, []
                for line in open(os.path.join(root, fn)):
                    s = line.strip()
                    if s.startswith("glabel "):
                        if name:
                            asm[name] = buf
                        name, buf = s.split()[1], []
                    if name:
                        buf.append(line)
                    if s.startswith("endlabel ") and name:
                        asm[name], name = buf, None
                if name:
                    asm[name] = buf
    macros = os.path.join(drafts, "..", "m2c_macros.h")
    for n in names:
        d = os.path.join(out, n)
        os.makedirs(d, exist_ok=True)
        if n not in asm:
            print("no asm:", n); continue
        open(os.path.join(d, "target.s"), "w").writelines(asm[n])
        jt = jtbl_text(asm[n], tables)
        if jt:
            open(os.path.join(d, "jtbl.s"), "w").write(jt)
        shutil.copy(macros, d)
        c = os.path.join(d, n + ".c")
        if not os.path.exists(c):
            src = os.path.join(drafts, n + ".c")
            if os.path.exists(src):
                shutil.copy(src, c)
            else:
                open(c, "w").write('#include "m2c_macros.h"\ntypedef int s32;\n\nvoid %s(void) {\n}\n' % n)
    print(len(names), "pieces ->", out)


if __name__ == "__main__":
    main()
