/* model_clut_replace - Goes through all the polygons of a 3D model and swaps one colour palette for another, used to give players their own skin and hair colours. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u8 p0[0xE]; u16 c; u8 p1[0x10]; } HalfA;
typedef struct { HalfA h0; HalfA h1; u8 pad[0x18]; } ElemA;
typedef struct { u8 p0[0xE]; u16 c; u8 p1[0x18]; } HalfB;
typedef struct { HalfB h0; HalfB h1; u8 pad[0x20]; } ElemB;
typedef struct { u16 cnt; s16 flags; } Hdr;
typedef struct { u8 pad[8]; s32 *data; } Model;

void model_clut_replace(Model *arg0, u16 arg1, u16 arg2) {
    s32 *base;
    s32 *p;
    s32 ngrp;
    s32 n;
    s32 i;
    s32 j;
    s32 cnt;
    s32 fl;
    s32 k;
    u8 *e;
    HalfA *qa;

    p = arg0->data;
    base = p;
    p += 3;
    ngrp = *p++;
    for (i = 0; i < ngrp; i++) {
        n = *p++;
        for (j = 0; j < n; j++) {
            e = (u8 *)&base[*p++ >> 2];
            fl = ((Hdr *)e)->flags;
            cnt = ((Hdr *)e)->cnt & 0xFFF;
            e += sizeof(Hdr);
            if (fl == 0) {
                if (cnt != 0) {
                    k = cnt;
                loop_a:
                    if (arg1 == ((ElemA *)e)->h0.c) {
                        ((ElemA *)e)->h0.c = arg2;
                    }
                    qa = &((ElemA *)e)->h1;
                    if (arg1 == qa->c) {
                        qa->c = arg2;
                    }
                    k--;
                    e += sizeof(ElemA);
                    if (k != 0) goto loop_a;
                }
            } else if (fl == 1) {
                if (cnt != 0) {
                    k = cnt;
                loop_b:
                    if (arg1 == ((ElemB *)e)->h0.c) {
                        ((ElemB *)e)->h0.c = arg2;
                    }
                    qa = (HalfA *)&((ElemB *)e)->h1;
                    if (arg1 == qa->c) {
                        qa->c = arg2;
                    }
                    k--;
                    e += sizeof(ElemB);
                    if (k != 0) goto loop_b;
                }
            }
        }
    }
}
