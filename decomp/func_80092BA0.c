/* match_scene_task - Background job that plays a scripted match scene (kick-off, goal, period end, restarts) and then gives control back to the match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s16 D_800F9328;
extern s8 D_800FA4A6;
extern s8 D_8010C7B4;

void match_scene_script_run(void);
void task_exit(void);

void match_scene_task(void) {
    D_8010C7B4 = 1;
    match_scene_script_run();
    D_8010C7B4 = 0;
    D_800FA4A6 = 3;
    D_800F9328 = 0;
    task_exit();
}
