/* goal_scene_pieces_move - Moves the 3D pieces of the goal scene through its steps: spiral in, line up in a row, fly away, and bring down the two side pieces; it says when each step is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct GsCOORDINATE2 {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct GsCOORDINATE2 *super;
    struct GsCOORDINATE2 *sub;
} GsCOORDINATE2;
typedef struct {
    s16 ang;
    s32 x, y, z;
    s32 tx, ty, tz;
    s32 r;
    s32 dz;
    s32 cnt;
} Src28;
extern GsCOORDINATE2 D_80102EB8[];
extern Src28 D_801046D0[];
extern u8 D_800F0FA7;
s32 rsin(s32);
s32 rcos_v3(s32);
s32 ratan2_v4(s32, s32);
s32 SquareRoot0_v3(s32);
s32 func_80075D48(s32, s32);

s32 func_8008B5D0(u32 arg0) {
    s32 ret = -1;
    s32 i;
    s16 a;
    s32 dx, dy;

    switch (arg0) {
    case 0:
        a = 0;
        for (i = 0; i < 4; i++) {
            D_801046D0[i].ang = a;
            D_801046D0[i].r = 0x440000;
            D_801046D0[i].x = func_80075D48(rsin(D_801046D0[i].ang), D_801046D0[i].r);
            D_801046D0[i].y = func_80075D48(rcos_v3(D_801046D0[i].ang), D_801046D0[i].r);
            D_801046D0[i].z = 0xE00000;
            a -= 0x400;
        }
        for (i = 0; i < 16; i++) {
            D_80102EB8[i].coord.t[0] = D_801046D0[0].x >> 12;
            D_80102EB8[i].coord.t[1] = D_801046D0[0].y >> 12;
            D_80102EB8[i].coord.t[2] = D_801046D0[0].z >> 12;
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            D_801046D0[i].ang += 0xAA;
            D_801046D0[i].r -= 0x19999;
            if (D_801046D0[i].r > 0) {
                D_801046D0[i].x = func_80075D48(rsin(D_801046D0[i].ang), D_801046D0[i].r);
                D_801046D0[i].y = func_80075D48(rcos_v3(D_801046D0[i].ang), D_801046D0[i].r);
            } else {
                D_801046D0[i].r = 0;
                ret = 0;
                D_801046D0[i].x = func_80075D48(rsin(D_801046D0[i].ang), D_801046D0[i].r);
                D_801046D0[i].y = func_80075D48(rcos_v3(D_801046D0[i].ang), D_801046D0[i].r);
            }
        }
        break;
    case 2:
        D_801046D0[0].tx = 0x150000;
        D_801046D0[0].ty = 0;
        D_801046D0[1].tx = 0x70000;
        D_801046D0[1].ty = 0;
        D_801046D0[2].tx = -0x70000;
        D_801046D0[2].ty = 0;
        D_801046D0[3].tx = -0x150000;
        D_801046D0[3].ty = 0;
        for (i = 0; i < 4; i++) {
            dx = D_801046D0[i].tx - D_801046D0[i].x;
            dy = D_801046D0[i].ty - D_801046D0[i].y;
            D_801046D0[i].ang = ratan2_v4(dx, dy);
            dx >>= 12;
            dy >>= 12;
            D_801046D0[i].r = (SquareRoot0_v3(dx * dx + dy * dy) << 12) / 15;
            D_801046D0[i].cnt = 15;
        }
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            if (D_801046D0[i].cnt == 0) {
                D_801046D0[i].x = D_801046D0[i].tx;
                D_801046D0[i].y = D_801046D0[i].ty;
                D_801046D0[i].r = (0x1500000 - D_801046D0[i].z) / 20;
                D_801046D0[i].cnt = 20;
                D_801046D0[i].dz = 0x19999;
                ret = 0;
            } else {
                D_801046D0[i].cnt--;
                D_801046D0[i].x += func_80075D48(rsin(D_801046D0[i].ang), D_801046D0[i].r);
                D_801046D0[i].y += func_80075D48(rcos_v3(D_801046D0[i].ang), D_801046D0[i].r);
            }
        }
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            if (D_801046D0[i].cnt == 0) {
                ret = 0;
            } else {
                D_801046D0[i].cnt--;
                D_801046D0[i].z += D_801046D0[i].r;
                D_801046D0[i].y += D_801046D0[i].dz;
                D_801046D0[i].dz -= 0x3A83;
            }
        }
        break;
    case 5:
        if (D_800F0FA7 == 0) {
            D_80102EB8[16].coord.t[0] = 0x400;
            D_80102EB8[17].coord.t[0] = -0x400;
        } else {
            D_80102EB8[16].coord.t[0] = -0x400;
            D_80102EB8[17].coord.t[0] = 0x400;
        }
        D_80102EB8[16].coord.t[1] = -0x600;
        D_80102EB8[16].coord.t[2] = -0x1400;
        D_80102EB8[17].coord.t[1] = -0x600;
        D_80102EB8[17].coord.t[2] = -0x1400;
        break;
    case 6:
        if (D_80102EB8[16].coord.t[1] < -0x300) {
            D_80102EB8[16].coord.t[1] += 0x10;
            D_80102EB8[17].coord.t[1] += 0x10;
        } else {
            ret = 0;
        }
        break;
    case 7:
        a = 0x300;
        for (i = 0; i < 4; i++) {
            D_801046D0[i].ang = a;
            D_801046D0[i].r = 0x440000;
            D_801046D0[i].x = func_80075D48(rsin(D_801046D0[i].ang), D_801046D0[i].r);
            D_801046D0[i].y = func_80075D48(rcos_v3(D_801046D0[i].ang), D_801046D0[i].r);
            D_801046D0[i].z = 0x800000;
            a -= 0x200;
        }
        for (i = 0; i < 16; i++) {
            D_80102EB8[i].coord.t[0] = D_801046D0[0].x >> 12;
            D_80102EB8[i].coord.t[1] = D_801046D0[0].y >> 12;
            D_80102EB8[i].coord.t[2] = D_801046D0[0].z >> 12;
        }
        break;
    case 8:
        for (i = 0; i < 4; i++) {
            if (D_801046D0[i].cnt == 0) {
                ret = 0;
            } else {
                D_801046D0[i].cnt--;
                D_801046D0[i].y += D_801046D0[i].dz;
                D_801046D0[i].dz -= 0x19999;
            }
        }
        break;
    case 9:
        D_80102EB8[16].coord.t[0] = 0x4B0;
        D_80102EB8[16].coord.t[1] = -0x28A;
        D_80102EB8[16].coord.t[2] = -0x384;
        D_80102EB8[17].coord.t[0] = -0x4B0;
        D_80102EB8[17].coord.t[1] = -0x28A;
        D_80102EB8[17].coord.t[2] = -0x384;
        break;
    }
    return ret;
}
