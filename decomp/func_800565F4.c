/* special_fx_21_run - Plays the on-screen effect of special-move kind 21 (a no-ball move of Korea, Portugal and Mexico, probably "Tiger Charge" / "Shark Splash" / "Sidewinder"): a 3D piece plus a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3C60[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80056500();
int func_8005982C();
int func_8005994C();
int func_8005FBD4();
int func_80066EFC();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_800565F4(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C60[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x2BC);
        *(p + 0x2BA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x2BC);
        *(p + 0x2BA) = 2;
    } else {
        *(p + 0x2BA) = 100;
    }
    *(p + 0x2A6) = arg2;
    *(p + 0x2B6) = arg2;
    func_80056500(p, &s, arg1, *(p + 0x2BA));
    while (1) {
        if (s.flags & 1) {
            *(p + 0x2A6) = arg2;
            if (func_80066EFC(p, s.a, *(p + 0x2BA))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_8005FBD4(p + 0x2A8, s.b, *(p + 0x2BA))) {
                s.flags &= 0xFFFD;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x2B8), *(p + 0x2BA));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x2B8), *(p + 0x2BA));
        func_800149AC(1);
        func_8005982C(p + 0x2B8, *(p + 0x2BA));
    }
    func_80071F1C(u, *(p + 0x2BA));
    func_8005147C(*(p + 0x2BA));
}
