/* matrix_position_get - Reads from a 3D object's placement the point where it stands as seen by the camera, ready to be turned into a screen position. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces.  */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;   /* rotation 3x3 (4096 = 1.0), then position */

/* For each axis: the sum of that column of the rotation, plus the position scaled by 4096, minus 4096. */
void matrix_position_get(MATRIX *m, s32 *out)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i] = m->m[0][i] + m->m[1][i] + m->m[2][i] + (m->t[i] << 12) - 0x1000;
    }
}
