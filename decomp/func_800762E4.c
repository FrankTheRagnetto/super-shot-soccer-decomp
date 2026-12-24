/* camera_mode_set - Switches the match camera to a mode; modes 0-2 are the three camera views the player picks in the pause menu, and start the normal following camera job. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_801028D2;
extern s8 D_80102974;
void camera_match_task(void);
void task_start_arg1(void (*)(void), s32, s32);
void stadium_flags_visibility_reset(void);

void camera_mode_set(u16 arg0, s32 arg1) {
    D_801028D2 = arg0;
    if (arg0 < 3) {
        task_start_arg1(camera_match_task, 5, arg1);
    }
    stadium_flags_visibility_reset();
    D_80102974 = 0;
}
