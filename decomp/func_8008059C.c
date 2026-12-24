/* keeper_wait_anim_or_kick_choice - While the goalkeeper holds the ball, waits a given number of frames (or until his current move ends) but stops at once if the player has chosen how to release the ball, and returns that choice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80102BA8;
void task_sleep(s32);

u8 keeper_wait_anim_or_kick_choice(u8 *arg0, s32 arg1, u16 arg2) {
    u8 r;
    u16 i;

    if (arg2 != 0) {
        for (i = 0; i < arg2; i++) {
            if ((r = D_80102BA8) != 0) {
                break;
            }
            task_sleep(1);
        }
    } else {
        while (!(arg0[0x70] & 0x80)) {
            if ((r = D_80102BA8) != 0) {
                break;
            }
            task_sleep(1);
        }
    }
    return r;
}
