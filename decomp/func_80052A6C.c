/* special_fx_04_play - Plays the on-screen effect of special-shot kind 4 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 4 belongs to teams 16, 18 and 23 (shots 0x0C-0x0E). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } SE;

extern SE D_800D3B44[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_8005274C();
int func_8005982C();
int func_8005994C();
int func_8005A638();
int func_8005ABCC();
int func_8005E34C();
int func_8006C580();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80052A6C(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B44[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x5CC);
        *(p + 0x5CA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x5CC);
        *(p + 0x5CA) = 2;
    } else {
        *(p + 0x5CA) = 100;
    }
    *(p + 0x48) = arg2;
    *(p + 0x215) = arg2;
    *(p + 0x260) = arg2;
    *(p + 0x42D) = arg2;
    *(p + 0x45D) = arg2;
    func_8005274C(p, &s, arg1, *(p + 0x5CA));
    while (1) {
        func_8006C580(p, s.a, *(p + 0x5CA));
        if (s.flags & 1) {
            if (func_8005E34C(p + 0x4C, s.b, *(p + 0x5CA))) {
                s.flags &= 0xFFFE;
            }
        }
        func_8006C580(p + 0x218, s.c, *(p + 0x5CA));
        if (s.flags & 2) {
            if (func_8005E34C(p + 0x264, s.d, *(p + 0x5CA))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005ABCC(p + 0x430, s.e, *(p + 0x5CA))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_8005A638(p + 0x460, s.f, *(p + 0x5CA))) {
                s.flags &= 0xFFF7;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x5C8), *(p + 0x5CA));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x5C8), *(p + 0x5CA));
        func_800149AC(1);
        func_8005982C(p + 0x5C8, *(p + 0x5CA));
    }
    func_80071F1C(u, *(p + 0x5CA));
    func_8005147C(*(p + 0x5CA));
}
