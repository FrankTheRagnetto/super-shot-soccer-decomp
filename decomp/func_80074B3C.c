/* model_texture_retarget_unused - Would change a loaded 3D model so that it takes its pictures and colours from another place in video memory, but nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0xC]; u8 u0, v0; u16 clut; u8 p1[4]; u8 u1, v1; u16 tpage; u8 p2[4]; u8 u2, v2; u16 pd; u8 p3[4]; u8 u3, v3; } Prim;
#define Q ((Prim *)q)
typedef struct { u16 n; s16 type; } Hdr;
typedef struct { s32 a, b; s32 *tmd; } Mdl;

void model_texture_retarget_unused(Mdl *m, s16 du, s16 a, s16 b) {
    s32 *base;
    s32 *p;
    s32 i, j, n, k;
    s32 cnt, c;
    u8 *q;

    p = m->tmd;
    base = p;
    p += 3;
    n = *p++;
    for (i = 0; i < n; i++) {
        k = *p++;
        for (j = 0; j < k; j++) {
            s32 type;
            q = (u8 *)(base + (*p++ >> 2));
            type = ((Hdr *)q)->type;
            cnt = ((Hdr *)q)->n & 0xFFF;
            q += 4;
            if (type == 0) {
                for (c = 0; c < cnt; c++) {
                    Prim *r = Q;
                    r->u0 += du;
                    r->u1 += du;
                    r->u2 += du;
                    r->tpage = (r->tpage & 0xFFE0) | (b & 0x1F);
                    r->clut = (r->clut & 0xFFC0) | (a & 0x3F);
                    r = (Prim *)(q + 0x20);
                    r->u0 += du;
                    r->u1 += du;
                    r->u2 += du;
                    r->tpage = (r->tpage & 0xFFE0) | (b & 0x1F);
                    r->clut = ((u16)(r->clut + a) & 0xFFC0) | (a & 0x3F);
                    q += 0x58;
                }
            } else if (type == 1) {
                for (c = 0; c < cnt; c++) {
                    Prim *r = Q;
                    r->u0 += du;
                    r->u1 += du;
                    r->u2 += du;
                    r->u3 += du;
                    r->tpage = (r->tpage & 0xFFE0) | (b & 0x1F);
                    r->clut = (r->clut & 0xFFC0) | (a & 0x3F);
                    r = (Prim *)(q + 0x28);
                    r->u0 += du;
                    r->u1 += du;
                    r->u2 += du;
                    r->u3 += du;
                    r->tpage = (r->tpage & 0xFFE0) | (b & 0x1F);
                    r->clut = (r->clut & 0xFFC0) | (a & 0x3F);
                    q += 0x70;
                }
            }
        }
    }
}
