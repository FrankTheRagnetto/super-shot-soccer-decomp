/* special_fx_00_play - Plays the on-screen effect of special-shot kind 0 (probably the plain special power shot) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 0 belongs to teams 12, 20 (record 8) and 34 (shots 0x00-0x02). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; u8 g; u8 h; } S4;

extern S4 D_800D3AE0[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_800516C8();
int func_8005982C();
int func_8005994C();
int func_8005ABCC();
int func_8005B458();
int func_8005D2B0();
int func_8005D878();
int func_8005DC64();
int func_8005EDD8();
int func_8006EDA0();
int func_800710D4();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_800518DC(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3AE0[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x3210);
        *(p + 0x320E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x3210);
        *(p + 0x320E) = 2;
    } else {
        *(p + 0x320E) = 100;
    }
    *(p + 0x2D) = arg2;
    *(p + 0xFF6) = arg2;
    *(p + 0x1C66) = arg2;
    func_800516C8(p, &s, arg1, *(p + 0x320E));
    while (1) {
        if (s.flags & 1) {
            if (func_8005ABCC(p, s.a, *(p + 0x320E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_8005D2B0(p + 0x74, s.b, *(p + 0x320E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 8) {
            if (func_8005B458(p + 0x30, s.d, *(p + 0x320E))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 4) {
            if (func_8005D878(p + 0xBB0, s.c, *(p + 0x320E))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 32) {
            if (func_8005EDD8(p + 0xC04, s.f, *(p + 0x320E))) {
                s.flags &= 0xFFDF;
            }
        }
        if (s.flags & 16) {
            *(p + 0xC03) = arg2;
            if (func_8005DC64(p + 0xBCC, s.e, *(p + 0x320E))) {
                s.flags &= 0xFFEF;
            }
        }
        if (s.flags & 64) {
            if (func_8006EDA0(p + 0xFF8, s.g, *(p + 0x320E))) {
                s.flags &= 0xFFBF;
            }
        }
        if (s.flags & 128) {
            if (func_800710D4(p + 0x1C68, s.h, *(p + 0x320E))) {
                s.flags &= 0xFF7F;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x320C), *(p + 0x320E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x320C), *(p + 0x320E));
        func_800149AC(1);
        func_8005982C(p + 0x320C, *(p + 0x320E));
    }
    func_80071F1C(u, *(p + 0x320E));
    func_8005147C(*(p + 0x320E));
}
