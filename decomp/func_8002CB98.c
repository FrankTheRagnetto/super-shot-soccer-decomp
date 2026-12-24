/* match_freeze - Freezes the match for the pause menu or an action replay: stops the clock and all match jobs and remembers the game mode. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800ECDF8, D_800F7852, D_800FBE75, D_800FC1C4;
void task_pause(s32);
void match_pause_object_tasks(void);
void match_state_save(void);

void match_freeze(void) {
    D_800F7852 = 1;
    D_800FBE75 = 1;
    D_800FC1C4 = D_800ECDF8;
    D_800ECDF8 = 0;
    task_pause(2);
    task_pause(3);
    task_pause(0xC);
    task_pause(0xD);
    task_pause(5);
    task_pause(0xE);
    task_pause(0xF);
    match_pause_object_tasks();
    task_pause(9);
    match_state_save();
}
