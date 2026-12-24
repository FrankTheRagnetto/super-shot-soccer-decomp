/* fx_piece_reset_0x5A - Prepares a second 3D piece of special-shot effect kind 8: sets its start frame, clears two counters and straightens its rotation. */
typedef int s32; typedef short s16; typedef unsigned short u16;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { char pad[0x24]; MATRIX mat; char pad2[0x12]; s16 a; s16 b; u16 c; } O;
void func_800A0F88(void *, s32, s32);
void func_8006E4EC(O *arg0, u16 arg1) {
    s32 i;
    arg0->c = arg1;
    arg0->a = 0;
    arg0->b = 0;
    func_800A0F88(&arg0->mat, 0, 0x20);
    for (i = 0; i < 3; i++) {
        arg0->mat.m[i][i] = 0x1000;
    }
}
