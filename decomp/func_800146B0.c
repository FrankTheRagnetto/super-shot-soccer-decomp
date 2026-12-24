/* task_start_arg4 - Starts a background task and hands it four values to work with. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    s32 pad[4];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Slot;

extern Slot D_800F9598[];
extern u16 D_800F9594;
void task_setup(s32, s32);
void task_yield_to_scheduler(void);

void task_start_arg4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    D_800F9598[arg1].a = arg2;
    D_800F9598[arg1].b = arg3;
    D_800F9598[arg1].c = arg4;
    D_800F9598[arg1].d = arg5;
    task_setup(arg0, arg1);
    if (arg1 == D_800F9594) {
        task_yield_to_scheduler();
    }
}
