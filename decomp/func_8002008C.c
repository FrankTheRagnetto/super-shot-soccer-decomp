/* object_screen_pos_get - Gives where an object is on the screen (x, y, depth); the special-shot effects use it to place their effects on the ball. */
typedef int s32; typedef short s16; typedef unsigned char u8;
typedef struct { s16 a, b, c; } T6;
extern T6 D_800ECD38[];
typedef struct { s32 x, y, z; } V;
typedef struct { char pad[0x18]; V pos; char pad2[0xDC]; } P;
T6 *object_screen_pos_get(u8 arg0) {
    return &D_800ECD38[arg0];
}
