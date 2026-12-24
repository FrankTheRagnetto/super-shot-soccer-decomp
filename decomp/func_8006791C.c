/* shotfx_piece_init_at_player - Places a 3D piece of special-shot effect kind 27 on the shooter's spot, at a height from a table, with a random spin, and sets its start frame. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x44];
    s16 x;
    s16 y;
    s16 z;
} Obj;
typedef struct {
    u8 pad0[0x18];
    s32 x;
    s32 z;
    u8 pad20[0xE0];
} TblA;
typedef struct {
    s32 a;
    s32 b;
    s32 y;
    s32 c;
    s32 d;
} TblB;
typedef struct {
    u8 pad0[0x1C];
    MATRIX mat;
    s16 rot[3];
    u8 pad42[0x86];
    s16 C8;
    u8 CA;
    u8 CB;
} Obj2;
extern TblA D_800F7D28[];
extern TblB D_800D4FCC[];
void func_800A0F88(void *, s32, s32);
s32 func_80075088(void);

void func_8006791C(Obj2 *arg0, s16 arg1, u8 arg2) {
    TblA *a;
    TblB *b;
    s32 i;

    arg0->C8 = arg1;
    a = &D_800F7D28[arg0->CB];
    b = &D_800D4FCC[arg2];
    ((Obj *)arg0)->x = a->x >> 12;
    ((Obj *)arg0)->y = -b->y >> 12;
    ((Obj *)arg0)->z = a->z >> 12;
    func_800A0F88(&arg0->mat, 0, 0x20);
    for (i = 2; i >= 0; i--) {
        arg0->mat.m[i][i] = 0x1000;
    }
    for (i = 0; i < 3; i++) {
        arg0->rot[i] = func_80075088() & 0xFFF;
    }
}
