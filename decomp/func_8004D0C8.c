/* ball_deflect_off_player - The ball bounces off a player (a block or a parry) and becomes free; it flies off much harder if that player's team has special kind 0x15 running. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef short s16; typedef int s32;
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern u8 D_800FC374[][3];
void ball_touch_record(s32, u8, s32, s32);
void ball_knock_away(s32, s32, s32);
void ball_deflect_half_speed(s32);
void match_event_push(s32, u8, s32);

void ball_deflect_off_player(s32 arg0, u8 arg1, s16 arg2, u8 arg3) {
    s32 var_a2;
    s32 t;

    D_800F7C71 = arg1;
    ball_touch_record(arg0, arg1, 7, 3);
    D_800F0F42 = 0x17;
    D_800F0EE5 = 0x17;
    if (arg3 == 0) {
        var_a2 = 0x14000;
        t = arg1 < 11;
        t ^= 1;
        if (D_800FC374[t][0] == 0x15) {
            var_a2 = 0x32000;
        }
        ball_knock_away(arg2, var_a2, var_a2);
        match_event_push(7, arg1, 0);
    } else {
        ball_deflect_half_speed(arg2);
        match_event_push(6, arg1, 0);
    }
}
