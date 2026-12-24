/* player_kick_unowned_unused - Unused leftover: would make a player kick the ball with a preset strength without checking he has it; nothing in the game ever calls it. */
#include "m2c_macros.h"
extern char D_800E9624;
extern char D_800F0EE5;
extern char D_800F0F42;
extern unsigned char D_800F7C71;
void ball_touch_record(int, unsigned char, int, int);
void match_event_push(int, unsigned char, int);
void ball_kick_preset(int, int);
void player_kick_unowned_unused(int a0, unsigned char b, short c) {
    D_800F7C71 = b;
    ball_touch_record(a0, b, 0, 3);
    D_800F0F42 = 0x17;
    D_800F0EE5 = 0x17;
    D_800E9624 = 4;
    match_event_push(3, b, 0);
    ball_kick_preset(2, c);
}
