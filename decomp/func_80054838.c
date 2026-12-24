/* special_fx_12_play - Plays the on-screen effect of special-shot kind 12 (the steering run) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 12 belongs to teams 13 and 32 (shots 0x24-0x25). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3BDC[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_800546E0();
int func_8005982C();
int func_8005994C();
int func_8005BDC4();
int func_8006365C();
int func_80066EFC();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80054838(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3BDC[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0xDF4);
        *(p + 0xDF2) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0xDF4);
        *(p + 0xDF2) = 2;
    } else {
        *(p + 0xDF2) = 100;
    }
    *(p + 0x626) = arg2;
    *(p + 0xDEE) = arg2;
    func_800546E0(p, &s, arg1, *(p + 0xDF2));
    while (1) {
        if (s.flags & 1) {
            *(p + 0x626) = arg2;
            if (func_8006365C(p, s.a, *(p + 0xDF2))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *(p + 0x8CE) = arg2;
            if (func_80066EFC(p + 0x628, s.b, *(p + 0xDF2))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005BDC4(p + 0x8D0, s.c, *(p + 0xDF2))) {
                s.flags &= 0xFFFB;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0xDF0), *(p + 0xDF2));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0xDF0), *(p + 0xDF2));
        func_800149AC(1);
        func_8005982C(p + 0xDF0, *(p + 0xDF2));
    }
    func_80071F1C(u, *(p + 0xDF2));
    func_8005147C(*(p + 0xDF2));
}
