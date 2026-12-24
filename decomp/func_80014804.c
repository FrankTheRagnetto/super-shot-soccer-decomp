/* task_kill_all - Stops every one of the 40 background tasks at once. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void task_kill_all(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        task_kill(var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x28);
}

extern s32 D_800D079C;

s32 task_stack_table_end_get(void) {
    return D_800D079C - 0x400;
}
