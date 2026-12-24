/* special_fx_17_run - Plays the on-screen effect of special-move kind 17 (Uruguay's and Portugal's second move, probably "La Plata Dribble" / "Ocean Wave") for the team that used it, frame by frame with its sounds, until every piece has finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3C1C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80055664();
int func_8005982C();
int func_8005994C();
int func_8005B820();
int func_8005BDC4();
int func_80062830();
int func_80062ED4();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_800557BC(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C1C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x6F8);
        *(p + 0x6F6) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x6F8);
        *(p + 0x6F6) = 2;
    } else {
        *(p + 0x6F6) = 100;
    }
    *(p + 0x36) = arg2;
    *(p + 0x6F2) = arg2;
    *(p + 0x556) = arg2;
    func_80055664(p, &s, arg1, *(p + 0x6F6));
    while (1) {
        if (s.flags & 1) {
            if (func_80062830(p, s.a, *(p + 0x6F6))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_8005BDC4(p + 0x38, s.b, *(p + 0x6F6))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005B820(p + 0x558, s.c, *(p + 0x6F6))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_80062ED4(p + 0x628, s.d, *(p + 0x6F6))) {
                s.flags &= 0xFFF7;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x6F4), *(p + 0x6F6));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x6F4), *(p + 0x6F6));
        func_800149AC(1);
        func_8005982C(p + 0x6F4, *(p + 0x6F6));
    }
    func_80071F1C(u, *(p + 0x6F6));
    func_8005147C(*(p + 0x6F6));
}
