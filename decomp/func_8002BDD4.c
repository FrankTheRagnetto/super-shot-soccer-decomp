/* replay_pause_task - The background job that runs during a whole match recording the last two seconds of play, opening the pause menu when Start is pressed and showing the action replays after goals, fouls and offsides. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800FBE5C, D_800FBE54, D_801028D2, D_800FBE75;
extern u16 D_800FBE5A, D_800FBE50, D_800FBE52, D_800FBE58, D_800FC1DA, D_800F958C, D_800FB536;
extern s16 D_800FBE42;
extern s8 D_800FBE40, D_800FBE44, D_800FBE4D, D_800FBE4E, D_800FC1DC, D_800FC1DE;
void func_800149AC();
void func_8002CE28(void);
int func_8002CCF8(void);
void func_8008DDA0(void);
void func_8008D060(void);
void func_8002CB98();
void func_80088C80(void);
void func_8002CC28(void);
int func_80013AF4(void);
void func_8008D0D8(void);
void func_8008DF10(void);
void func_8002C450(void);
void func_8008D18C(void);
void func_8002CA14(u8, s32);
void func_80076CD8();
void func_80077188();

void func_8002BDD4(void)
{
    u16 i;
    u8 st;

    D_800FBE5A = 0;
    D_800FBE4E = 0;
    D_800FBE75 = 0;
    D_800FBE44 = 1;
    D_800FC1DC = D_800FC1DE = 0;
    while (1) {
        switch (D_800FBE5C) {
        case 11:
            break;
        case 0:
            while (D_800FBE5C == 0) {
                func_800149AC(1);
            }
            break;
        case 1:
            D_800FBE5A = 0;
            D_800FBE4E = 0;
        case 12:
            st = D_800FBE5C;
            while (st == D_800FBE5C) {
                func_8002CE28();
                if (func_8002CCF8() == 1) {
                    D_800FC1DE = 1;
                    D_800FC1DC = 1;
                    D_800FBE54 = D_801028D2;
                    D_800FBE42 = D_800F958C;
                    func_8008DDA0();
                    func_8008D060();
                    func_8002CB98(0);
                    if (D_800FBE5A == 0) {
                        D_800FBE52 = 0x77;
                    } else {
                        D_800FBE52 = D_800FBE5A - 1;
                    }
                    D_800FBE50 = D_800FBE52 << 8;
                    if (D_800FBE4E == 1) {
                        D_800FBE58 = D_800FBE5A;
                    } else {
                        D_800FBE58 = 0;
                    }
                    D_800FC1DA = 0x100;
                    func_80088C80();
                    func_8002CC28();
                    func_80013AF4();
                    D_800FC1DE = 0;
                    D_800FC1DC = 0;
                    func_8008D0D8();
                    func_8008DF10();
                }
                func_800149AC(1);
            }
            break;
        case 2:
            for (i = 0; i < 25; i++) {
                func_8002CE28();
                func_800149AC(1);
            }
            while (D_800FBE5C == 2) {
                func_800149AC(1);
            }
            break;
        case 3:
            D_800FC1DA = 0x80;
            D_800FBE4D = 1;
            func_8002C450();
            while (D_800FBE5C == 3) {
                func_800149AC(1);
            }
            func_8008D18C();
            break;
        case 4:
            D_800FC1DA = 0x100;
            D_800FBE4D = 1;
            func_8002CA14(D_800FBE40, 1);
            while (D_800FBE5C == 4) {
                func_800149AC(1);
            }
            break;
        case 5:
            D_800FC1DA = 0x100;
            D_800FBE4D = 1;
            func_8002CA14(D_800FBE40, 2);
            while (D_800FBE5C == 5) {
                func_800149AC(1);
            }
            break;
        case 6:
            D_800FC1DA = 0x100;
            D_800FBE4D = 1;
            func_8002CA14(D_800FBE40, 3);
            while (D_800FBE5C == 6) {
                func_800149AC(1);
            }
            break;
        case 9:
            D_800FC1DA = 0x80;
            D_800FBE4D = 1;
            func_8002CA14(D_800FBE40, 4);
            while (D_800FBE5C == 9) {
                func_800149AC(1);
            }
            break;
        case 7:
            for (i = 0; i < 25; i++) {
                func_8002CE28();
                func_800149AC(1);
            }
            if (D_800FBE5C == 7) {
                D_800FBE5C++;
            }
        case 8:
            if (D_800FBE4E == 0 && D_800FBE5A == 0) {
                D_800FBE44 = 0;
            }
            while (D_800FBE5C == 8) {
                if (func_8002CCF8() == 1) {
                    D_800FC1DE = 1;
                    D_800FC1DC = 1;
                    D_800FBE54 = D_801028D2;
                    D_800FBE42 = D_800F958C;
                    func_8008DDA0();
                    func_8008D060();
                    func_8002CB98(0);
                    if (D_800FBE5A == 0) {
                        D_800FBE52 = 0x77;
                    } else {
                        D_800FBE52 = D_800FBE5A - 1;
                    }
                    D_800FBE50 = D_800FBE52 << 8;
                    if (D_800FBE4E == 1) {
                        D_800FBE58 = D_800FBE5A;
                    } else {
                        D_800FBE58 = 0;
                    }
                    D_800FC1DA = 0x100;
                    func_80088C80();
                    if (D_800FBE54 != D_801028D2 && (s8)D_800FBE54 < 0) {
                        func_80076CD8(D_800FBE54 & 0x7F);
                        func_80077188(D_800FBE42);
                    }
                    func_8002CC28();
                    func_80013AF4();
                    D_800FC1DE = 0;
                    D_800FC1DC = 0;
                    if (D_800FB536 != 0) {
                        func_8008D0D8();
                    }
                    func_8008DF10();
                }
                func_800149AC(1);
            }
            D_800FBE44 = 1;
            break;
        case 10:
            D_800FBE5A = 0;
            D_800FBE4E = 0;
            while (D_800FBE5C == 10) {
                func_8002CE28();
                func_800149AC(1);
            }
            break;
        }
    }
}
