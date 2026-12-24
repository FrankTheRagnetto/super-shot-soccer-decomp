/* special_fx_02_play - Plays the on-screen effect of special-shot kind 2 (a special shot aimed off to one side) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 2 belongs to teams 11 and 19 (shots 0x06-0x07). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3B18[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80051FF0();
int func_8005982C();
int func_8005994C();
int func_8005A638();
int func_8005ABCC();
int func_8005B820();
int func_80062768();
int func_8006AAB4();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_8005215C(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B18[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x2FC);
        *((u8 *)p + 0x2FA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x2FC);
        *((u8 *)p + 0x2FA) = 2;
    } else {
        *((u8 *)p + 0x2FA) = 100;
    }
    *((u8 *)p + 0x2D) = arg2;
    *((u8 *)p + 0x2AC) = arg2;
    *((u8 *)p + 0x2F4) = arg2;
    func_80051FF0(p, &s, arg1, *((u8 *)p + 0x2FA));
    while (1) {
        if (s.flags & 2) {
            if (func_8005B820((u8 *)p + 0x30, s.b, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 1) {
            if (func_8005ABCC(p, s.a, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 4) {
            if (func_8005A638((u8 *)p + 0x100, s.c, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_8006AAB4((u8 *)p + 0x268, s.d, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            if (func_8006AAB4((u8 *)p + 0x2B0, s.e, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFEF;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)((u8 *)p + 0x2F8), *((u8 *)p + 0x2FA));
        if (s.flags == 0 && (r & 1)) {
            func_80062768();
            break;
        }
        func_8005994C(*(u16 *)((u8 *)p + 0x2F8), *((u8 *)p + 0x2FA));
        func_800149AC(1);
        func_8005982C((u8 *)p + 0x2F8, *((u8 *)p + 0x2FA));
    }
    func_80071F1C(u, *((u8 *)p + 0x2FA));
    func_8005147C(*((u8 *)p + 0x2FA));
}
