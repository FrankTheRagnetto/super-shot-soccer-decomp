/* goal_scene_side_pieces_flatten - Puts the two rippling side pieces of the goal-scene 3D model back to flat and restarts their wave from the beginning. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u16 D_800DDAB8[];
extern u16 D_800DDABC[];
extern u16 D_800DDADC[2][16];
extern s32 D_80102CB0;
int ratan2_v4();
int rcos_v3();
int fixed_mul();

#define H(off) (*(u16 *)(p + (off)))

void goal_scene_side_pieces_flatten(void) {
    s32 i;
    u16 v;
    s32 p;
    u16 a, b;

    D_800DDAB8[0] = 0;
    D_800DDAB8[1] = 0;
    for (i = 0; i < 8; i++) {
        p = D_800DDABC[i] + D_80102CB0; H(0xA44) = 0;
        p = D_800DDABC[i] + D_80102CB0; H(0xAC4) = 0;
    }
    for (i = 0; i < 8; i++) {
        p = D_800DDABC[i + 8] + D_80102CB0; H(0xA44) = 0;
        p = D_800DDABC[i + 8] + D_80102CB0; H(0xAC4) = 0;
    }
    for (i = 0; i < 8; i++) {
        s32 dy, dx;
        p = D_800DDABC[i] + D_80102CB0; dy = H(0xA44);
        p = D_800DDABC[i + 1] + D_80102CB0; dy -= H(0xA44);
        p = D_800DDABC[i] + D_80102CB0; dx = H(0xA40);
        p = D_800DDABC[i + 1] + D_80102CB0; dx -= H(0xA40);
        v = fixed_mul(rcos_v3((s16)ratan2_v4(dy << 16, dx << 16)), 0xFFFF);
        p = D_800DDADC[0][i * 2] + D_80102CB0; H(0xBC8) = v;
        p = D_800DDADC[0][i * 2 + 1] + D_80102CB0; H(0xBC8) = v;
        p = D_800DDADC[0][i * 2] + D_80102CB0; H(0xCC8) = v;
        p = D_800DDADC[0][i * 2 + 1] + D_80102CB0; H(0xCC8) = v;
        p = D_800DDADC[1][i * 2] + D_80102CB0; H(0xBC8) = v;
        p = D_800DDADC[1][i * 2 + 1] + D_80102CB0; H(0xBC8) = v;
        p = D_800DDADC[1][i * 2] + D_80102CB0; H(0xCC8) = v;
        p = D_800DDADC[1][i * 2 + 1] + D_80102CB0; H(0xCC8) = v;
    }
}
