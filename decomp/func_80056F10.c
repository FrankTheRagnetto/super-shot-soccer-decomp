/* special_fx_24_run - Plays the on-screen effect of special-move kind 24 (the "wall" defence of Denmark, South Africa and China, probably "Viking Ship" / "Golden Wall" / "Great Wall"): a 3D shape at the aimed spot, a cloud of particles and a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3C8C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80056E24();
int func_8005982C();
int func_8005994C();
int func_8005FBD4();
int func_80061120();
int func_800614A0();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80056F10(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C8C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x224);
        *(p + 0x222) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x224);
        *(p + 0x222) = 2;
    } else {
        *(p + 0x222) = 100;
    }
    func_80056E24(p, &s, arg1, *(p + 0x222));
    while (1) {
        if (s.flags & 4) {
            *(p + 0xE) = arg2;
            if (func_8005FBD4(p, s.c, *(p + 0x222))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 1) {
            if (func_80061120(p + 0x10, s.a, *(p + 0x222))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_800614A0(p + 0x2C, s.b, *(p + 0x222))) {
                s.flags &= 0xFFFD;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x220), *(p + 0x222));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x220), *(p + 0x222));
        func_800149AC(1);
        func_8005982C(p + 0x220, *(p + 0x222));
    }
    func_80071F1C(u, *(p + 0x222));
    func_8005147C(*(p + 0x222));
}
