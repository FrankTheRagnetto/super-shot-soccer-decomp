/* special_fx_03_play - Plays the on-screen effect of special-shot kind 3 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 3 belongs to teams 4 (slot 2), 6 (slot 1) and 24 (shots 0x09-0x0B). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3B30[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80052418();
int func_8005982C();
int func_8005994C();
int func_8005A638();
int func_8005ABCC();
int func_8005B820();
int func_80060A74();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_800524E4(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B30[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x440);
        *(p + 0x43E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x440);
        *(p + 0x43E) = 2;
    } else {
        *(p + 0x43E) = 100;
    }
    *(p + 0x2D) = arg2;
    func_80052418(p, &s, arg1, *(p + 0x43E));
    while (1) {
        if (s.flags & 1) {
            if (func_8005ABCC(p, s.a, *(p + 0x43E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_8005A638(p + 0x30, s.b, *(p + 0x43E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 8) {
            if (func_80060A74(p + 0x268, s.d, *(p + 0x43E))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 4) {
            if (func_8005B820(p + 0x198, s.c, *(p + 0x43E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x43C), *(p + 0x43E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x43C), *(p + 0x43E));
        func_800149AC(1);
        func_8005982C(p + 0x43C, *(p + 0x43E));
    }
    func_80071F1C(u, *(p + 0x43E));
    func_8005147C(*(p + 0x43E));
}
