/* player_shoot_basic - If the player has the ball he takes an ordinary shot (three kinds) and the match is told a shot happened. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern u8 D_800F0EE5;
extern u8 D_800E9624;

void ball_touch_record(s32, s32, s32, s32);
void match_event_push(s32, s32, s32);
void ball_shoot_charged(s32);
void ball_shoot_penalty(s32, s32);
void ball_shoot_with_stats(s32, s32);

void player_shoot_basic(s32 arg0, u8 arg1, s16 arg2, u16 arg3) {
    u8 id;

    id = D_800F0F42;
    if (id == arg1) {
        D_800F7C71 = id;
        ball_touch_record(arg0, id, 2, 0);
        D_800F0EE5 = D_800F0F42 = 0x17;
        D_800E9624 = 4;
        match_event_push(4, id, 0);
        switch (arg3) {
        case 0:
            ball_shoot_charged(id);
            break;
        case 1:
            ball_shoot_penalty(id, arg2);
            break;
        case 2:
            ball_shoot_with_stats(id, arg2);
            break;
        }
    }
}
