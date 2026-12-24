/* special_fx_28_run - Plays the effect of special-move kind 28 (Senegal, Ireland, Ecuador): a row of 30 small pieces, a rising shape, a 3D piece, sparkles around the ball and one more piece. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3CD0[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80057C00();
int func_8005982C();
int func_8005994C();
int func_8005FBD4();
int func_80060A74();
int func_8006365C();
int func_80066EFC();
int func_8006D324();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80057E0C(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CD0[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0xE38);
        *((u8 *)p + 0xE36) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0xE38);
        *((u8 *)p + 0xE36) = 2;
    } else {
        *((u8 *)p + 0xE36) = 100;
    }
    *((u8 *)p + 0x37C) = arg2;
    *((u8 *)p + 0x38E) = arg2;
    *((u8 *)p + 0x636) = arg2;
    *((u8 *)p + 0xE32) = arg2;
    func_80057C00(p, &s, arg1, *((u8 *)p + 0xE36));
    while (1) {
        if (s.flags & 1) {
            if (func_8006D324(p, s.a, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_8005FBD4((u8 *)p + 0x380, s.b, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            *((u8 *)p + 0x636) = arg2;
            if (func_80066EFC((u8 *)p + 0x390, s.c, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_80060A74((u8 *)p + 0x638, s.d, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            *((u8 *)p + 0xE32) = arg2;
            if (func_8006365C((u8 *)p + 0x80C, s.e, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFEF;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)((u8 *)p + 0xE34), *((u8 *)p + 0xE36));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)((u8 *)p + 0xE34), *((u8 *)p + 0xE36));
        func_800149AC(1);
        func_8005982C((u8 *)p + 0xE34, *((u8 *)p + 0xE36));
    }
    func_80071F1C(u, *((u8 *)p + 0xE36));
    func_8005147C(*((u8 *)p + 0xE36));
}
