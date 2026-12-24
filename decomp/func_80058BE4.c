/* special_fx_32_run - Plays the effect of special-move kind 32 (Paraguay, Germany, Tunisia): two flat pictures and one more piece. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3ACC[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80058B5C();
int func_8005982C();
int func_8005994C();
int func_8005F4A0();
int func_80064710();
int func_80064A1C();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80058BE4(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3ACC[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x70);
        *(p + 0x6E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x70);
        *(p + 0x6E) = 2;
    } else {
        *(p + 0x6E) = 100;
    }
    *(p + 0x6) = arg2;
    *(p + 0xE) = arg2;
    func_80058B5C(p, &s, arg1, *(p + 0x6E));
    while (1) {
        if (s.flags & 1) {
            if (func_80064710(p, s.a, *(p + 0x6E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_80064A1C(p + 0x8, s.b, *(p + 0x6E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005F4A0(p + 0x10, s.c, *(p + 0x6E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x6C), *(p + 0x6E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x6C), *(p + 0x6E));
        func_800149AC(1);
        func_8005982C(p + 0x6C, *(p + 0x6E));
    }
    func_80071F1C(u, *(p + 0x6E));
    func_8005147C(*(p + 0x6E));
}
