/* matrix_compose_gte - Combines two 3D placements into one, for example the camera's with the ball's, using the console's 3D chip. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. Same job as the SDK's CompMatrix. The chip does the four multiplications (mvmva); here they are written out. As in the original, b's position is cut to 16 bits before it is rotated. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;   /* rotation 3x3 (4096 = 1.0), then position */

static s16 clamp16(s32 v) { return v < -0x8000 ? -0x8000 : v > 0x7FFF ? 0x7FFF : v; }

/* out = a followed by b: out's rotation is a.rotation x b.rotation, out's position is a.rotation x b.position + a.position. */
void matrix_compose_gte(MATRIX *a, MATRIX *b, MATRIX *out)
{
    s32 i, j;
    s16 r[3][3];
    s32 t[3];

    for (j = 0; j < 3; j++) {          /* one column of b at a time, as the original does */
        for (i = 0; i < 3; i++) {
            r[i][j] = clamp16((a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j]) >> 12);
        }
    }
    for (i = 0; i < 3; i++) {
        t[i] = ((a->m[i][0] * (s16)b->t[0] + a->m[i][1] * (s16)b->t[1] + a->m[i][2] * (s16)b->t[2]) >> 12) + a->t[i];
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out->m[i][j] = r[i][j];
        }
        out->t[i] = t[i];
    }
}
