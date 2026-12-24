/* special_fx_11_play - Plays the on-screen effect of special-shot kind 11 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 11 belongs to team 0 (record 9) and team 21 (record 8) (shots 0x21-0x22). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3BD0[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_800543D0();
int func_8005982C();
int func_8005994C();
int func_8005B820();
int func_8005BDC4();
int func_8006365C();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_800544AC(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3BD0[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0xC1C);
        *(p + 0xC1A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0xC1C);
        *(p + 0xC1A) = 2;
    } else {
        *(p + 0xC1A) = 100;
    }
    *(p + 0x51E) = arg2;
    *(p + 0xB46) = arg2;
    func_800543D0(p, &s, arg1, *(p + 0xC1A));
    while (1) {
        if (s.flags & 1) {
            if (func_8005BDC4(p, s.a, *(p + 0xC1A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *(p + 0xB46) = arg2;
            if (func_8006365C(p + 0x520, s.b, *(p + 0xC1A))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005B820(p + 0xB48, s.c, *(p + 0xC1A))) {
                s.flags &= 0xFFFB;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0xC18), *(p + 0xC1A));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0xC18), *(p + 0xC1A));
        func_800149AC(1);
        func_8005982C(p + 0xC18, *(p + 0xC1A));
    }
    func_80071F1C(u, *(p + 0xC1A));
    func_8005147C(*(p + 0xC1A));
}
