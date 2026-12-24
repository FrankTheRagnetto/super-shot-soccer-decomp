# Super Shot Soccer — matching decompilation (PS1)

C source for **Super Shot Soccer** (Tecmo, 2002; USA, SLUS-01464) that compiles back to the
**exact bytes** of the original game, function by function.

**No game data is in this repository**: no extracted assembly, no executables, no assets.
You need your own copy of the disc; the tools read it (read-only) and check every C file against it.

## Progress

| program | functions | game code | identical in C |
|---|---|---|---|
| `SLUS_014.64` | 2,237 | 1,507 | **1,491 / 1,507** |

Game code is everything below `0x80096904`; above that are Sony's PsyQ libraries.
16 of the 1,507 game functions were hand-written assembly in the original (GTE math, task switching):
they have no C to recover and stay assembly, so the C count can reach 1,491.
Disc used: the single `.bin`, sha1 `319c17b8e5dcd05d73804fcd74f42a9feb814333`.

## What's here

- `split-starts.txt` — 24 function starts the splitter cannot see on its own (leaf functions glued after a `jr ra`).
- `decomp/` — one `<function>.c` per matched function, `matched.tsv` (name, size in words, flags), `m2c_macros.h`.
- `psxkit/`, `bin/psx-kit` — the toolkit: read the disc, split the executable into assembly (splat),
  rebuild it and prove the rebuild is byte-identical, then compile each C file and compare word by word.
- `tools/` — the matching workflow: clean up m2c drafts (`fix_drafts.py`, `fix_fields.py`, `fix_compile.py`),
  find register-only near misses (`near_regs.py`), set up and run decomp-permuter (`permute_setup.py`,
  `permute_night.sh`), one folder per piece for hand work (`ai_prep.py`, `ai_next.sh`, `ai_check.sh`,
  `ai_collect.py`), and keep a matched piece small (`save_matched.py`).
  - `strict_syms.py` — checks that every call and every global in a matched piece points to the same address as in the original.

## Compiler

The game was built with **GCC 2.95.2 for PS1**, `-O2 -G0` (a few functions `-G8`), assembled through
[maspsx](https://github.com/mkst/maspsx) with `--dont-expand-li`. Some functions only match with `llvm-mc`
as the assembler (GNU as 2.6 adds a nop before some `mult` that Sony's assembler did not); `matched.tsv` says which.

## Check it yourself

Needs Linux, Python ≥ 3.11, `clang`/`llvm` (for `llvm-mc`), `git`, `curl`.

```bash
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt

TC=~/.local/share/decompnet/toolchains
mkdir -p $TC/gcc-2.95.2-psx
curl -L https://github.com/decompals/old-gcc/releases/download/0.17/gcc-2.95.2-psx.tar.gz | tar xz -C $TC/gcc-2.95.2-psx
git clone https://github.com/mkst/maspsx $TC/maspsx
# one-line fix for maspsx (a `lui` was taken for a load that uses $at, so a nop before `mult` went missing)
patch -d $TC/maspsx -p1 < maspsx-lui.patch

# split your disc (the work folder holds game bytes: keep it OUTSIDE the repo)
bin/psx-kit split "/path/to/Super Shot Soccer (USA).cue" --disc /SLUS_014.64 /tmp/sss_SLUS --starts split-starts.txt

# compile every C file and compare with the original
.venv/bin/python -m psxkit.batch /tmp/sss_SLUS decomp /tmp/check.tsv
# expected: 1491 MATCH of 1491 drafts

# stricter: also resolve every symbol and compare the full words (which function is called, which global is read)
.venv/bin/python tools/strict_syms.py /tmp/sss_SLUS decomp /tmp/strict.tsv
# expected: every piece STRICT-OK, 0 DIFF
```

`split` exits 0 only if its own rebuild of the executable has the same sha1 as the one on your disc,
so a different revision of the game is caught before any C is compared.
On the first `split` the toolkit downloads the public PsyQ signature list from
[ps1-recomp](https://github.com/PS1Recomp/ps1-recomp) into `.cache/` (ignored by git) to name Sony's library
functions; `--no-sony` skips it.

## What each piece is

[decomp/INDEX.md](decomp/INDEX.md) lists the pieces by area of the game (players, ball, match, graphics...) with a working name
and one line on what each does; the same line opens each file.
Inside the C the functions are called by those names; [decomp/symbol_addrs.txt](decomp/symbol_addrs.txt) gives the address of each name,
and the two checks below read it, so every piece is still compared with the original by address.

The 16 remaining functions were hand-written assembler in 1999 and cannot come out of a C compiler byte for byte.
[decomp/hand-written/](decomp/hand-written/) has each of them as readable C that does the same thing; they are a reading, not identical, and are not in the count above.

## How the C was written

Drafts by [m2c](https://github.com/matt-kempster/m2c), then automatic fixes, then
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter), then rewriting by hand with AI assistants.
Whatever the route, a piece enters `decomp/` only after it compiles to the identical words, checked again
after trimming, and it contains no inline assembly and no `#pragma`.

<!-- invented-lines -->
**11 of the 1,491 identical pieces hold invented lines**: lines that surely were not in the original source,
written only to steer the compiler to the same bytes (a store nobody reads, a variable in place of a plain number, a loop that runs once).
Each of these files says on top which lines they are and why, from what was measured:
[80064FF8](decomp/func_80064FF8.c) `shotfx_circling_wall_draw`, [8001BA48](decomp/func_8001BA48.c) `stadium_flags_init`, [80069A28](decomp/func_80069A28.c) `fx_ground_disc_draw`, [80039620](decomp/func_80039620.c) `throwin_take`, [80023104](decomp/func_80023104.c) `restart_foul_or_offside`, [80088F10](decomp/func_80088F10.c) `pause_team_settings_run`, [80014CB4](decomp/func_80014CB4.c) `match_load_task`, [8002A0DC](decomp/func_8002A0DC.c) `goal_scene_score_draw`, [80083E10](decomp/func_80083E10.c) `keeper_save_run`, [8002090C](decomp/func_8002090C.c) `match_flow_task`, [80060110](decomp/func_80060110.c) `shotfx_debris_burst_draw`.
<!-- /invented-lines -->

## Not affiliated

Not affiliated with or endorsed by Tecmo / Koei Tecmo or Sony. Super Shot Soccer is a trademark of its owners.
