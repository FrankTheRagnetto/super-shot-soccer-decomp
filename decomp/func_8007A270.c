/* ball_shoot_charged - Takes a normal shot: the fuller the power gauge and the better the player's shooting, the faster the ball, with the height set by the distance to goal; outside the attacking half it is just a fixed kick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad0[2];
    s16 h4;
    u8 pad1[0x22];
    s32 v28;
    u8 pad2[4];
    s32 v30;
    u8 pad3[0xCC];
} Obj;

extern Obj D_800F7D28[];
extern s16 D_800DC410[];
extern s32 D_800DCD50;
extern u8 D_80079C8C[];

void func_8008DFF0();
void func_8007CA80();
int func_8007A1BC();
int func_80087958();
int func_80079160();
int func_8004F4F8();
void func_8008EE60();
void func_800921EC();
int func_8004B908();
int SquareRoot0_v3();
int func_80075118(u8);
void func_8007DFBC();
void func_8002DB80();
int func_80014550();

void func_8007A270(u8 arg0) {
    s32 k;
    s32 n;
    s32 spd;
    s32 a;
    s32 d;
    s16 v;

    func_8008DFF0(0xB);
    func_8007CA80();
    D_800F7D28[23].h4 = func_8007A1BC(arg0);
    k = (func_80087958(arg0) * 0xFF) >> 8;
    n = func_80079160(arg0);
    if (n >= 0x10) {
        n = 0xF;
    }
    if (func_8004F4F8(&D_800F7D28[arg0], arg0) == 0) {
        func_8008EE60();
        func_800921EC(8, arg0);
        spd = (k << 12) + 0x78000;
        a = spd + 0xBAE;
        spd = a + k * 25;
        spd = spd + (n << 10);
        d = SquareRoot0_v3(func_8004B908(&D_800F7D28[23], arg0)) << 12;
        if (d < 0x555553) {
            d = 0x555553;
        }
        if (d > 0xFFFFFA) {
            d = 0xFF2587;
        }
        v = (D_800DC410[(d - 0x555553) / 0x88888] * k << 12) >> 16;
        if (k == 0xF) {
            v = v - (n >> 2);
        }
        v = v + func_80075118(0xF - n);
    } else {
        spd = 0x64000;
        v = 0x1DD;
    }
    D_800F7D28[23].v30 = spd;
    D_800F7D28[23].v28 = D_800DCD50;
    func_8007DFBC(v);
    func_8002DB80();
    func_80014550(D_80079C8C, 0x27);
}
