/* options_row_change - On the Options screen, changes the value of the chosen row with left/right (difficulty, match length, day/night, weather, extra time, penalties, vibration, music volume, effects volume) and shows the new value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad00[0x12];
    u8 unk12;
    u8 unk13;
} S8010C538;
extern S8010C538 D_8010C538;
void func_80075244(s16, s16, s32);
void func_80075890(u8, s8 *);
s32 func_8008A430(u8, u16 *, u16, s32);
void func_8008D484(u32);
void func_8008D89C(s32);
void func_8008DFF0(s32);
void func_80091A44(u16);
void func_80091AF8(u16);
void func_80091BA4(u16);
void func_80091BFC(u16);
void func_80091C54(u16);
void func_80091CAC(u16);
void func_80091D04(u16);

void func_80091774(u16 arg0, u16 *p, s32 arg2, s32 arg3) {
    s8 buf[4];
    s16 x;
    s32 f;

    switch (arg0) {
    case 1:
        if (func_8008A430(0, &p[1], 5, 1) == 1) {
            func_80091A44(p[1]);
        }
        break;
    case 2:
        if (func_8008A430(0, &p[2], 4, 1) == 1) {
            func_80091AF8(p[2]);
        }
        break;
    case 3:
        if (func_8008A430(0, &p[3], 2, 1) == 1) {
            func_80091BA4(p[3]);
        }
        break;
    case 4:
        if (func_8008A430(0, &p[4], 2, 1) == 1) {
            func_80091BFC(p[4]);
        }
        break;
    case 5:
        if (func_8008A430(0, &p[5], 2, 1) == 1) {
            func_80091C54(p[5]);
        }
        break;
    case 6:
        if (func_8008A430(0, &p[6], 2, 1) == 1) {
            func_80091CAC(p[6]);
        }
        break;
    case 7:
        if (arg2 == 0) {
            if (func_8008A430(0, &p[7], 2, 1) == 1) {
                func_80091D04(p[7]);
            }
        }
        break;
    case 8:
        if (func_8008A430(0, &p[8], 0x10, 1) == 1) {
            D_8010C538.unk12 = p[8];
            func_8008D484(D_8010C538.unk12);
        }
        break;
    case 9:
        if (func_8008A430(0, &p[9], 0x10, 0) == 1) {
            D_8010C538.unk13 = p[9];
            func_8008D89C(D_8010C538.unk13);
            func_8008DFF0(5);
        }
        break;
    }
    if (arg3 >= 9) {
        buf[2] = 0;
        func_80075890(p[8], buf);
        x = 0x26;
        f = 0;
        if (p[8] < 10) {
            f = 1;
            x = 0x36;
        }
        func_80075244(x, 0x8C, (s32)buf | f);
        func_80075890(p[9], buf);
        x = 0x26;
        f = 0;
        if (p[9] < 10) {
            f = 1;
            x = 0x36;
        }
        func_80075244(x, 0xAC, (s32)buf | f);
    }
}
