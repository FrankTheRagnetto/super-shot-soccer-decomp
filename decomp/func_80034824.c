/* player_auto_tackle_task - When a defender is close enough to the ball carrier and no button is pressed (or the computer decides), he lunges at the ball automatically; then he cannot tackle again for 8 frames. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void player_lunge_tackle(void *, u8);
void player_task_restart(u8);

void player_auto_tackle_task(void *arg0, u8 arg1) {
    player_lunge_tackle(arg0, arg1);
    M2C_FIELD(arg0, s8 *, 0xBD) = 8;
    player_task_restart(arg1);
}
