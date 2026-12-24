/* match_scene_script_run - Reads and carries out the script of a match scene step by step: places and turns players, the referee and the ball, starts their moves, aims the camera, plays sounds and music, fades the screen and waits. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32; typedef signed char s8;
typedef struct {
    u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 pad0C[0xC];
    s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34;
    u8 pad38[0x3C]; s16 unk74; u8 pad76[8]; s16 unk7E; u8 pad80[0x80];
} Player;
extern Player D_800F7D28[];
extern u8 *D_8010C784;
extern u8 *D_8010C780;
extern u8 D_8010C788, D_8010C789, D_8010C7AB, D_8010C77A, D_800FA488, D_800FA5F8, D_800FA4A6, D_800F7852;
extern s8 D_800F7C18;
extern s32 D_8010C7AC, D_8010C7B0, D_800F9440;
extern u16 D_800FBE4F, D_8010C778;
void func_80093CF4(void); s32 func_80075210(u8 *); s16 func_800751B0(u8 *); s32 func_8007514C(u8 *);
s32 func_800751E0(u8 *); s32 func_80093AB4(s32, s32); s32 func_80093BFC(s32, s32); s32 func_80093C74(s32, s32);
s16 func_8004B5D0(Player *, s32, s32); s16 func_8004B708(Player *, s32); s32 rsin(s32); s32 rcos_v3(s32);
s32 func_80075D48(s32, s32); void func_8002EB78(s32, s32);
void func_8001C598(Player *, s32, s32, s32, s32, s32); void func_80093B4C(s32, s32); void func_8007717C(s32);
void func_80076CD8(u16); void func_800762E4(s32, s32); void func_80014758(s32); void func_80014728(s32);
void func_80096710(s32); void func_80096760(s32); s32 func_800969B4(void); void func_800149AC(s32);
void func_8008DFF0(s32); void func_8008CFA8(s32, s32);

void func_80092C38(void) {
    s32 flag;
    s32 a;
    s32 b;
    s32 d;
    s16 ang;
    s32 sav;
    s32 u;
    s32 t;
    s32 w;
    u8 c;
    s32 x;
    u8 c2;

    flag = 0;
    D_800FA488 = 1;
    D_800FA5F8 = 0;
    func_80093CF4();
    D_8010C788 = D_8010C789 = 1;
    D_8010C780 = D_8010C784;
    for (;;) {
        switch (*D_8010C784++) {
        case 0:
            a = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            b = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            D_8010C7AC = a;
            D_8010C7B0 = b;
            break;
        case 1:
            a = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            b = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            D_800F7D28[23].unk18 = a;
            D_800F7D28[23].unk1C = b;
            break;
        case 2:
            D_8010C77A = func_80093AB4(0, *D_8010C784++);
            break;
        case 3:
            D_8010C77A = func_80093AB4(1, *D_8010C784++);
            break;
        case 4:
            D_8010C77A = func_80093BFC(0, *D_8010C784++);
            D_800F7D28[D_8010C77A].unk0 = 0x8000;
            break;
        case 5:
            D_8010C77A = func_80093BFC(1, *D_8010C784++);
            D_800F7D28[D_8010C77A].unk0 = 0x8000;
            break;
        case 6:
            sav = *D_8010C784++;
            D_8010C77A = 0x16;
            func_80093AB4(0, 0x16);
            D_800FA4A6 = 1;
            break;
        case 7:
            D_8010C77A = func_80093C74(0, *D_8010C784++);
            break;
        case 8:
            D_8010C77A = func_80093C74(1, *D_8010C784++);
            break;
        case 9:
            D_8010C77A = func_80093BFC(0, *D_8010C784++);
            break;
        case 10:
            D_8010C77A = func_80093BFC(1, *D_8010C784++);
            break;
        case 11:
            D_8010C77A = 0x16;
            break;
        case 12:
            a = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            b = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            D_800F7D28[D_8010C77A].unk18 = D_8010C7AC + a;
            D_800F7D28[D_8010C77A].unk1C = D_8010C7B0 + b;
            break;
        case 13:
            ang = func_800751B0(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang += 0x800;
            }
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 14:
            ang = func_800751B0(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang += 0x800;
            }
            D_800F7D28[D_8010C77A].unk4 = ang;
            break;
        case 15:
            ang = func_800751B0(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang += 0x800;
            }
            D_800F7D28[D_8010C77A].unk6 = ang;
            break;
        case 16:
            ang = func_800751B0(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang = 0;
            }
            D_800F7D28[D_8010C77A].unk4 = ang + D_800F7D28[D_8010C77A].unk4;
            D_800F7D28[D_8010C77A].unk6 = ang + D_800F7D28[D_8010C77A].unk6;
            break;
        case 17:
            w = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk30 = w;
            w = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk34 = w;
            w = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk2C = w;
            break;
        case 18:
            w = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk30 = w;
            break;
        case 19:
            w = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk34 = w;
            break;
        case 20:
            w = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk2C = w;
            break;
        case 21:
            a = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            b = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            ang = func_8004B5D0(&D_800F7D28[D_8010C77A], a, b);
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 22:
            if (D_8010C7AB != 1) {
                a = D_8010C7AC + (func_80075210(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 + (func_80075210(D_8010C784) << 12);
            } else {
                a = D_8010C7AC - (func_80075210(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 - (func_80075210(D_8010C784) << 12);
            }
            D_8010C784 += 2;
            ang = func_8004B5D0(&D_800F7D28[D_8010C77A], a, b);
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 23:
            if (D_8010C7AB != 1) {
                a = D_8010C7AC + (func_80075210(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 + (func_80075210(D_8010C784) << 12);
            } else {
                a = D_8010C7AC - (func_80075210(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 - (func_80075210(D_8010C784) << 12);
            }
            D_8010C784 += 2;
            d = func_80075210(D_8010C784) << 12;
            D_8010C784 += 2;
            ang = func_8004B5D0(&D_800F7D28[D_8010C77A], a, b);
            D_800F7D28[D_8010C77A].unk18 = a + func_80075D48(rsin(ang), d);
            D_800F7D28[D_8010C77A].unk1C = b + func_80075D48(rcos_v3(ang), d);
            break;
        case 24:
            sav = func_80093BFC(0, *D_8010C784++);
            ang = func_8004B708(&D_800F7D28[D_8010C77A], sav);
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 25:
            a = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            b = func_8007514C(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk24 = a;
            D_800F7D28[D_8010C77A].unk28 = b;
            break;
        case 26:
            func_8002EB78(D_8010C77A, *D_8010C784++);
            break;
        case 27:
            D_800FA5F8 = *D_8010C784++;
            break;
        case 28:
            D_800FA488 = 1;
            break;
        case 29:
            D_800FA488 = 0;
            break;
        case 30:
            w = func_800751E0(D_8010C784);
            D_8010C784 += 2;
            func_8001C598(&D_800F7D28[D_8010C77A], D_8010C77A, w, 0x100, 0xE3, 0);
            break;
        case 31:
            t = func_800751E0(D_8010C784);
            D_8010C784 += 2;
            u = func_800751E0(D_8010C784);
            D_8010C784 += 2;
            c = *D_8010C784++ * 2;
            func_8001C598(&D_800F7D28[D_8010C77A], D_8010C77A, t, u, 0xE3, c);
            break;
        case 32:
            t = func_800751E0(D_8010C784);
            D_8010C784 += 2;
            u = func_800751E0(D_8010C784);
            D_8010C784 += 2;
            w = func_80075210(D_8010C784);
            D_8010C784 += 2;
            c = *D_8010C784++ * 2;
            func_8001C598(&D_800F7D28[D_8010C77A], D_8010C77A, t, u, w, c);
            break;
        case 33:
            w = func_800751E0(D_8010C784);
            D_8010C784 += 2;
            D_800F7D28[D_8010C77A].unk74 = w;
            break;
        case 34:
            w = func_80075210(D_8010C784);
            D_8010C784 += 2;
            D_800F7D28[D_8010C77A].unk7E = w;
            break;
        case 35:
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unkA;
            break;
        case 36:
            if (D_800F7852 != 1) {
                func_80093B4C(0, *D_8010C784++);
            } else {
                D_800FBE4F = *D_8010C784++;
            }
            break;
        case 37:
            if (D_800F7852 != 1) {
                func_80093B4C(1, *D_8010C784++);
            } else {
                D_800FBE4F = *D_8010C784++;
            }
            break;
        case 38:
            sav = func_80093BFC(0, *D_8010C784++);
            func_8007717C(sav);
            break;
        case 39:
            sav = func_80093BFC(1, *D_8010C784++);
            func_8007717C(sav);
            break;
        case 40:
            func_80093B4C(0, 0x16);
            break;
        case 41:
            c2 = *D_8010C784++;
            if (c2 < 0xFF) {
                func_80076CD8(c2);
            } else {
                func_800762E4(6, 1);
            }
            break;
        case 42:
            func_80014758(5);
            flag = 1;
            break;
        case 43:
            if (flag == 1) {
                func_80014728(5);
            }
            flag = 0;
            break;
        case 48:
            c2 = *D_8010C784++; if (c2 == 0xFF) c2 = sav;
            break;
        case 49:
            c2 = *D_8010C784++;
            if (D_800F7C18 == 0) {
                func_8008DFF0(sav);
            }
            break;
        case 50:
            func_8008CFA8(*D_8010C784++, 1);
            break;
        case 51:
            D_8010C788 = *D_8010C784++;
            if (D_8010C788 == 0) {
                D_8010C789 = 0;
            } else {
                D_8010C789 = 1;
            }
            D_8010C780 = D_8010C784;
            break;
        case 52:
            D_8010C788 -= D_8010C789;
            if (D_8010C788 != 0) {
                D_8010C784 = D_8010C780;
            }
            break;
        case 53:
            D_800F9440 = 0x7FFF000;
            func_80093CF4();
            D_800F7852 = 2;
            break;
        case 44:
            func_80096710(D_8010C778);
            break;
        case 45:
            func_80096760(D_8010C778);
            break;
        case 46:
            while (func_800969B4() == -1) {
                func_800149AC(1);
            }
            break;
        case 47:
            D_8010C778 = *D_8010C784++;
            break;
        case 54:
            x = func_800751E0(D_8010C784);
            D_8010C784 += 2;
            if (x == 0) {
                for (;;) {
                    func_800149AC(0xFF);
                }
            }
            func_800149AC(x);
            break;
        case 55:
            return;
        }
    }
}
