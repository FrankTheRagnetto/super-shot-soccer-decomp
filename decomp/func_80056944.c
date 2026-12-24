/* special_fx_22_run - Plays the effect of special-move kind 22, the "Charge" tackle of Uruguay, Costa Rica and Argentina: a 3D piece, glowing five-sided rings around the player and a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3C6C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_800567E0();
int func_8005982C();
int func_8005994C();
int func_8005FBD4();
int func_80062ED4();
int func_80065D94();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80056944(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C6C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x67C);
        *(p + 0x67A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x67C);
        *(p + 0x67A) = 2;
    } else {
        *(p + 0x67A) = 100;
    }
    *(p + 0xCA) = arg2;
    *(p + 0x667) = arg2;
    *(p + 0x676) = arg2;
    func_800567E0(p, &s, arg1, *(p + 0x67A));
    while (1) {
        if (s.flags & 1) {
            *(p + 0xCA) = arg2;
            if (func_80062ED4(p, s.a, *(p + 0x67A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *(p + 0x667) = arg2;
            if (func_80065D94(p + 0xCC, s.b, *(p + 0x67A))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005FBD4(p + 0x668, s.c, *(p + 0x67A))) {
                s.flags &= 0xFFFB;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x678), *(p + 0x67A));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x678), *(p + 0x67A));
        func_800149AC(1);
        func_8005982C(p + 0x678, *(p + 0x67A));
    }
    func_80071F1C(u, *(p + 0x67A));
    func_8005147C(*(p + 0x67A));
}
