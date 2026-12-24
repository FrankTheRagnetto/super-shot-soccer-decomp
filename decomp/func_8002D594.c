/* replay_scrub_input - Left-over code never used by the game: would let a player wind a replay forward with Right or back with Left on the d-pad, one frame at a time while holding Cross. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef union { s16 v; struct { u8 a; u8 b; } c; } S;

extern S D_800FBE50;
extern s8 D_800FBE4D;
extern u8 D_800FC1D8;
extern u16 D_800F77BC[];
extern u16 D_800F0FA0[];

void replay_frame_show(S);
s32 replay_step_forward(void);
s32 replay_step_back(void);

void replay_show_current_again(void) {
    replay_frame_show(D_800FBE50);
}

s32 replay_step_back(void);

void replay_scrub_input(void) {
    u16 v;

    D_800FBE4D = 0;
    if (D_800F77BC[D_800FC1D8] & 0x40) {
        v = D_800F0FA0[D_800FC1D8];
    } else {
        v = D_800F77BC[D_800FC1D8];
    }
    if (v & 0x2000) {
        D_800FBE4D = 1;
        replay_step_forward();
    }
    if (v & 0x8000) {
        D_800FBE4D = -1;
        replay_step_back();
    }
    replay_frame_show(D_800FBE50);
}
