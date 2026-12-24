/* goal_net_bend - Bulges the goal net around the ball: the net point nearest the ball goes to the ball and the points around it are pulled part of the way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 unk00; u8 state; u8 pad02[0x12]; s16 x[18]; s16 y[18]; s16 z[18]; } St;
extern St D_801029E0;
extern s16 *D_80102B60[];
s16 func_8007F020(s16);
s16 func_8007F064(s16);
s16 func_8007F0A8(s16);
s16 func_8007F0D0(s16);
s16 func_8007F0F4(s16);
s16 func_8007F13C(s16);
s16 func_8007F184(s16);
s16 func_8007F200(s16);
s16 func_8007F248(s16);
s16 func_8007F28C(s16);
s16 func_8007F1B0(s32);
s16 func_8007F1DC(s32);
s16 func_8007F1F4(s32);
s16 func_8007F2C8(s16);

void func_8007F300(s32 x, s32 y, s32 z) {
    s16 v[9][3];
    s32 i;
    s16 cell;
    s16 ax;
    s16 a, b;
    s16 y0, y1, y2, z0, z1, z2;
    s16 *p, *q;

    for (i = 0; i < 9; i++) {
        v[i][0] = D_801029E0.x[i];
        v[i][1] = D_801029E0.y[i];
        v[i][2] = D_801029E0.z[i];
    }
    if (y > 0x145DC0) {
        cell = 0;
    } else if (y > -0x145DC0) {
        cell = 1;
    } else {
        cell = 2;
    }
    if (z <= 0x32845) {
        cell += 6;
    } else if (z <= 0xCA117) {
        cell += 3;
    }
    ax = __builtin_abs(x >> 12);
    a = func_8007F28C(ax);
    b = func_8007F2C8(ax);
    switch (cell) {
    case 0:
        y0 = -z >> 12;
        y1 = func_8007F184(y0);
        y2 = func_8007F1B0(y0);
        z0 = y >> 12;
        z1 = func_8007F020(z0);
        z2 = func_8007F064(z0);
        v[1][0] = a;
        v[4][0] = a;
        v[3][0] = a;
        v[2][0] = b;
        v[5][0] = b;
        v[8][0] = b;
        v[7][0] = b;
        v[6][0] = b;
        v[0][0] = ax;
        break;
    case 1:
        y0 = -z >> 12;
        y1 = func_8007F184(y0);
        y2 = func_8007F1B0(y0);
        z1 = y >> 12;
        z0 = func_8007F0A8(z1);
        z2 = func_8007F0D0(z1);
        v[0][0] = a;
        v[3][0] = a;
        v[4][0] = a;
        v[5][0] = a;
        v[2][0] = a;
        v[6][0] = b;
        v[7][0] = b;
        v[8][0] = b;
        v[1][0] = ax;
        break;
    case 2:
        y0 = -z >> 12;
        y1 = func_8007F184(y0);
        y2 = func_8007F1B0(y0);
        z2 = y >> 12;
        z0 = func_8007F0F4(z2);
        z1 = func_8007F13C(z2);
        v[1][0] = a;
        v[4][0] = a;
        v[5][0] = a;
        v[0][0] = b;
        v[3][0] = b;
        v[6][0] = b;
        v[7][0] = b;
        v[8][0] = b;
        v[2][0] = ax;
        break;
    case 3:
        y1 = -z >> 12;
        y0 = func_8007F1DC(y1);
        y2 = func_8007F1F4(y1);
        z0 = y >> 12;
        z1 = func_8007F020(z0);
        z2 = func_8007F064(z0);
        v[0][0] = a;
        v[1][0] = a;
        v[4][0] = a;
        v[7][0] = a;
        v[6][0] = a;
        v[2][0] = b;
        v[5][0] = b;
        v[8][0] = b;
        v[3][0] = ax;
        break;
    case 4:
        y1 = -z >> 12;
        y0 = func_8007F1DC(y1);
        y2 = func_8007F1F4(y1);
        z1 = y >> 12;
        z0 = func_8007F0A8(z1);
        z2 = func_8007F0D0(z1);
        v[0][0] = a;
        v[1][0] = a;
        v[2][0] = a;
        v[3][0] = a;
        v[5][0] = a;
        v[6][0] = a;
        v[7][0] = a;
        v[8][0] = a;
        v[4][0] = ax;
        break;
    case 5:
        y1 = -z >> 12;
        y0 = func_8007F1DC(y1);
        y2 = func_8007F1F4(y1);
        z2 = y >> 12;
        z0 = func_8007F0F4(z2);
        z1 = func_8007F13C(z2);
        v[2][0] = a;
        v[1][0] = a;
        v[4][0] = a;
        v[7][0] = a;
        v[8][0] = a;
        v[0][0] = b;
        v[3][0] = b;
        v[6][0] = b;
        v[5][0] = ax;
        break;
    case 6:
        y2 = -z >> 12;
        y0 = func_8007F200(y2);
        y1 = func_8007F248(y2);
        z0 = y >> 12;
        z1 = func_8007F020(z0);
        z2 = func_8007F064(z0);
        v[3][0] = a;
        v[4][0] = a;
        v[7][0] = a;
        v[0][0] = b;
        v[1][0] = b;
        v[2][0] = b;
        v[5][0] = b;
        v[8][0] = b;
        v[6][0] = ax;
        break;
    case 7:
        y2 = -z >> 12;
        y0 = func_8007F200(y2);
        y1 = func_8007F248(y2);
        z1 = y >> 12;
        z0 = func_8007F0A8(z1);
        z2 = func_8007F064(z1);
        v[6][0] = a;
        v[3][0] = a;
        v[4][0] = a;
        v[5][0] = a;
        v[8][0] = a;
        v[0][0] = b;
        v[1][0] = b;
        v[2][0] = b;
        v[7][0] = ax;
        break;
    case 8:
        y2 = -z >> 12;
        y0 = func_8007F200(y2);
        y1 = func_8007F248(y2);
        z2 = y >> 12;
        z0 = func_8007F0F4(z2);
        z1 = func_8007F13C(z2);
        v[7][0] = a;
        v[4][0] = a;
        v[5][0] = a;
        v[2][0] = b;
        v[1][0] = b;
        v[0][0] = b;
        v[3][0] = b;
        v[6][0] = b;
        v[8][0] = ax;
        break;
    }
    v[0][1] = y0;
    v[1][1] = y0;
    v[2][1] = y0;
    v[3][1] = y1;
    v[4][1] = y1;
    v[5][1] = y1;
    v[6][1] = y2;
    v[7][1] = y2;
    v[8][1] = y2;
    v[0][2] = z0;
    v[3][2] = z0;
    v[6][2] = z0;
    v[1][2] = z1;
    v[4][2] = z1;
    v[7][2] = z1;
    v[2][2] = z2;
    v[5][2] = z2;
    v[8][2] = z2;
    for (i = 0; i < 9; i++) {
        p = D_80102B60[i];
        q = D_80102B60[i + 9];
        *p = -v[i][0];
        *q = v[i][0];
        *++p = v[i][1];
        *++q = v[i][1];
        *++p = v[i][2];
        *++q = v[i][2];
    }
}
