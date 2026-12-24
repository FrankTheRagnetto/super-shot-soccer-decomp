/* corner_take - Behaviour 10: the player taking a corner stands behind the ball, aims with the pad while the camera turns with him, and then passes, crosses or shoots; the computer aims a little at random and always crosses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x6B - 0x38];
    u8  unk6B;
    u8  pad6C[0x80 - 0x6C];
    s16 unk80;
    u8  pad82[0x100 - 0x82];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern s8 D_800ECDC8;
extern u8 D_800FBE5C;
extern s16 D_800F9560[];
s32 func_80026BC8(s32, s32, s32, s32);
s32 func_8002EA64(void *);
s32 func_8003BF44(void *, s16);
void func_8003C7BC(void *, u8, s16, s32);
void func_8004B974(void *, u8);
u8 func_80074FF8(void);
u8 func_80075118(u8);
void func_80076C5C(void);
void func_80077188(u16);
void func_80077194(s16);
s16 func_8007A084(s32, u8, s32);
s16 func_8007BA2C(s32, u8);
int func_8007C2C4();
int func_80075D48();
int func_8003AD4C();
int func_8003C128();
void func_800149AC();

void func_80039D38(Obj *o, u8 idx) {
    s16 a;
    s32 s;
    s32 side;
    u16 i;
    s32 res;
    u8 r;
    u32 n;
    u16 dd;
    u16 tgt;

    D_800F0F42 = 0x17;
    switch (func_80026BC8(D_800F7D28[23].x, D_800F7D28[23].y, 0, 0)) {
    case 0:
        a = 0x600;
        s = 0x11C;
        break;
    case 1:
        a = 0xA00;
        s = -0x11C;
        break;
    case 2:
        a = 0x200;
        s = -0x11C;
        break;
    case 3:
        a = 0xE00;
        s = 0x11C;
        break;
    }
    if (o->unk6B == 0) {
        side = 0x155;
    } else {
        side = -0x155;
    }
    func_8003C7BC(o, idx, a + side, 0x204188);
    func_8004B974(o, idx);
    o->unk80 = s;
    func_800149AC(1);
    func_80077188(0);
    if (o->flags & 4) {
        for (i = 0; i < 300; i++) {
            if (func_8003BF44(o, 0x1F4) == 1 && i > 0xF0) {
                i = 0xF0;
            }
            func_80077194(a + o->unk80);
            func_8003C7BC(o, idx, side + (a + o->unk80), 0x204188);
            res = func_8003C128(o, idx, 1, &tgt, (s16)(a + o->unk80));
            if (res != 0) {
                goto done;
            }
            func_800149AC(1);
        }
        res = 3;
    } else {
        func_800149AC(1);
        func_80077194(a + o->unk80);
        func_8003C7BC(o, idx, side + (a + o->unk80), 0x204188);
        while (D_800ECDC8 != 1) {
            func_800149AC(1);
        }
        res = 3;
        r = func_80074FF8();
        n = (r & 7) + 3;
        for (i = 0; i < n; i++) {
            if (r & 8) {
                o->unk80 += 0xD;
            } else {
                o->unk80 -= 0xD;
            }
            func_80077194(a + o->unk80);
            func_8003C7BC(o, idx, side + (a + o->unk80), 0x204188);
            func_800149AC(1);
        }
        func_8003C7BC(o, idx, o->spin, 0x204188);
        func_800149AC(func_80075118(0xF) + 3);
        o->spin = o->heading;
    }
done:
    if (res != 4) {
        func_80076C5C();
    }
    D_800FBE5C = 10;
    dd = (a + o->unk80) & 0xFFF;
    switch (res) {
    case 1:
        func_8003AD4C(o, idx, func_8007C2C4((u8)tgt, func_80075D48(D_800F7D28[tgt].speed, 0x800)), 0x11, (u8)tgt);
        break;
    case 2:
        func_8003AD4C(o, idx, dd, 0x21, 0x1F);
        break;
    case 3:
        func_80077188(dd);
        func_8007BA2C((s32)o, idx);
        func_8003AD4C(o, idx, dd, 0x31, 0x1F);
        break;
    case 4:
        func_80077188(dd);
        func_8007A084((s32)o, idx, 1);
        func_8003AD4C(o, idx, dd, 0x42, 0x1F);
        break;
    }
    o->heading = o->spin = D_800F9560[idx];
    while (func_8002EA64(o) != 1) {
        func_800149AC(3);
    }
}
