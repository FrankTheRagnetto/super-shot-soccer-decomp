/* special_fx_14_play - Plays the on-screen effect of special-shot kind 14 (a special during which the ball is hidden) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 14 belongs to teams 10, 27 (record 9) and 34, slot 1 (shots 0x2A-0x2C). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3BF4[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80054D2C();
int func_8005982C();
int func_8005994C();
int func_8005BDC4();
int func_80066EFC();
int func_8006B6D0();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80054E70(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3BF4[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x810);
        *(p + 0x80E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x810);
        *(p + 0x80E) = 2;
    } else {
        *(p + 0x80E) = 100;
    }
    *(p + 0x2A6) = arg2;
    *(p + 0x2EB) = arg2;
    *(p + 0x80A) = arg2;
    func_80054D2C(p, &s, arg1, *(p + 0x80E));
    while (1) {
        if (s.flags & 1) {
            if (func_80066EFC(p, s.a, *(p + 0x80E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_8006B6D0(p + 0x2A8, s.b, *(p + 0x80E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005BDC4(p + 0x2EC, s.c, *(p + 0x80E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x80C), *(p + 0x80E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x80C), *(p + 0x80E));
        func_800149AC(1);
        func_8005982C(p + 0x80C, *(p + 0x80E));
    }
    func_80071F1C(u, *(p + 0x80E));
    func_8005147C(*(p + 0x80E));
}
