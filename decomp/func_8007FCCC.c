/* keeper_with_ball_behaviour - The goalkeeper's behaviour while holding the ball: he walks out from his goal, bounces the ball or waits, then passes, kicks it long or fires a keeper special shot as chosen. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;     /* 0x04 */
    s16 spin;        /* 0x06 */
    s16 unk08;
    s16 unk0A;       /* 0x0A */
    u8  pad0C[0x18 - 0x0C];
    s32 x;           /* 0x18 */
    s32 y;
    s32 z;           /* 0x20 */
    s32 unk24;
    s32 unk28;
    s32 unk2C;       /* 0x2C */
    s32 speed;       /* 0x30 */
    s32 accel;       /* 0x34 */
    u8  pad38[0x6B - 0x38];
    u8  unk6B;
    u8  pad6C[0x73 - 0x6C];
    u8  unk73;
    s16 unk74;
    u8  pad76[0xC0 - 0x76];
    u8  unkC0;
    u8  padC1[0x100 - 0xC1];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_80082258[];
extern u8 D_80102BA8;
extern u8 D_80102BA9;
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u16 D_800E9658;
extern u32 D_800EC598[][22];

void func_80014590();
void func_800149AC(s32);
void func_8001AC70(s32);
void func_8001C3F0();
u8 func_80026070(s16);
void func_8002E9EC(u8, u8, u8);
s32 func_8002EA64(Obj *);
void func_8002EB78(u8, u8);
void func_8002EBB4(u8);
void func_80045078(Obj *, u8, u8);
s16 func_8004B5D0(Obj *, s32, s32);
void func_8004B974(Obj *, u8);
void func_8004BCA0(Obj *, u8, u8, s32, s32);
void func_8004BD78(Obj *, u8, s16, u16);
void func_8004BF44(Obj *, u8, s16, u16);
void func_8004C26C(Obj *, u8, s16, u16);
void func_8004DD58(Obj *);
void func_8004DDB0(Obj *, u8);
u8 func_80074FF8(void);
u8 func_80075118(u8);
s32 func_80075D48(s32, s32);
void func_80079F84(s16, s32, s32, s32, s32, s32);
void func_8007BA2C(Obj *, u8);
s16 func_8007C5A4(u8, s32);
u8 func_8008059C(Obj *, u8, u16);
void func_8008EE80(void);

