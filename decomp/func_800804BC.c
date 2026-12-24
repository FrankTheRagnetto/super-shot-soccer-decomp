/* kick_power_hold_frame - For one frame, if a human controls this player and is still holding the button of the kick he chose, adds one to the kick's power; then waits a frame. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad[0xBE];
    u8 cnt;
} Obj;

extern u16 D_800F7910[];
extern u16 D_800F77C4[];
extern u16 D_800F7D0C[];
extern u16 D_800F77BC[];
void task_sleep(s32);

void kick_power_hold_frame(Obj *arg0, u16 arg1) {
    u8 v;
    s32 i;

    if (arg0->flags & 4) {
        v = 0;
        i = (u8)arg0->flags & 3;
        switch (arg1) {
        case 1:
            v = D_800F7910[i];
            break;
        case 2:
            v = D_800F7910[i];
            break;
        case 3:
            v = D_800F77C4[i];
            break;
        case 4:
            v = D_800F7D0C[i];
            break;
        }
        if ((v & D_800F77BC[i]) > 0) {
            arg0->cnt++;
        }
    }
    task_sleep(1);
}
