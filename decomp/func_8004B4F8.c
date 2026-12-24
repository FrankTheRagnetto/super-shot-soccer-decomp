/* special_keeper_catch_timer - Ends the goalkeeper's catch-everything special (kind 30) after 5 seconds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void task_sleep(s32);
void special_shot_finish(u8);
void task_exit(void);

void special_keeper_catch_timer(u8 arg0) {
    s32 var_s0;

    var_s0 = 0x12B;
    do {
        task_sleep(1);
        var_s0 -= 1;
    } while (var_s0 >= 0);
    special_shot_finish(arg0);
    task_exit();
}
