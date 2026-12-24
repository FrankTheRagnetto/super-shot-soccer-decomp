/* player_kick_unowned_unused - Unused leftover: would make a player kick the ball with a preset strength without checking he has it; nothing in the game ever calls it. */
#include "m2c_macros.h"
extern char D_800E9624;
extern char D_800F0EE5;
extern char D_800F0F42;
extern unsigned char D_800F7C71;
void func_8004EF9C(int, unsigned char, int, int);
void func_8002E9EC(int, unsigned char, int);
void func_80079EA0(int, int);
void func_8004C580(int a0, unsigned char b, short c) {
    D_800F7C71 = b;
    func_8004EF9C(a0, b, 0, 3);
    D_800F0F42 = 0x17;
    D_800F0EE5 = 0x17;
    D_800E9624 = 4;
    func_8002E9EC(3, b, 0);
    func_80079EA0(2, c);
}
