/* ball_draw - Draws the ball, spinning and at its current size, together with its shadow on the ground, and notes where the ball is on screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad0[0x16];
    s32 x;
    s32 y;
    s32 z;
    u8 pad2[0xDC];
} Obj;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u8 b[0x18];
} Blk18;

typedef struct {
    u8 b[0x2000];
} Blk2000;

extern Obj D_800F7D28[];
extern u8 D_800D0C18[];
extern u8 D_800F0F41;
extern u8 D_800F0F40;
extern u8 D_800FA478[];
extern u8 D_800F9430[];
extern u8 D_800FBE18[];
extern Blk18 D_800E9840[];
extern Blk2000 D_800ECE78[];
extern u8 D_800FB4C0[];
extern u8 D_800ECDC2[];
extern s32 D_800F0FA8;

int func_80045FC8();
void func_80075EBC();
void ScaleMatrix_v3();
void RotMatrixYXZ_gte();
int func_80075F1C();
void func_80075ED8();
void func_8001EC38();
void func_80075DB8();
int func_80075E38();

#define SP0 ((void *)0x1F800000)
#define SP1 ((void *)0x1F800020)
#define SP2 ((void *)0x1F800040)

void func_8001AA68(s32 arg0) {
    VECTOR v;
    s32 r;
    Blk18 *p;
    Blk2000 *q;

    r = func_80045FC8();
    v.vy = 0;
    v.vx = D_800F7D28[23].x >> 12;
    v.vz = D_800F7D28[23].y >> 12;
    func_80075EBC(D_800D0C18, &v);
    if (D_800F0F41 < 0x17 && !(D_800F0F40 & 1)) {
        v.vy = -D_800F7D28[23].z >> 12;
    } else {
        v.vy = -((D_800F7D28[23].z + 0xF000) >> 12);
    }
    func_80075EBC(SP0, &v);
    v.vz = 0;
    v.vy = 0;
    v.vx = 0;
    func_80075EBC(SP1, &v);
    ScaleMatrix_v3(SP1, D_800FA478);
    RotMatrixYXZ_gte(D_800F9430, SP0);
    func_80075F1C(SP0, SP1, SP0);
    func_80075F1C(D_800FBE18, SP0, SP2);
    func_80075F1C(D_800FBE18, D_800D0C18, SP1);
    func_80075ED8(SP1);
    p = D_800E9840;
    q = &D_800ECE78[arg0];
    if (r == 1) {
        func_8001EC38(p, q, arg0, 0xB);
    }
    p++;
    func_80075ED8(SP2);
    if (r == 1) {
        func_8001EC38(p, q, arg0, 0xB);
    }
    func_80075DB8(SP2, D_800FB4C0);
    func_80075E38(D_800FB4C0, D_800ECDC2, D_800F0FA8);
}
