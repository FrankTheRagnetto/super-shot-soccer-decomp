/* special_fx_15_play - Plays the on-screen effect of special-shot kind 15 (the charge that knocks over everyone close) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 15 belongs to teams 17 and 30 (shots 0x2D-0x2E). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S6;

extern S6 D_800D3C08[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800A0F88();
int func_800550A4();
int func_80069A28();
int func_8005F6C8();
int func_8005BDC4();
int func_80071CBC();
int func_8005994C();
int func_800149AC();
int func_8005982C();
int func_80071F1C();
int func_8005147C();

void func_80055198(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S6 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C08[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x720);
        *(p + 0x71E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x720);
        *(p + 0x71E) = 2;
    } else {
        *(p + 0x71E) = 100;
    }
    *(p + 0x17E) = arg2;
    *(p + 0x1F8) = arg2;
    *(p + 0x71A) = arg2;
    func_800550A4(p, &s, arg1, *(p + 0x71E));
    while (1) {
        if (s.flags & 1) {
            if (func_80069A28(p, s.a, *(p + 0x71E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_8005F6C8(p + 0x180, s.b, *(p + 0x71E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005BDC4(p + 0x1FC, s.c, *(p + 0x71E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x71C), *(p + 0x71E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x71C), *(p + 0x71E));
        func_800149AC(1);
        func_8005982C(p + 0x71C, *(p + 0x71E));
    }
    func_80071F1C(u, *(p + 0x71E));
    func_8005147C(*(p + 0x71E));
}
