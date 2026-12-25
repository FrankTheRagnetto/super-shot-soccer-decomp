/* gte_set_matrix - Loads a 3D object's rotation and position into the console's 3D chip before its shape is drawn. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. Same job as the SDK's SetRotMatrix + SetTransMatrix in one call. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;   /* rotation 3x3 (4096 = 1.0), then position */
/* The console's 3D chip (GTE, coprocessor 2) has no C syntax: Sony's SDK gives one macro per instruction (inline_c.h).
   The names below are those macros; each stands for exactly one instruction of the original. */

/* Loads the matrix into the 3D chip: rotation in its control registers 0-4, position in 5-7. */
void gte_set_matrix(MATRIX *m)
{
    gte_SetRotMatrix(m);     /* ctc2 x5: the 9 rotation values, two per register */
    gte_SetTransMatrix(m);   /* ctc2 x3: t[0], t[1], t[2] */
}
