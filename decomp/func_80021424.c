/* match_play_task - The referee's main loop during play: reacts to everything that happens (passes, shots, loose balls, offside, fouls, goals, throw-ins, corners, goal kicks) and starts the right action or restart. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 unk0; u8 unk2; u8 unk3; u8 pad[0xFC]; } Player;
extern Player D_800F7D28[];
extern u8 D_800F7C5C, D_800F7C5A, D_8010285D, D_8010285C, D_800FB573, D_800E9620, D_800F7C70;
extern u8 D_800E9719, D_800E971A, D_800FB598, D_800F0F42, D_800F0EE5, D_800FB530, D_800FB540;
extern u16 D_800FB532, D_800FB536, D_800FB58C, D_800FB586, D_800FB588, D_800FB596, D_800FB538;
extern u16 D_800F9494, D_800F1070, D_800F77A8, D_800F0E90, D_800F0E92;
extern s32 D_800FB548[];
extern s32 D_800722FC, D_8007239C;
void func_800221DC(s32); void func_8008CFA8(s32, s32); void func_800213DC(u8);
void func_80027524(s32); s32 func_800236F8(s32); u8 func_800269A4(void);
void func_800265BC(s32); void func_800266E0(s32, u8); void func_80014758(s32);
void func_8007219C(void); void func_800746F8(void); void func_80074660(void);
void func_80014550(void *, s32); void func_800745F8(u8); void func_800746D0(void);
void func_80072174(void); void func_8008EEA0(void); void func_80022644(s32, s32);
void func_80023104(s32, s32, s32); void func_80022BDC(s32, s32); void func_80022E90(s32, s32);
void func_800228BC(s32, s32); u16 func_8004EDA0(s32); void func_8002230C(s32, u8);
void func_800149AC(s32); s32 func_80026B18(void); void func_800721C4(void);
void func_800747C4(void); void func_80074698(void); void func_8007462C(u8);

void func_80021424(void) {
    u16 i;
    u32 v;
    u16 old;

    D_800F7C5A = D_800F7C5C = 0x1F;
    D_8010285C = D_8010285D = 0x1F;
    D_800FB573 = 0;
    func_800221DC(0);
    func_8008CFA8(3, 1);
    D_800FB532 = D_800FB536;
    D_800FB536 = 9;
    for (;;) {
        switch (D_800FB58C) {
        case 0:
            D_8010285C = D_8010285D = 0x1F;
            D_800FB573 = 0;
            func_800221DC(1);
            func_8008CFA8(3, 1);
            break;
        case 10:
        case 11:
            D_800F7C70 = 0;
            D_800FB596 = D_800FB586;
            func_800746D0();
            func_80026B18();
            D_800FB58C = 3;
            break;
        case 42:
        case 43:
            D_800F7C70 = 1;
            D_800FB596 = D_800FB586;
            func_800746D0();
            func_80026B18();
            D_800FB58C = 3;
            break;
        case 4:
            func_800213DC(D_800FB588);
        case 2:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            while (1) {
                D_800FB548[0]++;
                func_80027524(0);
                func_800265BC(0xC);
                if (D_800F0F42 == 0x17 && D_800F0EE5 == D_800F0F42 && D_800F1070 == D_800F77A8) {
                    func_800746D0();
                    func_80026B18();
                    D_800FB58C = 3;
                    goto next;
                }
                if (func_800236F8(1) == 1) {
                    if ((u32)(D_800FB58C - 5) > 1) {
                        func_800746D0();
                    }
                    break;
                }
            }
            break;
        case 36:
            func_800213DC(D_800FB588);
        case 34:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            while (1) {
                D_800FB548[1]++;
                func_80027524(0);
                func_800265BC(1);
                if (D_800F0F42 == 0x17 && D_800F0EE5 == D_800F0F42 && D_800F1070 == D_800F77A8) {
                    func_800746D0();
                    func_80026B18();
                    D_800FB58C = 3;
                    goto next;
                }
                if (func_800236F8(1) == 1) {
                    if ((u32)(D_800FB58C - 0x25) > 1) {
                        func_800746D0();
                    }
                    break;
                }
            }
            break;
        case 3:
            D_800FB573 = 1;
            for (; func_80027524(0), func_800236F8(1) != 1;) {
                v = func_800269A4();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            D_800FB573 = 0;
            break;
        case 5:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB596 = D_800E9719 = D_800FB586;
            if (D_8010285C != D_800FB588) {
                if (D_8010285C < 0xB && D_800F7D28[D_8010285C].unk3 == 6) {
                    D_800F7D28[D_8010285C].unk3 = 2;
                }
                D_8010285C = D_800FB588;
                D_800F7D28[D_8010285C].unk3 = 7;
                D_800F7D28[D_8010285C].unk0 &= 0xFFF8;
            }
            D_800F7C5A = D_8010285C;
            func_80014758(0xC);
            func_800265BC(0xC);
            func_800266E0(1, D_800FB586);
            if (func_800236F8(2) == 1) {
                func_8007219C();
                func_800746F8();
                D_800F7C5A = 0x1F;
                break;
            }
            D_800FB548[0] += 2;
            func_80074660();
            func_80014550(&D_800722FC, 0xC);
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 0xC;
            for (i = 0; i < D_800FB538; i++) {
                func_80027524(0);
                D_800FB548[0]++;
                if (func_800236F8(1) == 1) break;
                v = func_800269A4();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            D_800F7C5A = 0x1F;
            func_800746F8();
            if (D_800FB58C != 0x30) {
                func_8007219C();
            }
            break;
        case 37:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB596 = D_800E971A = D_800FB586;
            if (D_8010285D != D_800FB588) {
                if (D_8010285D < 0x17 && D_800F7D28[D_8010285D].unk3 == 6) {
                    D_800F7D28[D_8010285D].unk3 = 2;
                }
                D_8010285D = D_800FB588;
                D_800F7D28[D_8010285D].unk3 = 7;
                D_800F7D28[D_8010285D].unk0 &= 0xFFF8;
            }
            D_800F7C5C = D_800FB588;
            func_80014758(0xD);
            func_800265BC(1);
            func_800266E0(0xC, D_800FB586);
            if (func_800236F8(2) == 1) {
                func_800721C4();
                func_800747C4();
                D_800F7C5C = 0x1F;
                break;
            }
            D_800FB548[1] += 2;
            func_80074698();
            func_80014550(&D_8007239C, 0xD);
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 0xC;
            for (i = 0; i < D_800FB538; i++) {
                func_80027524(0);
                D_800FB548[1]++;
                if (func_800236F8(1) == 1) break;
                v = func_800269A4();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            D_800F7C5C = 0x1F;
            func_800747C4();
            if (D_800FB58C != 0x10) {
                func_800721C4();
            }
            break;
        case 6:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB596 = D_800E9719 = D_800FB586;
            func_800745F8(D_800FB588);
            func_80014550(&D_800722FC, 0xC);
            func_800265BC(0xC);
            func_800266E0(1, D_800FB586);
            D_800FB538 = D_800F9494 + 6;
            for (i = 0; i < D_800FB538; i++) {
                func_80027524(0);
                D_800FB548[0]++;
                if (func_800236F8(1) == 1) break;
                v = func_800269A4();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if (i == D_800FB538) {
                D_800FB58C = 3;
            }

            D_800F7C5A = 0x1F;
            func_800746F8();
            if (D_800FB58C != 0x30) {
                func_8007219C();
            }
            break;
        case 38:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB596 = D_800E971A = D_800FB586;
            func_8007462C(D_800FB588);
            func_80014550(&D_8007239C, 0xD);
            func_800265BC(1);
            func_800266E0(0xC, D_800FB586);
            D_800FB538 = D_800F9494 + 6;
            for (i = 0; i < D_800FB538; i++) {
                func_80027524(0);
                D_800FB548[1]++;
                if (func_800236F8(1) == 1) break;
                v = func_800269A4();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if (i == D_800FB538) {
                D_800FB58C = 3;
            }

            D_800F7C5C = 0x1F;
            func_800747C4();
            if (D_800FB58C != 0x10) {
                func_800721C4();
            }
            break;
        case 7:
        case 8:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB596 = D_800E9719 = D_800FB586;
            func_800265BC(0xC);
            func_800266E0(1, D_800FB586);
        case 12:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            func_800746D0();
            func_80072174();
            old = D_800FB58C;
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 8;
            for (i = 0; i < D_800FB538; i++) {
                func_80027524(1);
                if (func_800236F8(1) == 1) break;
                v = func_800269A4();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if ((old & 0x1F) == 8) {
                func_8008EEA0();
            }
            break;
        case 39:
        case 40:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB596 = D_800E971A = D_800FB586;
            func_800265BC(1);
            func_800266E0(0xC, D_800FB586);
        case 44:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            func_800746D0();
            func_80072174();
            old = D_800FB58C;
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 8;
            for (i = 0; i < D_800FB538; i++) {
                func_80027524(1);
                if (func_800236F8(1) == 1) break;
                v = func_800269A4();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if ((old & 0x1F) == 8) {
                func_8008EEA0();
            }
            break;
        case 9:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            func_800746D0();
            D_800FB58C = 2;
            break;
        case 41:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            func_800746D0();
            D_800FB58C = 0x22;
            break;
        case 14:
            func_80022644(0, 0);
            break;
        case 46:
            func_80022644(1, 0xB);
            break;
        case 19:
            func_800228BC(0, 0);
            break;
        case 51:
            func_800228BC(1, 0xB);
            break;
        case 17:
            func_80022BDC(0, 1);
            break;
        case 49:
            func_80022BDC(1, 0xC);
            break;
        case 18:
            func_80022E90(0, 0);
            break;
        case 50:
            func_80022E90(1, 0xB);
            break;
        case 20:
            D_800FB530 = 1;
            D_800FB586 = func_8004EDA0(0);
            D_800F0E90++;
            func_8002230C(0, D_800FB540);
            D_800FB530 = 0;
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB58C = 0;
            func_800149AC(2);
            break;
        case 52:
            D_800FB530 = 1;
            D_800FB586 = func_8004EDA0(1);
            D_800F0E92++;
            func_8002230C(1, D_800FB540);
            D_800FB530 = 0;
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB58C = 0;
            func_800149AC(2);
            break;
        case 15:
            func_80023104(0xF, 0, 0);
            break;
        case 47:
            func_80023104(0xF, 1, 0xB);
            break;
        case 16:
            func_80023104(0x10, 0, 0);
            break;
        case 48:
            func_80023104(0x10, 1, 0xB);
            break;
        }
    next:
        D_800FB532 = D_800FB536;
        D_800FB536 = 9;
    }
}
