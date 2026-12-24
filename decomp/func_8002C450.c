/* replay_goal_play - Shows the replay of a goal twice from different randomly chosen cameras, with the special-shot effects replayed too; the player can change camera with up or down on the pad, or skip it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef union { s16 v; struct { u8 a; u8 b; } c; } Tick;
typedef struct { u8 a; u8 b; u8 c; } Trio;

extern u8 D_800E9664;
extern u8 D_800F7C70;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u16 D_800F0FB0[];
extern u16 D_800FB58E;
extern u8 D_800FBE4C;
extern s8 D_800FBE4D;
extern s8 D_800FBE4E;
extern Tick D_800FBE50;
extern u16 D_800FBE52;
extern u16 D_800FBE58;
extern u16 D_800FBE5A;
extern u16 D_800FC1BC[];
extern u8 D_800FC1C0[];
extern s8 D_800FC1C2[];
extern u16 D_800FC1DA;
extern s8 D_800FC1DC;
extern Trio D_800FC374[2];
extern void D_800514F8(void);

void func_80014644(void (*)(void), s32, s32, s32, s32);
void func_800149AC(s32);
s32 func_80026490(s32);
s32 func_8002C3E0(u16);
void func_8002CB98();
void func_8002CC28(void);
void func_8002D0D0(Tick);
void func_80044F18(s32);
void func_80045DF4(u8, s32);
void func_80045EA0(u8, s32);
void func_80046964(void);
void func_800469C8(void);
u8 func_80075118(u8);
void func_80076CD8(u16);
s32 func_8008BC34(void);
void func_8008BC3C(void);
void func_80096710(s32);
void func_80096930(s32);

void func_8002C450(void) {
    u8 prev[2];
    s32 round;
    u8 cam;
    u16 k;
    s32 pad;
    u8 now;

    D_800FC1DA = 0x100;
    D_800FBE4D = 1;
    func_8002CB98(1);
    func_8008BC34();
    if (D_800FBE5A == 0) {
        D_800FBE52 = 0x77;
    } else {
        D_800FBE52 = D_800FBE5A - 1;
    }
    if (D_800FBE4E == 1) {
        D_800FBE58 = D_800FBE5A;
    } else {
        D_800FBE58 = 0;
    }
    func_80096710(0xF);
    D_800FC1DC = 0;
    cam = 0;
    round = 0;
    do {
        prev[0] = prev[1] = 0x6A;
        D_800FBE50.v = D_800FBE58 << 8;
        func_8002D0D0(D_800FBE50);
        k = func_80075118(8) + round * 8;
        if ((D_800FB58E == 5 || D_800FB58E == 9) && k == 2) {
            k = 3;
        }
        if ((D_800FB58E == 3 || D_800FB58E == 8 || D_800FB58E == 1 || D_800FB58E == 4 || D_800FB58E == 6) && k == 7) {
            k = 1;
        }
        func_80076CD8(k);
        if (func_8002C3E0(4) == -1) {
            break;
        }
        while (func_80026490(0) != 1) {
            if (D_800E9664 != 0) {
                switch (D_800E9664) {
                case 3:
                    if (D_800F7C70 == 0) {
                        pad = D_800F955C;
                    } else {
                        pad = D_800F955D;
                    }
                    break;
                case 1:
                    pad = D_800F955C;
                    break;
                case 2:
                    pad = D_800F955D;
                    break;
                }
                if (D_800F0FB0[pad] & 0x5000) {
                    k = ((k + 1) & 7) + round * 8;
                    if ((D_800FB58E == 5 || D_800FB58E == 9) && k == 2) {
                        k = 3;
                    }
                    if ((D_800FB58E == 3 || D_800FB58E == 8) && k == 7) {
                        k = 8;
                    }
                    func_80076CD8(k);
                }
            }
            func_8002D0D0(D_800FBE50);
            if (prev[0] != D_800FC1C0[0]) {
                prev[0] = D_800FC1C0[0];
                if (prev[0] != 0x6A) {
                    func_80014644(D_800514F8, 0xA, D_800FC1C2[0] & 0x7F, prev[0], D_800FC1BC[0]);
                    D_800FC374[0].a = prev[0] / 3;
                    D_800FC374[0].c = prev[0];
                } else {
                    if (D_800FC1C2[0] >= 0) {
                        func_80045DF4(D_800FC1C2[0] & 0x7F, D_800FC374[0].c);
                    } else {
                        func_80045EA0(D_800FC1C2[0] & 0x7F, D_800FC374[0].c);
                    }
                    D_800FC374[0].a = 0x6A;
                    D_800FC374[0].c = 0x6A;
                }
            }
            if (prev[1] != D_800FC1C0[1]) {
                prev[1] = D_800FC1C0[1];
                if (prev[1] != 0x6A) {
                    func_80014644(D_800514F8, 0xB, D_800FC1C2[1] & 0x7F, prev[1], D_800FC1BC[1]);
                    D_800FC374[1].a = prev[1] / 3;
                    D_800FC374[1].c = prev[1];
                } else {
                    if (D_800FC1C2[1] >= 0) {
                        func_80045DF4(D_800FC1C2[1] & 0x7F, D_800FC374[1].c);
                    } else {
                        func_80045EA0(D_800FC1C2[1] & 0x7F, D_800FC374[1].c);
                    }
                    D_800FC374[1].a = 0x6A;
                    D_800FC374[1].c = 0x6A;
                }
            }
            if (cam != D_800FBE4C) {
                cam = D_800FBE4C;
                if (cam == 1) {
                    func_80046964();
                } else {
                    func_800469C8();
                }
            }
            D_800FBE50.v += D_800FC1DA;
            if (D_800FBE50.c.b >= 0x78) {
                D_800FBE50.c.b = 0;
            }
            if (D_800FBE50.c.b == D_800FBE52) {
                break;
            }
            func_800149AC(1);
        }
        func_80044F18(1);
        if (func_8002C3E0(4) == -1) {
            break;
        }
        round++;
    } while (round < 2);
    func_80096930(0xF);
    func_80044F18(1);
    func_8008BC3C();
    func_8002CC28();
}
