/* model_uv_shift_away - Shifts the texture coordinates of a loaded 3D effect model so it uses the away team's copy of its pictures. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u8 p0[0xE]; u16 a; u8 p1[6]; u16 b; u8 p2[8]; } HalfA;
typedef struct { HalfA h0; HalfA h1; u8 pad[0x18]; } ElemA;
typedef struct { u8 p0[0xE]; u16 a; u8 p1[6]; u16 b; u8 p2[0x10]; } HalfB;
typedef struct { HalfB h0; HalfB h1; u8 pad[0x20]; } ElemB;
typedef struct { u16 cnt; s16 flags; } Hdr;
typedef struct { u8 pad[8]; s32 *data; } Model;

void model_uv_shift_away(Model *arg0) {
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
    HalfB *qb;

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
            if (!(fl & 1)) {
                if (cnt != 0) {
                    k = cnt;
                loop_a:
                    k--;
                    qa = &((ElemA *)e)->h1;
                    ((ElemA *)e)->h0.b++;
                    ((ElemA *)e)->h0.a += 2;
                    e += sizeof(ElemA);
                    qa->b++;
                    qa->a += 2;
                    if (k != 0) goto loop_a;
                }
            } else {
                if (cnt != 0) {
                    k = cnt;
                loop_b:
                    k--;
                    qb = &((ElemB *)e)->h1;
                    ((ElemB *)e)->h0.b++;
                    ((ElemB *)e)->h0.a += 2;
                    e += sizeof(ElemB);
                    qb->b++;
                    qb->a += 2;
                    if (k != 0) goto loop_b;
                }
            }
        }
    }
}
