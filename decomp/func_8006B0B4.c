/* fx_piece_reset_0x90 - Prepares a 3D piece of special-shot effect kind 27: puts its rotation back to straight and sets the frame its clock starts from. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { u8 pad[0x18]; MATRIX mat; u8 pad2[0x90 - 0x38]; u16 f90; } A;
void memset(void *, s32, s32);

void fx_piece_reset_0x90(A *arg0, u16 arg1) {
    s32 i;
    s32 one;
    memset(&arg0->mat, 0, sizeof(MATRIX));
    one = 0x1000;
    for (i = 2; i >= 0; i--) {
        arg0->mat.m[i][i] = one;
    }
    arg0->f90 = arg1;
}
