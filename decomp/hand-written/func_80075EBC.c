/* matrix_set_translation - Sets the position part of a 3D object's placement, leaving its rotation alone. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces.  */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;   /* rotation 3x3 (4096 = 1.0), then position */

/* Copies a position into the matrix, leaving its rotation alone. */
void matrix_set_translation(MATRIX *m, s32 *pos)
{
    m->t[0] = pos[0];
    m->t[1] = pos[1];
    m->t[2] = pos[2];
}
