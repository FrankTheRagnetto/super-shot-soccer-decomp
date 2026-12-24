/* pitch_border_lines_draw - Draws up to four straight lines between four fixed points of the pitch as seen by the camera, trimmed neatly at the screen edges, as part of drawing the field. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct { u32 attribute; s16 x0, y0, x1, y1; u8 r, g, b, pad; } GsLINE;
typedef struct { s16 x, y, z; } Scr;

extern MATRIX D_800D0CD8;
extern VECTOR D_800D1424[];
extern u8 D_800D1464[][2];
extern GsLINE D_800DB3E4;
extern s32 D_800F0FA8;
extern GsOT D_800F78E0[];
extern VECTOR D_800FB4C0;
extern MATRIX D_800FBE18;

void func_80075EBC();
void func_80075F1C();
void func_80075DB8();
void func_80075E38();
int func_80075D64();
int func_80075D48();
void func_800AADF8();

void func_8002AB24(s32 arg0) {
    Scr scr[4];
    s32 i;
    s16 sx0, sy0, sx1, sy1;
    s32 x0, y0, x1, y1;
    s32 c0, c1;
    s32 lim;
    GsLINE *ln;

    for (i = 0; i < 4; i++) {
        func_80075EBC(&D_800D0CD8, &D_800D1424[i]);
        func_80075F1C(&D_800FBE18, &D_800D0CD8, (MATRIX *)0x1F800000);
        func_80075DB8((MATRIX *)0x1F800000, &D_800FB4C0);
        func_80075E38(&D_800FB4C0, &scr[i], D_800F0FA8);
    }
    ln = &D_800DB3E4;
    for (i = 0; i < 4; i++) {
        if (scr[D_800D1464[i][0]].z <= 0x800) {
            goto next;
        }
        if (scr[D_800D1464[i][1]].z <= 0x800) {
            goto next;
        }
        c0 = 0;
        c1 = 0;
        sx0 = scr[D_800D1464[i][0]].x;
        sy0 = scr[D_800D1464[i][0]].y;
        sx1 = scr[D_800D1464[i][1]].x;
        sy1 = scr[D_800D1464[i][1]].y;
        if (sx0 < -0xC0) {
            c0 = 1;
        } else if (sx0 > 0xC0) {
            c0 = 2;
        }
        if (sx1 < -0xC0) {
            c0 |= 4;
        } else if (sx1 > 0xC0) {
            c0 |= 8;
        }
        if (sy0 < -0x78) {
            c1 = 1;
        } else if (sy0 > 0x78) {
            c1 = 2;
        }
        if (sy1 < -0x78) {
            c1 |= 4;
        } else if (sy1 > 0x78) {
            c1 |= 8;
        }
        if (c0 == 5 || c0 == 10 || c1 == 5 || c1 == 10) {
            goto next;
        }
        if (c0 != 0 || c1 != 0) {
            x0 = sx0 << 12;
            y0 = sy0 << 12;
            x1 = sx1 << 12;
            y1 = sy1 << 12;
            if ((c0 & 1) > 0) {
                lim = -0xC0000;
                y0 += func_80075D48(func_80075D64(x0 - lim, x0 - x1), y1 - y0);
                x0 = -0xC0000;
            }
            if ((c0 & 2) > 0) {
                lim = 0xC0000;
                y0 += func_80075D48(func_80075D64(x0 - lim, x0 - x1), y1 - y0);
                x0 = 0xC0000;
            }
            if ((c0 & 4) > 0) {
                lim = -0xC0000;
                y1 += func_80075D48(func_80075D64(x1 - lim, x1 - x0), y0 - y1);
                x1 = -0xC0000;
            }
            if ((c0 & 8) > 0) {
                lim = 0xC0000;
                y1 += func_80075D48(func_80075D64(x1 - lim, x1 - x0), y0 - y1);
                x1 = 0xC0000;
            }
            c1 = 0;
            if (y0 < -0x78000) {
                c1 = 1;
            } else if (y0 > 0x78000) {
                c1 = 2;
            }
            if (y1 < -0x78000) {
                c1 |= 4;
            } else if (y1 > 0x78000) {
                c1 |= 8;
            }
            if ((c1 & 1) > 0) {
                lim = -0x78000;
                x0 += func_80075D48(func_80075D64(y0 - lim, y0 - y1), x1 - x0);
                y0 = -0x78000;
            }
            if ((c1 & 2) > 0) {
                lim = 0x78000;
                x0 += func_80075D48(func_80075D64(y0 - lim, y0 - y1), x1 - x0);
                y0 = 0x78000;
            }
            if ((c1 & 4) > 0) {
                lim = -0x78000;
                x1 += func_80075D48(func_80075D64(y1 - lim, y1 - y0), x0 - x1);
                y1 = -0x78000;
            }
            if ((c1 & 8) > 0) {
                lim = 0x78000;
                x1 += func_80075D48(func_80075D64(y1 - lim, y1 - y0), x0 - x1);
                y1 = 0x78000;
            }
            sx0 = x0 >> 12;
            sy0 = y0 >> 12;
            sx1 = x1 >> 12;
            sy1 = y1 >> 12;
        }
        ln->x0 = sx0;
        ln->y0 = sy0;
        ln->x1 = sx1;
        ln->y1 = sy1;
        func_800AADF8(ln, &D_800F78E0[arg0], 0);
    next:;
    }
}
