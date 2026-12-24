/* special_fx_19_run - Plays the effect of special-move kind 19, the special pass (France, Croatia, Belgium; probably "Tricolor Beam" / "Adriatic Flash" / "Blue Bird"): a glowing ribbon on the ball and, each time the pass is kicked, a rising shape on the kicker with the team sound. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3C40[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
extern u8 D_800FC3E8;
extern u8 D_800FC3E9;
extern u8 D_80102842;
extern u8 D_80102843;
int func_800149AC();
int func_8005147C();
int func_80055EB8();
int func_8005982C();
int func_8005994C();
int func_8005A464();
int func_8005D2B0();
int func_80070B90();
int func_80070B9C();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80055F7C(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    u8 *q;
    u8 *q2;
    s32 u;
    s32 r;

    s = D_800D3C40[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0xB50);
        *(p + 0xB4E) = 1;
        q = &D_800FC3E8;
        q2 = &D_80102842;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0xB50);
        *(p + 0xB4E) = 2;
        q = &D_800FC3E9;
        q2 = &D_80102843;
    } else {
        *(p + 0xB4E) = 100;
        q = 0;
    }
    func_80055EB8(p, &s, arg1, *(p + 0xB4E));
    while (1) {
        if (s.flags & 1) {
            if (func_8005D2B0(p, s.a, *(p + 0xB4E))) {
                s.flags &= 0xFFFE;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)(p + 0xB4C), *(p + 0xB4E));
        if (q != 0 && *q != 0) {
            func_80070B90(p + 0xB3C, s.b, *q2);
            func_8005A464(arg3, *(p + 0xB4E));
            *q = 0;
        }
        func_80070B9C(p + 0xB3C, s.b, *(p + 0xB4E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)(p + 0xB4C), *(p + 0xB4E));
        func_800149AC(1);
        func_8005982C(p + 0xB4C, *(p + 0xB4E));
    }
    func_80071F1C(u, *(p + 0xB4E));
    func_8005147C(*(p + 0xB4E));
}
