/* match_event_wait - Waits up to a number of frames for anything to happen in the match (pass, shot, foul, goal, ball out...) and remembers what it was. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u16 D_800FB58C;
u16 match_event_next(void);
void task_sleep(s32);

s32 match_event_wait(u8 arg0) {
    u16 i;
    u16 v;
    for (i = 0; i < arg0; i++) {
        v = match_event_next();
        if (v != 0) {
            D_800FB58C = v;
            return 1;
        }
        task_sleep(1);
    }
    return 0;
}
