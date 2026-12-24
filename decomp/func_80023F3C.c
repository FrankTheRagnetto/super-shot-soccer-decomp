/* shootout_kick_run - Runs one kick of the penalty shoot-out: places ball, kicker and goalkeeper, waits for the shot, decides whether it was scored or missed, makes the crowd react and updates the shoot-out score. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800E9620;
extern s8 D_800ECDC8;
extern u8 D_800F7C5A;
extern u8 D_800F7C5C;
extern u8 D_800F7C70;
extern u8 D_800FB558[];
extern u8 D_800FB568[];
extern s8 D_800FB574;
extern u16 D_800FB536;
extern u8 D_800F0F42;
extern u8 D_800FB53C;
extern u8 D_800FB53D;
extern u16 D_800FB59A;
extern u16 D_800FB59C;
extern u8 D_800F0FA7;
extern u8 D_800F0EE5;
extern u8 D_800F7CD6;
extern u16 D_800FB534;
extern u16 D_800E9614;
extern u16 D_800E9616;
void func_800147A8(s32);
void func_8001D744(void);
void func_800237AC(u8);
void func_8002380C(s8);
void func_80024438(s8);
int func_80025B5C();
void func_8002E6C8(s8);
void func_8002E7C8(void);
void func_8002E844(void);
void func_80073B94(u8, s8);
void func_80073BF4(u8, s8);
void func_80076CD8(u16);
void func_8008EE54(void);
void func_8008EE70(void);
void func_8008EEA0(void);
void func_800149AC();
int func_800242C0();
void GsSetLsMatrix_v2();
int func_80096930();
int func_80014AE0();

void func_80023F3C(void) {
    s32 r;
    u16 i;
    s8 c;

    D_800F7C5C = 0x1F;
    D_800F7C5A = 0x1F;
    func_800237AC(0);
    D_800ECDC8 = 0;
    D_800FB536 = 8;
    func_8002E6C8(1);
    func_8002E7C8();
    D_800F0F42 = 0x17;
    D_800FB59A = D_800FB558[D_800FB53C];
    D_800FB59C = D_800FB568[D_800FB53D];
    func_80076CD8(0x2A);
    if (D_800F0FA7 != 0) {
        D_800E9620 = 0;
        D_800F7C70 = 0;
        func_80025B5C(1);
        func_80073B94(D_800FB59A, 0xB);
        D_800F0EE5 = D_800FB59A;
        func_800149AC(1);
        func_80073BF4(0xB, 5);
    } else {
        D_800E9620 = 1;
        D_800F7C70 = 1;
        func_80025B5C(0xC);
        func_80073BF4(D_800FB59C, 0xB);
        D_800F0EE5 = D_800FB59C;
        func_800149AC(1);
        func_80073B94(0, 5);
    }
    func_800149AC(2);
    func_8001D744();
    func_800149AC(8);
    GsSetLsMatrix_v2(1);
    D_800F7CD6 = 1;
    if (D_800FB534 == 0) {
        func_800149AC(0x3C);
    } else {
        func_800149AC(0x1E);
    }
    func_8002380C(1);
    do {
        func_800149AC(1);
        c = (s8)func_800242C0();
    } while (c != 3 && c != 4);
    func_800149AC(2);
    do {
        func_800149AC(1);
        r = 0;
        c = (s8)func_800242C0();
        switch ((s8)(c - 8)) {
        case 0:
        case 7:
        case 8:
        case 9:
            r = 1;
            func_8008EEA0();
            break;
        case 5:
        case 6:
            r = 2;
            func_8008EE70();
            break;
        case 2:
        case 10:
            r = 3;
            func_8008EEA0();
            break;
        }
    } while (r <= 0);
    if (r >= 3) {
        r = 1;
        for (i = 0; i < 7; i++) {
            c = (s8)func_800242C0();
            if ((u32)(c - 15) < 3 || c == 8) {
                r = 1;
                break;
            }
            if (c == 13) {
                r = 2;
                break;
            }
            func_800149AC(1);
        }
    }
    if (r == 1) {
        func_80024438(0);
    } else {
        if (D_800F0FA7 != 0) {
            D_800E9614++;
        } else {
            D_800E9616++;
        }
        func_80024438(1);
    }
    func_800149AC(0x2D);
    func_8008EE54();
    func_80096930(4);
    D_800FB574 = 1;
    func_800147A8(9);
    func_8002E844();
    func_80014AE0();
}
