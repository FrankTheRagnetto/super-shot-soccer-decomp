/* model_kit_texture_set - Changes which picture and colours the shirt polygons of a player model use, so the second team's players wear their own kit instead of the first team's. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0xE]; u16 clut; u8 p1[6]; u16 tpage; } Prim;
typedef struct { u16 n; s16 type; } Hdr;
typedef struct { s32 a, b; s32 *tmd; } Mdl;

void model_kit_texture_set(Mdl *m, s16 a, s16 b) {
    s32 *base;
    s32 *p;
    s32 i, j, n, k;
    s32 cnt, c;
    u8 *q;
    Prim *r;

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
                    if (((Prim *)q)->clut == 0x6418) {
                        r = (Prim *)(q + 0x20);
                        ((Prim *)q)->clut = (((Prim *)q)->clut & 0xFFC0) | a;
                        r->clut = (r->clut & 0xFFC0) | a;
                    } else if ((((Prim *)q)->clut & 0x3F) == 0x18) {
                        r = (Prim *)(q + 0x20);
                        ((Prim *)q)->clut = (((Prim *)q)->clut & 0xFFC0) | a;
                        ((Prim *)q)->tpage = (((Prim *)q)->tpage & 0xFFE0) | b;
                        r->tpage = (r->tpage & 0xFFE0) | b;
                        r->clut = (r->clut & 0xFFC0) | a;
                    }
                    q += 0x58;
                }
            } else if (type == 1) {
                for (c = 0; c < cnt; c++) {
                    if (((Prim *)q)->clut == 0x6418) {
                        r = (Prim *)(q + 0x28);
                        ((Prim *)q)->clut = (((Prim *)q)->clut & 0xFFC0) | a;
                        r->clut = (r->clut & 0xFFC0) | a;
                    } else if ((((Prim *)q)->clut & 0x3F) == 0x18) {
                        r = (Prim *)(q + 0x28);
                        ((Prim *)q)->clut = (((Prim *)q)->clut & 0xFFC0) | a;
                        ((Prim *)q)->tpage = (((Prim *)q)->tpage & 0xFFE0) | b;
                        r->tpage = (r->tpage & 0xFFE0) | b;
                        r->clut = (r->clut & 0xFFC0) | a;
                    }
                    q += 0x70;
                }
            }
        }
    }
}
