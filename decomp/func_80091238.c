/* options_screen_run - Shows the Options screen and lets the player change its rows (difficulty, match length, day or night, weather, extra time, penalties, vibration and more), then stores the values and says whether anything changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800ECDF9;
extern u8 D_800F77AD;
extern u16 D_800F0FB0[2];
extern u8 D_8010C538[];
extern u8 D_800A0642[], D_800A0680[], D_800A06C0[];
extern u8 D_800A0874[], D_800A088C[], D_800A0898[], D_800A08A4[], D_800A08B0[], D_800A08BC[], D_800A08C8[],
    D_800A08D4[], D_800A08E6[], D_800A08F8[];
s32 func_80014154(void);
void func_800149AC(int);
int func_8008A2F4(u8, u16 *, u16, int);
void func_8008D18C(void);
void func_8008DFF0(s32);
void func_80091774(u16, u16 *, s32, s32);
void func_80091A44(u16);
void func_80091AF8(u16);
void func_80091BA4(u16);
void func_80091BFC(u16);
void func_80091C54(u16);
void func_80091CAC(u16);
void func_80091D04(u16);
void func_80093F7C(void *, int);
void func_80094164(int, void *);
void func_800941E0(s32);
void func_800942A8(s32);

s32 func_80091238(s32 arg0) {
    u16 v[10];
    u16 old[10];
    u16 sel;
    s32 i;
    s32 pad;
    s32 run;
    s32 mask;
    s32 now;

    sel = 0;
    v[1] = D_8010C538[0];
    v[2] = D_8010C538[1];
    v[3] = D_8010C538[2];
    v[4] = D_8010C538[3];
    v[5] = D_8010C538[4];
    v[6] = D_8010C538[5];
    v[7] = D_8010C538[6];
    v[8] = D_8010C538[0x12];
    v[9] = D_8010C538[0x13];
    pad = func_80014154();
    if (pad == -1) {
        v[7] = 1;
    }
    for (i = 0; i < 10; i++) {
        old[i] = v[i];
    }
    if (arg0 == 0) {
        func_80093F7C(D_800A06C0, 1);
        mask = 0x50;
    } else {
        if (D_800ECDF9 == 0) {
            func_80093F7C(D_800A0680, 1);
        } else {
            func_80093F7C(D_800A0642, 1);
        }
        mask = 0x40;
    }
    func_800149AC(1);
    D_800F77AD = 2;
    func_80094164(1, D_800A0874);
    func_80091A44(v[1]);
    func_80091AF8(v[2]);
    if (arg0 == 0 || D_800ECDF9 == 0) {
        func_80091BA4(v[3]);
        func_80091BFC(v[4]);
        func_80091C54(v[5]);
        func_80091CAC(v[6]);
    }
    func_80091D04(v[7]);
    run = 1;
    while (run) {
        if (func_8008A2F4(0, &sel, 10, 1) == 1) {
            if (arg0 != 0 && D_800ECDF9 != 0) {
                while (sel >= 3 && sel <= 6) {
                    func_8008A2F4(0, &sel, 10, 0);
                }
            }
            switch (sel) {
            case 0:
                func_80094164(1, D_800A0874);
                break;
            case 1:
                func_80094164(1, D_800A088C);
                break;
            case 2:
                func_80094164(1, D_800A0898);
                break;
            case 3:
                func_80094164(1, D_800A08A4);
                break;
            case 4:
                func_80094164(1, D_800A08B0);
                break;
            case 5:
                func_80094164(1, D_800A08BC);
                break;
            case 6:
                func_80094164(1, D_800A08C8);
                break;
            case 7:
                func_80094164(1, D_800A08D4);
                break;
            case 8:
                func_80094164(1, D_800A08E6);
                break;
            case 9:
                func_80094164(1, D_800A08F8);
                break;
            }
            for (i = 0; i < 4; i++) {
                func_80091774(sel, v, pad, 10);
                func_800149AC(1);
            }
        }
        now = func_80014154();
        if (pad != now) {
            if (pad == 0 && now == -1) {
                v[7] = 1;
                func_80091D04(1);
            }
            pad = now;
        }
        func_80091774(sel, v, pad, 10);
        if (sel == 0 && (D_800F0FB0[0] & mask)) {
            func_8008DFF0(3);
            run = 0;
        }
        if (D_800F0FB0[0] & 0x10) {
            if (sel != 0) {
                func_8008DFF0(5);
                func_80094164(1, D_800A0874);
                sel = 0;
            } else if (arg0 == 0) {
                func_8008DFF0(3);
                run = 0;
            }
        }
        func_800149AC(1);
    }
    func_800942A8(1);
    func_800941E0(8);
    func_800149AC(10);
    D_8010C538[7] = v[1];
    D_8010C538[8] = v[2];
    D_8010C538[9] = v[3];
    D_8010C538[0xA] = v[4];
    D_8010C538[0xB] = v[5];
    D_8010C538[0xC] = v[6];
    D_8010C538[0xD] = v[7];
    D_8010C538[0x12] = v[8];
    D_8010C538[0x13] = v[9];
    for (i = 0; i < 10; i++) {
        if (old[i] != v[i]) {
            run = 1;
        }
    }
    if (run == 1) {
        func_8008D18C();
    }
    return run;
}
