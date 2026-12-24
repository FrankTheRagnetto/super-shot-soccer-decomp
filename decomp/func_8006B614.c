/* fx14_flipbook_init - Prepares a small animated picture on the ground where the player stands, for special-shot kind 14: sets its place and start frame and rewinds it. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { char pad[0x18]; MATRIX mat; s16 x38; s16 x3A; s16 x3C; u16 x3E; char pad2[2]; u8 x42; u8 x43; } S;
typedef struct { u8 b[6]; } T;
typedef struct { char pad[0x18]; s32 x18; s32 x1C; char pad2[0xE0]; } P;
extern T D_800D5210[]; extern P D_800F7D28[];
u8 *func_80071C7C(u8); void func_800A0F88(void *, s32, s32);
void func_8006B614(S *arg0, u16 arg1, u8 arg2) {
    s32 i;
    s32 off = arg2 * 6;
    T *t = (T *)(off + (s32)D_800D5210);
    P *p = (P *)((arg0->x43 << 8) + (s32)D_800F7D28);
    s32 x, y;
    func_80071C7C(t->b[4]);
    x = p->x18;
    arg0->x38 = x >> 12;
    arg0->x3A = 0;
    y = p->x1C;
    arg0->x3E = arg1;
    arg0->x42 = 0;
    arg0->x3C = y >> 12;
    func_800A0F88(&arg0->mat, 0, 0x20);
    for (i = 0; i < 3; i++) {
        arg0->mat.m[i][i] = 0x1000;
    }
}
