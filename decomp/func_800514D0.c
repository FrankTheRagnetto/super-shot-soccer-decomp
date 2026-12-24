/* special_fx_task_end - Last step of a special-shot effect task: turns the 3D stadium drawing back on and ends the task. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void special_fx_task_end(void) {
    stadium_draw_on();
    task_exit();
}
