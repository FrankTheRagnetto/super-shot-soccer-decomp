/* flag_cloth_wave - Bends the cloth of one stadium flag into a ripple by moving its corner points in and out along a wave. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 a; s16 b; } Pair;
typedef struct { s16 x; s16 y; s16 z; s16 pad; } Vtx;

extern Pair D_800D09E0[];
extern u8 D_800D0A4C[][2];
extern Vtx *D_800FA600[];

int rsin();
int func_80075D48();

void func_8001BE50(u16 arg0, u16 arg1) {
    u16 idx;
    u16 g;
    s16 t0;
    s16 t1;
    s16 angle;
    s16 len;
    s16 v;
    s16 i;
    s32 step;
    Vtx *q;

    idx = arg1 >> 3;
    angle = D_800D09E0[idx].a;
    arg1 &= 7;
    g = 8 - arg1;
    t0 = D_800D09E0[idx].b * g;
    t1 = D_800D09E0[idx + 1].b * arg1;
    step = (t0 + t1) / 8;
    len = 13;
    for (i = 0; i < 8; i++) {
        len += step;
        v = func_80075D48(rsin(angle), len);
        angle -= 0xE3;
        q = D_800FA600[arg0] + D_800D0A4C[i][0];
        q->z = v;
        q = D_800FA600[arg0] + D_800D0A4C[i][1];
        q->z = v;
    }
}
