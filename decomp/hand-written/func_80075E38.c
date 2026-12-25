/* point_project_to_screen - Turns a point seen by the camera into its position on the screen, with its depth. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. Only the first division traps on 0 in the original; its last instruction reads a stack word for nothing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, z; } ScreenPoint;

/* Perspective by hand: scale = depth / d, then x and y divided by it; the depth is kept in 4096ths.
   A point exactly at depth 0 gives (0, 0, 0). */
void point_project_to_screen(s32 *v, ScreenPoint *out, s32 d)
{
    s32 scale;

    if (v[2] == 0) {
        out->x = 0;
        out->y = 0;
        out->z = 0;
        return;
    }
    scale = v[2] / d;
    out->x = v[0] / scale;
    out->y = v[1] / scale;
    out->z = (u32)v[2] >> 12;
}
