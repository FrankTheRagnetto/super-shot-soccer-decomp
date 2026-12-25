/* model_draw_triangles_gte - Draws the textured triangles of a 3D model part, skipping those turned away from the camera, and sorts them by distance. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. The original loads the next triangle's corners while the chip is still busy with this one; the order below is the plain one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;   /* rotation 3x3 (4096 = 1.0), then position */
/* The console's 3D chip (GTE, coprocessor 2) has no C syntax: Sony's SDK gives one macro per instruction (inline_c.h).
   The names below are those macros; each stands for exactly one instruction of the original. */
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u32 tag; u32 colour_code; u32 xy0, uv0_clut, xy1, uv1_page, xy2, uv2; } POLY_FT3;   /* 0x20 bytes */
typedef struct { POLY_FT3 prim[2]; SVECTOR v[3]; } Tri;                                          /* 0x58 bytes: one copy per screen buffer */
typedef struct { u16 count; u16 pad; Tri tri[1]; } TriList;

/* Draws the textured triangles of one model part. For each: project its 3 corners, skip it if it faces away
   or leaves the screen, write the screen corners into its ready-made drawing record and link the record
   into the depth-sorted list (ordering table) at its average depth. */
void model_draw_triangles_gte(TriList *list, u32 *ot, s32 shift, s32 second_buffer)
{
    s32 n = list->count;
    Tri *t = list->tri;
    POLY_FT3 *p;
    s32 facing, flags, otz;
    u32 *slot;

    shift = 14 - shift;
    do {
        p = &t->prim[second_buffer ? 1 : 0];
        gte_ldv3(&t->v[0], &t->v[1], &t->v[2]);
        gte_rtpt();                      /* rotate, translate, perspective: three points */
        gte_stflg(&flags);
        gte_nclip();                     /* which way the triangle faces */
        gte_stopz(&facing);
        if (facing > 0 && (flags & 0x60000) == 0) {
            gte_stsxy3(&p->xy0, &p->xy1, &p->xy2);
            gte_avsz3();                 /* average depth of the three corners */
            gte_stotz(&otz);
            slot = &ot[otz >> shift];
            p->tag = *slot | 0x07000000; /* addPrim: 7 words, next = what was there */
            *slot = (u32)p & 0xFFFFFF;
        }
        t++;
    } while (--n != 0);
}
