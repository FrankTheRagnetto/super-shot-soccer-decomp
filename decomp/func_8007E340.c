/* shot_aftertouch_bend - After a curling shot, lets the shooter bend the ball once, left or right, by pushing the d-pad away from where it pointed at the kick, for half the flight. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    s32 state;
    s32 timer;
    u16 pad8;
    u16 idx;
    s16 angle;
    u16 speed;
} T;

extern T D_801029C8;
extern s16 D_800F0E98[];
extern u16 D_800F942E;
u16 angle_diff(s16, s16);

void shot_aftertouch_bend(void) {
    s16 temp_s0;

    if (D_801029C8.timer > 0) {
        D_801029C8.timer--;
    }
    switch (D_801029C8.state) {
    case 1:
        temp_s0 = D_800F0E98[D_801029C8.idx];
        if (temp_s0 < 0) {
            D_801029C8.state = 1;
            return;
        }
        if (angle_diff(D_801029C8.angle, temp_s0) >= 0x200) {
            if (!((temp_s0 - D_801029C8.angle) & 0x800)) {
                D_801029C8.state = 2;
                D_800F942E = D_801029C8.speed;
                return;
            }
            D_801029C8.state = 3;
            D_800F942E = -D_801029C8.speed;
            return;
        }
        break;
    case 2:
    case 3:
        if (D_801029C8.timer == 0) {
            D_801029C8.state = 4;
        }
        break;
    case 4:
        D_800F942E = 0;
        break;
    }
}
