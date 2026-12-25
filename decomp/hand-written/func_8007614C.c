/* model_draw_quads_gte - Draws the textured four-sided faces of a 3D model part, skipping those turned away from the camera, and sorts them by distance. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. The original loads the next face's corners while the chip is still busy with this one; the order below is the plain one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;   /* rotation 3x3 (4096 = 1.0), then position */
/* The console's 3D chip (GTE, coprocessor 2) has no C syntax: Sony's SDK gives one macro per instruction (inline_c.h).
   The names below are those macros; each stands for exactly one instruction of the original. */
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u32 tag; u32 colour_code; u32 xy0, uv0_clut, xy1, uv1_page, xy2, uv2, xy3, uv3; } POLY_FT4;   /* 0x28 bytes */
typedef struct { POLY_FT4 prim[2]; SVECTOR v[4]; } Quad;                                                   /* 0x70 bytes: one copy per screen buffer */
typedef struct { u16 count; u16 pad; Quad quad[1]; } QuadList;

/* Draws the textured four-sided faces of one model part: as the triangles, with the 4th corner projected on its own. */
void model_draw_quads_gte(QuadList *list, u32 *ot, s32 shift, s32 second_buffer)
{
    s32 n = list->count;
    Quad *q = list->quad;
    POLY_FT4 *p;
    s32 facing, flags, otz;
    u32 *slot;

    shift = 14 - shift;
    do {
        p = &q->prim[second_buffer ? 1 : 0];
        gte_ldv3(&q->v[0], &q->v[1], &q->v[2]);
        gte_rtpt();
        gte_stflg(&flags);
        gte_nclip();
        gte_stopz(&facing);
        if (facing > 0 && (flags & 0x60000) == 0) {
            gte_stsxy3(&p->xy0, &p->xy1, &p->xy2);
            gte_ldv0(&q->v[3]);
            gte_rtps();                  /* the 4th corner */
            gte_stsxy(&p->xy3);
            gte_avsz4();
            gte_stotz(&otz);
            slot = &ot[otz >> shift];
            p->tag = *slot | 0x09000000; /* addPrim: 9 words */
            *slot = (u32)p & 0xFFFFFF;
        }
        q++;
    } while (--n != 0);
}
