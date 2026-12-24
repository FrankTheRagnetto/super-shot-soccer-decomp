/* special_fx_01_play - Plays the on-screen effect of special-shot kind 1 (the special lob) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 1 belongs to teams 4 (record 10), 21 and 27 (shots 0x03-0x05). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3B00[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80051C50();
int func_8005982C();
int func_8005994C();
int func_8005B820();
int func_8005DC64();
int func_8005EDD8();
int func_80061EDC();
int func_800623C8();
int func_80062768();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80051D30(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B00[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x57C);
        *((u8 *)p + 0x57A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x57C);
        *((u8 *)p + 0x57A) = 2;
    } else {
        *((u8 *)p + 0x57A) = 100;
    }
    *((u8 *)p + 0x436) = arg2;
    func_80051C50(p, &s, arg1, *((u8 *)p + 0x57A));
    while (1) {
        if (s.flags & 1) {
            *((u8 *)p + 0xA) = arg2;
            if (func_80061EDC(p, s.b, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *((u8 *)p + 0x43) = arg2;
            if (func_8005DC64((u8 *)p + 0xC, s.a, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_8005EDD8((u8 *)p + 0x44, s.c, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_8005B820((u8 *)p + 0x438, s.d, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            *((u8 *)p + 0x577) = arg2;
            if (func_800623C8((u8 *)p + 0x508, s.e, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFEF;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)((u8 *)p + 0x578), *((u8 *)p + 0x57A));
        if (s.flags == 0 && (r & 1)) {
            func_80062768();
            break;
        }
        func_8005994C(*(u16 *)((u8 *)p + 0x578), *((u8 *)p + 0x57A));
        func_800149AC(1);
        func_8005982C((u8 *)p + 0x578, *((u8 *)p + 0x57A));
    }
    func_80071F1C(u, *((u8 *)p + 0x57A));
    func_8005147C(*((u8 *)p + 0x57A));
}
