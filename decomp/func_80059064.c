/* special_fx_33_run - Plays the common follow-up effect at the ball after a special shot ends (bursts of flying bits around where the ball is), with its sounds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3D08[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int func_800149AC();
int func_8005147C();
int func_80058E14();
int func_8005982C();
int func_8005994C();
int func_80060110();
int func_80062194();
int func_80062768();
int func_800700D4();
int func_80071CBC();
int func_80071F1C();
int func_800A0F88();

void func_80059064(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3D08[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        func_800A0F88(p, 0, 0x1A38);
        *((u8 *)p + 0x1A36) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        func_800A0F88(p, 0, 0x1A38);
        *((u8 *)p + 0x1A36) = 2;
    } else {
        *((u8 *)p + 0x1A36) = 100;
    }
    *((u8 *)p + 0xEB) = arg2;
    *((u8 *)p + 0x96A) = arg2;
    *((u8 *)p + 0x11CE) = arg2;
    *((u8 *)p + 0x1A32) = arg2;
    func_80058E14(p, &s, arg1, *((u8 *)p + 0x1A36));
    func_80062768();
    while (1) {
        if (s.flags & 1) {
            if (func_80060110(p, s.a, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (func_80062194((u8 *)p + 0xEC, s.b, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (func_800700D4((u8 *)p + 0x108, s.c, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (func_800700D4((u8 *)p + 0x96C, s.d, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            if (func_800700D4((u8 *)p + 0x11D0, s.e, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFEF;
            }
        }
        r = func_80071CBC(arg0, u, &t, *(u16 *)((u8 *)p + 0x1A34), *((u8 *)p + 0x1A36));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        func_8005994C(*(u16 *)((u8 *)p + 0x1A34), *((u8 *)p + 0x1A36));
        func_800149AC(1);
        func_8005982C((u8 *)p + 0x1A34, *((u8 *)p + 0x1A36));
    }
    func_80071F1C(u, *((u8 *)p + 0x1A36));
    func_8005147C(*((u8 *)p + 0x1A36));
}
