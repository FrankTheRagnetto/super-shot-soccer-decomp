/* special_fx_07_play - Plays the on-screen effect of special-shot kind 7 (the freeze shot: very fast flat drive) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 7 belongs to team 8 (record 5) and team 33 (record 1), both in slot 6 (shots 0x15-0x16). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; u8 g; u8 h; } S8;

extern S8 D_800D3B7C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_8005331C();
int func_8005982C();
int func_8005994C();
int func_8005B094();
int func_8005D2B0();
int func_8005EDD8();
int func_8006D004();
int func_8006FCF4();
int func_800710D4();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80053488(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B7C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x24FC);
        *((u8 *)p + 0x24FA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x24FC);
        *((u8 *)p + 0x24FA) = 2;
    } else {
        *((u8 *)p + 0x24FA) = 100;
    }
    *((u8 *)p + 0xB4A) = arg2;
    *((u8 *)p + 0xB52) = arg2;
    *((u8 *)p + 0xF52) = arg2;
    func_8005331C(p, &s, arg1, *((u8 *)p + 0x24FA));
    while (1) {
        if (s.flags & 4) {
            if (func_8005D2B0((u8 *)p + 0x8, s.b, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_8006D004((u8 *)p + 0xB44, s.c, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            if (func_8006D004((u8 *)p + 0xB4C, s.d, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFEF;
            }
        }
        if (s.flags & 32) {
            if (func_8005B094((u8 *)p + 0xB54, s.e, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFDF;
            }
        }
        if (s.flags & 1) {
            if (func_8006FCF4(p, s.a, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 128) {
            if (func_8005EDD8((u8 *)p + 0xB60, s.g, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFF7F;
            }
        }
        if (s.flags & 2) {
            if (func_800710D4((u8 *)p + 0xF54, s.h, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFFD;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)((u8 *)p + 0x24F8), *((u8 *)p + 0x24FA));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)((u8 *)p + 0x24F8), *((u8 *)p + 0x24FA));
        func_800149AC(1);
        func_8005982C((u8 *)p + 0x24F8, *((u8 *)p + 0x24FA));
    }
    func_80071F1C(u, *((u8 *)p + 0x24FA));
    func_8005147C(*((u8 *)p + 0x24FA));
}
