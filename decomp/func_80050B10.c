/* ball_trap_touch_and_follow - The controlling touch of a trap: the ball drops off the player's body toward a spot just ahead of him, he runs with it and takes it at his feet when it is low and close enough; a powerful special shot knocks him over instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Vec2 { s32 x; s32 y; } Vec2;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 f6; s16 f8; s16 fA; u8 padC[0x18 - 0xC];
    s32 x; s32 y; s32 z; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34;
    u8 pad38[0x44 - 0x38]; s32 f44; s32 f48; s32 f4C; u8 pad50[0x6E - 0x50];
    u16 f6E; u8 f70; u8 pad71[3]; s16 f74; u8 pad76[0x100 - 0x76];
} Obj;
extern Obj D_800F7D28[24];
extern s32 D_800FC3E0;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
s32 func_80046084(u8);
void func_8004F69C(u8);
void func_8004EF9C(Obj *, u8, u8, u8);
void func_8002E9EC(u8, u8, u8);
s16 func_8005141C();
s16 func_8004C9E4(s16, s16, s16);
s32 func_80075D48(s32, s32);
s32 func_80075D64(s32, s32);
s32 SquareRoot0_v3(s32);
Vec2 func_8002E0E8(Obj *, u16);
Vec2 func_8002E21C(Obj *, u16, s32, s32, s32, Vec2);
s32 rsin(s32);
s32 rcos_v3(s32);
s16 func_8004B5D0(Obj *, s32, s32);
s32 func_8004B634(Obj *, s32, s32);
s32 func_8004D7DC(s32, s32, u16);
void func_800149AC(s32);
u8 func_8004E038(Obj *, s8);
void func_8004DE70(Obj *, u8, s32, s32, s32, u16);
void func_8004B9B0(Obj *, u8, u8);
void func_80030324(Obj *, u8, s16, u16, s32, s32);
void func_80051128(u8, s32, s32);
u16 func_8004CB38(s16, s16);

void func_80050B10(Obj *arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4, s16 arg5, s16 arg6)
{
    Vec2 p;
    s32 n;
    s16 angle;
    s32 kind;
    s32 v;
    s32 w;
    s32 m;
    s32 d;

    if (func_80046084(arg1) == 1) {
        func_8004F69C(arg1);
        return;
    }
    D_800FC3E0 = 0x10;
    D_800F0EE5 = arg1;
    D_800F7C71 = arg1;
    func_8004EF9C(arg0, arg1, 6, 3);
    if (arg1 != 0 && arg1 != 0xB) {
        func_8002E9EC(6, arg1, 0);
    }
    kind = arg0->f6E & 0xFE;
    angle = func_8004C9E4(arg0->fA, func_8004C9E4(arg5, func_8005141C(arg0, arg1), 0x100), arg6);
    if (arg3 == 1) {
        arg0->f30 = func_80075D48(arg0->f30, 0xB33);
        arg0->f34 = -(arg0->f30 / arg2);
    } else {
        v = func_80075D48(arg0->f2C, 0xCCC);
        if (v < arg0->f30) {
            arg0->f30 = v;
        }
    }
    arg0->heading = arg0->f6 = angle;
    D_800F7D28[23].f28 = 0x2000;
    D_800F7D28[23].f24 = 0;
    n = SquareRoot0_v3(func_80075D64(D_800F7D28[23].z, 0x2000) >> 11);
    if (n == 0) {
        n = 1;
    }
    if (kind == 0xB4) {
        arg0->f74 = 0x800 / n;
    }
    if (kind == 0xB6) {
        arg0->f74 = 0xB00 / n;
    }
    p = func_8002E0E8(arg0, arg2);
    m = n - arg2;
    if (m <= 0) {
        m = 1;
    }
    p = func_8002E21C(arg0, m, arg0->f30, arg0->f48, arg0->f4C, p);
    p.x -= func_80075D48(rsin(angle), arg4);
    p.y -= func_80075D48(rcos_v3(angle), arg4);
    D_800F7D28[23].heading = func_8004B5D0(&D_800F7D28[23], p.x, p.y);
    d = func_8004B634(&D_800F7D28[23], p.x, p.y);
    D_800F7D28[23].f34 = -0x999;
    w = func_8004D7DC(d, 0x999, n);
    if (w > 0x32000) {
        w = 0x32000;
    }
    D_800F7D28[23].f30 = w;
    func_800149AC(arg2);
    v = arg0->f30;
    if (v < arg0->f44) {
        v = arg0->f44;
    }
    if (kind == 0xCC || kind == 0xCE) {
        func_8004DE70(arg0, arg1, v, arg0->f48, arg0->f4C, func_8004E038(arg0, 0));
        func_800149AC(1);
    } else if (kind != 0xB4) {
        func_8004DE70(arg0, arg1, v, arg0->f48, arg0->f4C, 0);
        func_800149AC(1);
    }
    while (1) {
        func_800149AC(1);
        if (D_800F0EE5 != arg1) {
            break;
        }
        if (kind == 0xB4 && !(arg0->f70 & 0x80)) {
            func_8004DE70(arg0, arg1, arg0->f44, arg0->f48, arg0->f4C, 0);
        }
        if (D_800F7D28[23].z <= 0x1B4E7 && D_800E9780[arg1] < 0x2E69) {
            if (arg1 != 0 && arg1 != 0xB) {
                func_8004B9B0(arg0, 5, arg1);
            }
            func_80030324(arg0, arg1, arg0->heading, 8, 0x1CCC, 0x369D0);
            func_80051128(arg1, -0xA000, 0);
            return;
        }
        if (D_800E9780[arg1] < 0xB64) {
            p = func_8002E0E8(arg0, 8);
            p.x -= func_80075D48(rsin(arg0->heading), 0x44444);
            p.y -= func_80075D48(rcos_v3(arg0->heading), 0x44444);
            D_800F7D28[23].heading = func_8004B5D0(&D_800F7D28[23], p.x, p.y);
            d = func_8004B634(&D_800F7D28[23], p.x, p.y);
            D_800F7D28[23].f34 = -0x999;
            D_800F7D28[23].f30 = func_8004D7DC(d, 0x999, 8);
        } else {
            if ((s16)func_8004CB38(arg0->heading, D_800F9560[arg1]) >= 0xE3) {
                break;
            }
            arg0->heading = D_800F9560[arg1];
        }
    }
}
