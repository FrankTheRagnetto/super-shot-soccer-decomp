/* rain_update_draw - Each frame moves the falling rain streaks, shifts them sideways as the camera moves, sends the ones that reach the bottom back to the top and draws them as thin lines. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct { u32 attribute; s16 x0, y0; s16 x1, y1; u8 r, g, b; } GsLINE;
typedef struct { u16 w; u16 h; s32 x; s32 y; s32 ylim; s32 vx; s32 vy; } Star;

extern u8 D_800F1014;
extern s32 D_800FB658;
extern s32 D_800FB65C;
extern u16 D_800FB660;
extern u16 D_800FBDF8;
extern u16 D_800FBDFA;
extern s32 D_800FBE08;
extern s32 D_800FBDEC;
extern u16 D_800FBE14;
extern VECTOR D_801028B0;
extern VECTOR D_801028C0;
extern SVECTOR D_801029B8;
extern Star D_800FB668[];
extern GsOT D_800ECDD0[];
extern s32 D_800E9628;
void func_8002B410(u16, s32);
u8 func_80074FF8(void);
int rcos_v3();
int rsin();
int func_80075D48();
void func_800AADF8(GsLINE *, GsOT *, u16);

void func_8002B0E4(void) {
    s32 x, z, v, d, dx;
    s32 i;
    s32 t, n;
    s32 sx, sy;

    if (D_800F1014 != 0) {
        x = D_801028B0.vx + D_801028C0.vx;
        z = D_801028B0.vz + D_801028C0.vz;
        x = func_80075D48(x, rcos_v3(D_801029B8.vy));
        v = x + func_80075D48(-z, rsin(D_801029B8.vy));
        d = v - D_800FB65C;
        D_800FB65C = v;
        D_800FB658 = d;
        dx = d / 20;
        if (D_800FBDF8 < D_800FBDFA) {
            if (--D_800FB660 == 0) {
                D_800FB660 = D_800FBE14;
                func_8002B410(D_800FBDF8, -0x78000);
                D_800FBDF8++;
            }
        }
        *(s32 *)0x1F800000 = 0x40000000;
        if (D_800F1014 == 1) {
            *(u8 *)0x1F80000E = 0xB4;
            *(u8 *)0x1F80000D = 0xB4;
            *(u8 *)0x1F80000C = 0xB4;
        } else {
            *(u8 *)0x1F80000E = 0xFF;
            *(u8 *)0x1F80000D = 0xFF;
            *(u8 *)0x1F80000C = 0xFF;
        }
        for (i = 0; i < D_800FBDF8; i++) {
            D_800FB668[i].x = t = D_800FB668[i].x + (D_800FB668[i].vx + dx);
            if (t < -0xC0000) {
                n = t + 0x180000;
                n += dx;
                D_800FB668[i].x = n;
            } else if (t > 0xC0000) {
                n = t - 0x180000;
                n += dx;
                D_800FB668[i].x = n;
            }
            D_800FB668[i].y += D_800FB668[i].vy;
            if (D_800FB668[i].ylim < D_800FB668[i].y) {
                D_800FB668[i].x = D_800FBE08;
                D_800FB668[i].y = -0x78000;
                D_800FBE08 += D_800FBDEC;
                if (D_800FBE08 > 0xC0000) {
                    D_800FBE08 -= 0x180000;
                    D_800FBDEC = (func_80074FF8() & 0x7F) + 0x50000;
                }
            }
            sx = (s16)(D_800FB668[i].x >> 12);
            sy = (s16)(D_800FB668[i].y >> 12);
            *(s16 *)0x1F800004 = sx;
            *(s16 *)0x1F800006 = sy;
            sx += D_800FB668[i].w;
            *(s16 *)0x1F800008 = sx;
            sy += D_800FB668[i].h;
            *(s16 *)0x1F80000A = sy;
            func_800AADF8((GsLINE *)0x1F800000, &D_800ECDD0[D_800E9628], 7);
        }
    }
}