void func_8007FCCC(Obj *obj, u8 id) {
    u8 r;
    u8 flag;
    u16 t;
    s16 ang;
    s32 d;
    u16 n;
    s16 i;
    u8 k;

    D_80102BA8 = 0;
    obj->unkC0 = 0;
    func_80014590(D_80082258, 9, id);
    r = 0;
    flag = 0;
    if (D_800F7D28[23].x > 0) {
        ang = 0x400;
        flag = obj->x > 0x1844446;
    } else {
        ang = -0x400;
        if (obj->x < (s32)0xFE7BBBBA) {
            flag = 1;
        }
    }
    func_8002EB78(id, 0);
    D_800F0F42 = D_800F0EE5 = id;
    obj->heading = ang;
    obj->spin = ang;
    obj->unk0A = ang;
    if (flag == 1) {
        obj->unk2C = 0x6000;
        obj->speed = 0;
        obj->accel = 0x800;
        func_8001C3F0(obj, id, 0x1A, 0x14C, 0xE3, 0);
        r = func_8008059C(obj, id, 0x39);
        if (r == 0) {
            obj->accel = -(obj->speed / 5);
            r = func_8008059C(obj, id, 5);
        }
    }
    t = D_800E9658;
    D_800F0EE5 = id;
    D_800F0F42 = id;
    obj->speed = 0;
    while (r == 0) {
        if (func_80074FF8() < 0xCC) {
            D_800F0EE5 = id;
            D_800F0F42 = id;
            func_8001C3F0(obj, id, 0x16A, 0x100, 0xE3, 0);
            r = func_8008059C(obj, id, 0x10);
            if (r != 0) {
                break;
            }
            func_8002EBB4(id);
            D_800F7D28[23].unk28 = 0x1333;
            D_800F7D28[23].unk24 = 0xFFFDF000;
            func_800149AC(0xE);
            func_8002EB78(id, 0);
            D_800F0EE5 = id;
            D_800F0F42 = id;
            r = func_8008059C(obj, id, 0);
            if (r != 0) {
                break;
            }
        }
        if (func_80074FF8() < 0xCC) {
            func_8001C3F0(obj, id, 0x16F, 0x100, 0xE3, 0);
            r = func_8008059C(obj, id, 0);
            if (r != 0) {
                break;
            }
        }
        if ((u16)(D_800E9658 - t) > 0x12C) {
            r = 3;
        }
        func_800149AC(1);
    }
    if (!(obj->flags & 4)) {
        obj->unkC0 = func_80075118(10) + 10;
    }
    flag = obj->unk6B;
    switch (r) {
    case 1:
        k = D_80102BA9;
        obj->spin = func_8007C5A4(k, func_80075D48(D_800F7D28[k].speed, 0x800));
        if (D_800EC598[id][k] <= 0x2C6F8E3) {
            func_8001C3F0(obj, id, 0x164, 0x100, 0xE3, 0);
            func_8004DDB0(obj, 0x16);
        } else {
            func_8001C3F0(obj, id, 0x162, 0x100, 0xE3, 0);
            func_8004DDB0(obj, 0x1E);
        }
        func_8002EBB4(id);
        func_8004BCA0(obj, id, k, 3, 0);
        break;
    case 2:
        func_8001C3F0(obj, id, 0x162, 0x100, 0xE3, 0);
        func_8004DDB0(obj, 0x1E);
        func_8002EBB4(id);
        D_800F0F42 = id;
        func_8004BD78(obj, id, obj->spin & 0xFFF, 2);
        break;
    case 3:
    case 4:
        if (flag == 0) {
            func_8002EB78(id, 2);
        } else {
            func_8002EB78(id, 0);
        }
        func_8007BA2C(obj, id);
        ang = func_8004B5D0(obj, 0, 0) & 0xFFF;
        obj->spin = ang;
        obj->unk2C = 0xC000;
        obj->speed = 0;
        obj->accel = 0;
        if (func_80026070(id) == 0) {
            d = obj->x - 0x12147A9;
        } else {
            d = -0x12147A9 - obj->x;
        }
        if (d <= 0xA3D6F) {
            obj->unk2C = d / 30;
        }
        func_8001C3F0(obj, id, 0x168, 0x100, 0x38, flag);
        func_8004DDB0(obj, 0x12);
        obj->accel = 0x1000;
        func_8004DDB0(obj, 0x20);
        func_8002EBB4(id);
        D_800F7D28[23].z += (s32)0xFFFF258C;
        func_80079F84(obj->spin, obj->speed, 0, -0x14CC, 0x1333, 1);
        func_800149AC(0xF);
        obj->accel = -obj->speed / 15;
        D_800F0F42 = id;
        func_8004BF44(obj, id, ang, 2);
        func_8002E9EC(9, id, 0);
        break;
    case 0xD7:
    case 0xD8:
    case 0xD9:
        func_8008EE80();
        func_80045078(obj, id, r + 0x80);
        func_8002EB78(id, 0);
        obj->accel = 0;
        obj->speed = 0;
        func_8001C3F0(obj, id, 0x58, 0x66, 0x38, 0);
        func_8004DDB0(obj, 0xC);
        func_8002EBB4(id);
        D_800F7D28[23].unk24 = 0;
        D_800F7D28[23].unk28 = 0;
        D_800F7D28[23].accel = 0;
        D_800F7D28[23].speed = 0;
        i = obj->spin;
        D_800F7D28[23].unk0A = i;
        i = 0;
        while (obj->unk73 < 0x26) {
            D_800F7D28[23].unk08 -= i;
            i += 10;
            func_800149AC(1);
        }
        func_8004DDB0(obj, 0x26);
        obj->unk74 = 0x100;
        while (obj->unk73 < 0x2D) {
            D_800F7D28[23].unk08 -= i;
            i += 10;
            func_800149AC(1);
        }
        D_800F0F42 = id;
        func_8004C26C(obj, id, 0, 0x1D);
        d = 0x1000;
        for (n = 0; n < 4; n++) {
            func_8001AC70(d);
            d += 0x2AAA;
            func_800149AC(1);
        }
        func_800149AC(1);
        func_8001AC70(0x1000);
        break;
    }
    func_8004DD58(obj);
    func_8004B974(obj, id);
    while (func_8002EA64(obj) != 1) {
        func_800149AC(1);
    }
}
