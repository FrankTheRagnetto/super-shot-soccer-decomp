/* body_part_draw - Draws the polygons of one body part of a player with the game's fast hand-written 3D routine, picking one of two variants per polygon group. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void model_draw_triangles_gte(s32 *, void *, s32, void *);
void model_draw_quads_gte(s32 *, void *, s32, void *);

s32 *body_part_draw(void *arg0, void *arg1, void *arg2, s32 *arg3, s32 *arg4) {
    s32 n;
    s32 i;
    s32 *q;

    n = *arg3++;
    for (i = 0; i < n; i++) {
        q = &arg4[*arg3 >> 2];
        if (!(*q & 0x10000)) {
            model_draw_triangles_gte(q, arg1, 0xB, arg2);
        } else {
            model_draw_quads_gte(q, arg1, 0xB, arg2);
        }
        arg3++;
    }
    return arg3;
}
