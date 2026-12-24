/* replay_step_back - Moves the action replay one frame backward, saying when it has reached the start. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef union { s16 v; struct { u8 a; u8 b; } c; } S;

extern S D_800FBE50;
extern u16 D_800FBE58;

void func_8002D0D0(S);
s32 func_8002D524(void);

s32 func_8002D524(void) {
    if (D_800FBE50.c.b != D_800FBE58) {
        D_800FBE50.c.b--;
        if (D_800FBE50.c.b >= 0x79) {
            D_800FBE50.c.b = 0x77;
        }
        return 0;
    }
    return -1;
}

void func_8002D56C(void) {
    func_8002D0D0(D_800FBE50);
}

