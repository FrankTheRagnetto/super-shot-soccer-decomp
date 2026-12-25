# Super Shot Soccer, decompiled

![A football pitch made of squares, one for each function of the game](docs/pitch.svg)

This is the source code of **Super Shot Soccer** (Tecmo, 2002) for the first PlayStation, written again from the disc. You know the one: national teams, normal football, and then somebody charges a shot and the laws of physics leave the stadium.

It is not a remake and not a lookalike: compile it with the compiler of the time and you get **the same bytes that are on the disc**.

**The game is finished.** All 1,491 functions of the main program that were C are C again, and every one comes out identical. The other 16 were hand-written assembler, so there was no C to find. (The movie player and the memory card screens are two small separate programs: [not done](#finished-precisely).)

There is nothing of the game in here: no disc, no graphics, no sounds. You bring your own copy.

## What we found inside

- **33 kinds of special shot**, each with its own price on the power bar. One is a ball so heavy it bounces three times and then flattens whoever touches it.
- **One special stops time.** The ball becomes invisible, everybody else freezes and stares, and if it hits a frozen player it bounces off him.
- **Computer against computer is a dice roll.** Team strength plus a random number, highest wins. In the knockout rounds it's worse: a coin toss.
- **The crowd is a program of its own.** It goes quiet when a special starts charging, roars when it leaves, groans when it misses.
- **The developers' cheat is still in there:** fill both special bars, add goals, skip the clock. No button in the finished game reaches it, as far as we can see.
- **A 36th team that never opens.** The other three hidden teams unlock by winning the Cup, the League and the Knockout. This one stays locked, with every stat of every player set to the same number.
- **A goal replay you could wind back and forth with the d-pad.** Written, then never connected to anything.

We read all this in the code and in the tables of the program.

## What you can do with it

- **Read it.** 1,491 functions have a real name and a line that says what they do. Start from the [index](decomp/INDEX.md). No assembler needed.
- **Mod it.** Shots, teams, difficulty, the computer's brain: now you can see where each thing lives.
- **Build on it.** A port, a new team, a smarter goalkeeper, or just an answer to "how did they do that on a PS1?"

## The map of the game

| part | what it is | functions |
|---|---|---|
| Drawing | The stadium, the players, rain, fades, and the fireworks of every special shot. | 323 |
| Players | Running, dribbling, tackling, heading, diving. | 262 |
| The match | Kick-off, fouls, goals, referee, replays, the clock. | 188 |
| The computer's brain | How the other team decides, marks, presses and shoots. | 168 |
| The ball | Flight, bounce, curve, posts, who has it. | 152 |
| Small tools | Angles, vectors, random numbers. | 80 |
| Controller | Reading the pad and switching player. | 55 |
| Menus | Team choice, options, the tournament board. | 49 |
| Sound | The crowd, the whistle, music and effects. | 47 |
| Tournaments | Cup, League and Knockout: draws, points, who goes through. | 44 |
| Camera | Where the view sits, with an angle ready for each special shot. | 36 |
| Teams | Squads, line-ups, strength. | 35 |
| Disc | Finding and loading files. | 25 |
| Text | Fonts and words on screen. | 24 |
| Jobs | The little scheduler that runs everything in turns. | 11 |
| Memory card | Saving and loading a competition. | 4 |
| Start-up | The first steps after power-on. | 4 |

## "Finished", precisely

| the main program, `SLUS_014.64` | functions |
|---|---|
| identical, in C | **1,491** |
| hand-written assembler | **16** |
| **total** | **1,507** |

- **Identical, in C:** each function compiles to the same instructions, calling the same functions and reading the same addresses.
- **Hand-written assembler:** 3D maths and the switch between jobs. It stays as it is, but [decomp/hand-written/](decomp/hand-written/) has each one as readable C that does the same thing. A reading, not identical, and not in the first number.
- **Sony's library** (everything from `0x80096904` up) isn't the game's code and isn't counted.
- **Not done:** two small programs the disc loads apart, the movie player (9 functions) and the memory card screens (164).
- Same bytes doesn't mean same text. Names and comments are ours, and **11 functions hold lines we made up** only to convince the compiler. Each file says which and why: [shotfx_circling_wall_draw](decomp/func_80064FF8.c), [stadium_flags_init](decomp/func_8001BA48.c), [fx_ground_disc_draw](decomp/func_80069A28.c), [throwin_take](decomp/func_80039620.c), [restart_foul_or_offside](decomp/func_80023104.c), [pause_team_settings_run](decomp/func_80088F10.c), [match_load_task](decomp/func_80014CB4.c), [goal_scene_score_draw](decomp/func_8002A0DC.c), [keeper_save_run](decomp/func_80083E10.c), [match_flow_task](decomp/func_8002090C.c), [shotfx_debris_burst_draw](decomp/func_80060110.c).

## Check it yourself

One command, on Linux, with your own disc (USA version, SLUS-01464). It needs `python3`, `git`, `curl`, `patch`, `clang` and `llvm`.

```bash
git clone https://github.com/FrankTheRagnetto/super-shot-soccer-decomp
cd super-shot-soccer-decomp
./check.sh "/path/to/Super Shot Soccer (USA).cue"
```

It downloads the old compiler, takes the game apart from your disc (which is only read), compiles every file and compares it with the original. It ends like this:

```
TOTAL       1491 identical of 1491
ALL IDENTICAL
```

The disc we used (a single `.bin`) has sha1 `319c17b8e5dcd05d73804fcd74f42a9feb814333`.

## Where things are

- [decomp/INDEX.md](decomp/INDEX.md): every function by area of the game, with its name and what it does.
- `decomp/`: the C, one file per function. The first line says what it does. [symbol_addrs.txt](decomp/symbol_addrs.txt) says which address each name is.
- `check.sh`, `psxkit/`: the check, and our toolkit that opens the disc and rebuilds the program.
- `tools/`: the workshop. The scripts that cleaned the drafts, found the near misses and handed out the work.

For the curious: the game is GCC 2.95.2 `-O2`, Sony's assembler is imitated by maspsx, and `matched.tsv` has the exact recipe of every function.

## How it was done

Automatic drafts with [m2c](https://github.com/matt-kempster/m2c), a pile of small tools, [decomp-permuter](https://github.com/simonlindholm/decomp-permuter), and then AI agents rewriting the stubborn ones, function by function.
Nobody has to trust the AI, or us: a file gets in only when its bytes are identical, with no inline assembler. On the way we found a small bug in maspsx, and [the fix](https://github.com/mkst/maspsx/pull/167) is now part of it.

## Friends and neighbours

- **[Colin McRae Rally 2.0, decompiled](https://github.com/FrankTheRagnetto/colin-mcrae-rally-2-decomp):** our other one. Its rivals are neural networks, in a game from 2000.
- [maspsx](https://github.com/mkst/maspsx), [old-gcc](https://github.com/decompals/old-gcc), [splat](https://github.com/ethteck/splat): nothing here would exist without them.

Found something odd in the code, or made a mod? Open an issue, I want to see it.

*Not affiliated with or endorsed by Tecmo, Koei Tecmo or Sony. Super Shot Soccer is a trademark of its owners.*
