/* ambient_stop_crowd - Fades the crowd noise out over two seconds and stops the crowd reaction job, at the end of a period or match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void ambient_stop_crowd(void) {
    ambient_fade_to(0, 0, 0x78);
    ambient_fade_to(1, 0, 0x78);
    ambient_stop(3);
    ambient_stop(6);
    task_kill(8);
}
