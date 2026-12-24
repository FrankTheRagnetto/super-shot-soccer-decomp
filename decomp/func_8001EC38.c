/* model_draw_prims - Draws a whole 3D model (the ball, its shadow and some player parts) by sending each polygon group to the drawing routine for its kind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

typedef void (*Fn8001EC38)(void *, void *, s32, s32, s32, s32, s32, s32);
extern Fn8001EC38 D_800D0960[];

typedef struct {
    s32 pad0;
    s32 pad4;
    s32 *base;
    s32 *list;
} Obj8001EC38;

void model_draw_prims(Obj8001EC38 *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 *list;
    s32 *base;
    s32 n;
    s32 i;
    s32 *p;
    s32 t;

    list = arg0->list;
    base = arg0->base;
    n = *list++;
    for (i = 0; i < n; i++) {
        p = base + (*list >> 2);
        t = ((s16 *)p)[1];
        t &= 0xF;
        if (t < 8) {
            D_800D0960[t](p, arg1, arg3, arg2, 0, 0, 0, 1);
        }
        list++;
    }
}
