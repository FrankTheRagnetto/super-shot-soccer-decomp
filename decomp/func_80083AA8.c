/* keeper_go_and_save - Sends the goalkeeper to the spot where he can meet the ball and, as soon as a save move fits, makes him do it; a special shot too strong to stop throws him backwards. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct Obj {
    u16 flags;      /* 0x00 */
    u8 unk2;        /* 0x02 */
    u8 unk3;        /* 0x03 */
    u16 heading;    /* 0x04 */
    s16 unk6;       /* 0x06 */
    u8 pad8[0x18 - 0x8];
    s32 x;          /* 0x18 */
    s32 y;          /* 0x1C */
    s32 z;          /* 0x20 */
    u8 pad24[0x30 - 0x24];
    s32 unk30;      /* 0x30 */
    s32 unk34;      /* 0x34 */
    u8 pad38[0x100 - 0x38];
} Obj;

typedef struct TrailPoint { s32 x; s32 y; s32 z; s32 w; } TrailPoint;

extern TrailPoint D_800F7918[];
extern u16 D_800FB596;
extern u8 D_800F0F42;
extern Obj D_800F7D28[];
extern u16 D_800F9560[];
extern u32 D_800E9780[];

void func_8001C3B0();
u8 func_80026070();
int func_80045F4C();
u32 func_8004B55C();
int func_80079248();
int func_800792C4();
int func_80079340();
int func_80083830();
void func_80086544();
int func_80085478();
int func_80082E90();
void func_80083E10();
void func_800149AC();
void func_80046084();

void func_80083AA8(Obj *arg0, u8 arg1, u8 arg2, u8 arg3) {
    VECTOR v;
    u8 b30;
    u8 b31;
    s32 i34;
    u8 old;
    s32 r3C;
    s32 r40;
    s32 r44;
    s32 res;
    s32 res2;
    u8 c;
    s32 t;
    s32 h;
    u16 i;
    u32 *dist;
    u32 *tab;
    s32 neg;
    Obj *objs;
    Obj *base;

    r40 = func_80079340(arg1);
    r44 = func_800792C4(arg1);
    res = func_80083830(arg0, arg1, arg2, arg3);
    r3C = func_80079248(arg1);
    b30 = 0;
    old = D_800FB596;
    if (func_8004B55C(arg0) > 0x1210) {
        res2 = -1;
    }
    while (1) {
        if (res == -1) {
            res = func_80083830(arg0, arg1, arg2, arg3);
            if (res == 0 || res2 == 0) {
                b30 = 0;
                res2 = -1;
            }
        }
        if (res2 == -1) {
            res2 = func_80085478(arg0, arg1, 0x1B4, &b30, r3C);
            if (res2 == 0 && (u8)(arg2 - 4) < 2) {
                arg2 = 6;
            }
        }
        c = func_80082E90(arg0, arg1, &b31, &i34, r40, r44);
        if (c < 0x63) {
            break;
        }
        h = D_800FB596;
        if (old != h) {
            return;
        }
        if (D_800F0F42 != 0x17) {
            return;
        }
        if (arg0->unk2 != arg0->unk3) {
            return;
        }
        base = D_800F7D28;
        h = base[23].heading;
        t = h & 0xFFF;
        if (func_80026070(arg1) == 0) {
            if (t < 0x800 && base[23].x <= 0x12147A8) {
                return;
            }
        } else {
            if (t >= 0x801 && base[23].x > -0x12147A9) {
                return;
            }
        }
        func_800149AC(1);
    }
    if (func_80045F4C(arg1) == -1) {
        v.vx = D_800F7918[i34].x;
        v.vy = D_800F7918[i34].y;
        v.vz = D_800F7918[i34].z;
        func_80083E10(arg0, arg1, c, b31, i34, &v, 1);
        return;
    }
    arg0->unk6 = D_800F9560[arg1];
    arg0->unk34 = 0;
    arg0->unk30 = 0;
    func_8001C3B0(arg0, arg1, 0xE, 0x100, 0xE3, 0);
    i = 0;
    tab = D_800E9780;
    dist = tab + arg1;
    neg = -1;
    objs = D_800F7D28;
    goto test;
wait:
    func_800149AC(1);
    i++;
test:
    if (i >= 0x78) {
        return;
    }
    if (func_80045F4C(arg1) == neg) {
        return;
    }
    if (*dist >= 0x2E69 || objs[23].z > 0xDA73F) {
        goto wait;
    }
    func_80046084(arg1);
    func_80086544(arg0, arg1);
}
