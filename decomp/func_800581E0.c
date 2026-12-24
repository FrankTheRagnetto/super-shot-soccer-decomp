/* special_fx_29_run - Plays the effect of goalkeeper special kind 29 (Paraguay's and the Netherlands' keeper move, probably "Charisma Punch" / "Orange Smash"): a spinning flash on the ball, sprites and two more 3D pieces. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3CE8[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_800580C4();
int func_8005982C();
int func_8005994C();
int func_8005ABCC();
int func_8005EDD8();
int func_80062768();
int func_8006C580();
int func_8006CD20();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_800581E0(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CE8[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x494);
        *(p + 0x492) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x494);
        *(p + 0x492) = 2;
    } else {
        *(p + 0x492) = 100;
    }
    *(p + 0x48) = arg2;
    *(p + 0x79) = arg2;
    *(p + 0x46E) = arg2;
    *(p + 0x48F) = arg2;
    func_800580C4(p, &s, arg1, *(p + 0x492));
    while (1) {
        func_8006C580(p, s.a, *(p + 0x492));
        if (s.flags & 2) {
            if (func_8005ABCC(p + 0x4C, s.b, *(p + 0x492))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005EDD8(p + 0x7C, s.c, *(p + 0x492))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_8006CD20(p + 0x470, s.d, *(p + 0x492))) {
                s.flags &= 0xFFF7;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x490), *(p + 0x492));
        if (s.flags == 0 && (r & 1)) {
            func_80062768();
            break;
        }
        func_8005994C(*(u16 *)(p + 0x490), *(p + 0x492));
        func_800149AC(1);
        func_8005982C(p + 0x490, *(p + 0x492));
    }
    func_80071F1C(u, *(p + 0x492));
    func_8005147C(*(p + 0x492));
}
