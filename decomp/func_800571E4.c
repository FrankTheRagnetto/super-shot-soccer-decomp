/* special_fx_25_run - Plays the on-screen effect of special-move kind 25 (the defensive wall of Slovenia, Italy and Russia): a 3D shape with an animated picture at the aimed spot and a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3CA0[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800A0F88();
int func_8005713C();
int func_8005FBD4();
int func_80061120();
int func_80071CBC();
int func_8005994C();
int func_800149AC();
int func_8005982C();
int func_80071F1C();
int func_8005147C();

void func_800571E4(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CA0[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x30);
        *(p + 0x2E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x30);
        *(p + 0x2E) = 2;
    } else {
        *(p + 0x2E) = 100;
    }
    *(p + 0xE) = arg2;
    func_8005713C(p, &s, arg1, *(p + 0x2E));
    while (1) {
        if (s.flags & 2) {
            if (func_8005FBD4(p, s.b, *(p + 0x2E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 1) {
            if (func_80061120(p + 0x10, s.a, *(p + 0x2E))) {
                s.flags &= 0xFFFE;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0x2C), *(p + 0x2E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0x2C), *(p + 0x2E));
        func_800149AC(1);
        func_8005982C(p + 0x2C, *(p + 0x2E));
    }
    func_80071F1C(u, *(p + 0x2E));
    func_8005147C(*(p + 0x2E));
}
