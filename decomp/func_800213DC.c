/* pass_receiver_lock - When a pass is played to a teammate, marks that teammate as his team's receiver and puts him in the "wait for the ball" action, out of the pad's control. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad2;
    u8 state;
    u8 rest[0xFC];
} Ent800F7D28;

extern Ent800F7D28 D_800F7D28[];
extern u8 D_8010285C;
extern u8 D_8010285D;

void pass_receiver_lock(s32 arg) {
    u8 arg0 = arg;

    if (arg0 < 11) {
        D_8010285C = arg0;
    } else {
        D_8010285D = arg0;
    }
    D_800F7D28[arg0].state = 6;
    D_800F7D28[arg0].flags &= 0xFFF8;
}
