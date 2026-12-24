/* goal_scene_side_pieces_wave - Makes the two side pieces of the goal-scene 3D model ripple like cloth in the wind, one step per frame, and adjusts their shading to match. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s16 D_800DDAB8[2];
extern u16 D_800DDABC[];
extern u16 D_800DDADC[2][16];
extern s32 D_80102CB0;
int rsin();
int rcos_v3();
int ratan2_v4();
int func_80075D48();

#define H(off) (*(u16 *)(p + (off)))

void func_8008A9BC(void) {
    s32 i;
    s16 ang;
    u16 v;
    s32 p;

    D_800DDAB8[0] += 0x100;
    ang = D_800DDAB8[0];
    D_800DDAB8[1] += 0x100;
    for (i = 0; i < 8; i++) {
        { s32 o = D_800DDABC[i] + 0xA44; p = D_80102CB0 + o; }
        *(s16 *)p = func_80075D48(rsin(ang), 0x100 - i * 32);
        { s32 o = D_800DDABC[i] + 0xAC4; p = D_80102CB0 + o; }
        *(s16 *)p = func_80075D48(rsin(ang), 0x100 - i * 32);
        ang += 0x100;
    }
    ang = D_800DDAB8[1];
    for (i = 8; i < 16; i++) {
        { s32 o = D_800DDABC[i] + 0xA44; p = D_80102CB0 + o; }
        *(s16 *)p = func_80075D48(rsin(ang), 0x100 - (i - 8) * 32);
        { s32 o = D_800DDABC[i] + 0xAC4; p = D_80102CB0 + o; }
        *(s16 *)p = func_80075D48(rsin(ang), 0x100 - (i - 8) * 32);
        ang += 0x100;
    }
    for (i = 0; i < 8; i++) {
        s32 dy, dx;
        p = D_800DDABC[i] + D_80102CB0; dy = H(0xA44);
        p = D_800DDABC[i + 1] + D_80102CB0; dy -= H(0xA44);
        p = D_800DDABC[i] + D_80102CB0; dx = H(0xA40);
        p = D_800DDABC[i + 1] + D_80102CB0; dx -= H(0xA40);
        ang = ratan2_v4(dy << 16, dx << 16);
        v = func_80075D48(rcos_v3(ang), 0xFFFF);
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
