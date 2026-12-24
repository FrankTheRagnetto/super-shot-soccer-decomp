/* ball_move_step - Moves the ball one frame: curve, forward roll, up and down with gravity, bounce on the ground, slowing down. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u8 pad0[4];
    s16 ang;
    s16 dang;
    u8 pad8[0x10];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 g;
    s32 pad2C;
    s32 spd;
    s32 acc;
    u8 pad38[0x34];
    u16 timer;
    u8 pad6E[0x6A];
    s32 px;
    s32 py;
    s32 pz;
    u8 padE4[0x1C];
} Obj;

extern Obj D_800F7D28[];

s32 rsin(s32);
s32 rcos_v3(s32);
s32 func_80075D48(s32, s32);
void func_8002DEA0(void);

void func_8002DBE4(void) {
    if (D_800F7D28[23].timer != 0) {
        D_800F7D28[23].timer--;
    }
    D_800F7D28[23].px = D_800F7D28[23].x;
    D_800F7D28[23].py = D_800F7D28[23].y;
    D_800F7D28[23].pz = D_800F7D28[23].z;
    D_800F7D28[23].ang += D_800F7D28[23].dang;
    D_800F7D28[23].x -= func_80075D48(rsin(D_800F7D28[23].ang), D_800F7D28[23].spd);
    D_800F7D28[23].y -= func_80075D48(rcos_v3(D_800F7D28[23].ang), D_800F7D28[23].spd);
    D_800F7D28[23].z += D_800F7D28[23].vz;
    if (D_800F7D28[23].z > 0) {
        D_800F7D28[23].vz -= D_800F7D28[23].g;
    } else {
        func_8002DEA0();
        D_800F7D28[23].z = 0;
    }
    D_800F7D28[23].spd += D_800F7D28[23].acc;
    if (D_800F7D28[23].spd < 0) {
        D_800F7D28[23].acc = 0;
        D_800F7D28[23].spd = 0;
    }
}
