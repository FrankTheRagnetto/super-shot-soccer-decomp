/* keeper_goal_kick_behaviour - The goalkeeper's behaviour at a goal kick: he stands behind the ball, turns his aim with the camera following, then runs up and plays a pass, a short kick or a charged long kick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 dist; s16 ofs; u8 n; u8 pad7; u16 frame; u16 padA; } Kick;
typedef struct {
    u16 flags; u16 unk2;
    s16 unk4; s16 unk6; s16 unk8; s16 unkA;
    u8 padC[0xC];
    s32 x, y, z;
    u8 pad24[8];
    s32 unk2C, unk30, unk34;
    u8 pad38[0x33];
    u8 side;
    u8 pad6C[0x14];
    s16 unk80; u16 unk82;
    u8 pad84[8];
    s32 unk8C, unk90;
    u8 pad94[0x2C];
    u8 unkC0;
    u8 padC1[0x3F];
} Obj;
extern Obj D_800F7D28[];
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u8 D_800F0F42;
extern Kick D_800D28D8[];
extern Kick D_800D29F8[];
void func_800149AC();
void func_8001C3F0();
int func_8001C7B4();
int func_8004B600();
void func_8004BCA0();
void func_8004BD78();
void func_8004BF44();
int func_8004CA70();
int func_8004CB38();
void func_8004D734();
void func_8004DD58();
int func_80075D48();
s32 rcos_v3(s32);
s32 rsin(s32);

extern s8 D_800ECDC8;
extern u8 D_800E9658;
extern u8 D_800FBE5C;
int func_8002EA64();
int func_8003BF44();
void func_8003C058();
u8 func_8003C128(void *, u8, u8, u16 *, s16);
void func_8003C7BC(void *, u8, s16, s32);
void func_8004B5D0();
void func_8004B974();
void func_8004CC2C();
int func_8004DC8C();
void func_8004DF48();
void func_80074FF8();
int func_80075118();
void func_80076C5C();
void func_80077188();
void func_80077194(s16);
int func_8007C2C4();
void func_800804BC();

void func_80080684(Obj *o, u8 id)
{
    VECTOR pos;
    u16 target;
    u16 len;
    s16 ang;
    s16 dir2;
    s32 side;
    u8 r;
    u16 i;
    u32 far;
    s32 dir;
    s32 n;
    Kick *d;
    s32 ofs;
    u16 frame;
    s32 dist;
    s32 a;
    s16 b;
    u16 c;
    u8 q;

    ang = -0x400;
    if (D_800F7D28[23].x > 0) {
        ang = 0x400;
    }
    func_80077194(ang);
    o->unk80 = 0;
    func_80077188(0);
    o->unk8C = o->x = D_800F7D28[23].x + func_80075D48(rsin(ang), 0x204188);
    o->unk90 = o->y = D_800F7D28[23].y + func_80075D48(rcos_v3(ang), 0x204188);
    o->unk4 = o->unk6 = o->unkA = ang;
    func_8004B974(o, id);
    func_8004CC2C(id);
    while (D_800ECDC8 == 0) {
        func_800149AC(1);
    }
    dir2 = D_800F9560[id];
    if (o->flags & 4) {
        o->unkC0 = 0;
        i = 0;
        while (1) {
            if (func_8003BF44(o, 0x200) == 1 && i > 0xF0) {
                i = 0xF0;
            }
            func_80077194(ang + o->unk80);
            func_8003C7BC(o, id, ang + o->unk80, 0x204188);
            r = func_8003C128(o, id, 4, &target, ang + o->unk80);
            if (r != 0) {
                break;
            }
            func_800149AC(1);
            i++;
            if (i >= 300) {
                r = 3;
                break;
            }
        }
    } else {
        len = func_80075118(0x28) + 0x14;
        func_8004B5D0(o, 0, 0);
        func_80074FF8();
        while (func_8004DC8C(o, id, &len) != 0) {
            func_8003C058(o, 0x200, 0x80);
            func_80077194(ang + o->unk80);
            func_8003C7BC(o, id, ang + o->unk80, 0x204188);
            func_800149AC(1);
        }
        o->unk6 = o->unk4;
        o->unkC0 = func_80075118(10) + 10;
        r = 3;
    }
    dir2 = D_800F9560[id];
    side = o->side;
    if (side == 2) {
        side = D_800E9658 & 1;
    }
    func_80076C5C();
    D_800FBE5C = 10;
    switch (r) {
    case 1:
    case 2:
        if (side == 0) {
            dir2 -= 0x38;
        } else {
            dir2 += 0x38;
        }
        o->unk4 = o->unk6 = dir2;
        func_8004DF48(o, id, 0x128, 0, 0x400, 0x14000, side);
        while (D_800E9780[id] >= 0x67CA) {
            func_800804BC(o, r);
        }
        if (target > 0x16 || far > 0x718E4) {
            n = 12;
        } else {
            n = 0;
        }
        o->unk34 = -o->unk30 / 15;
        if (r == 1) {
            func_8004B600(o, D_800F7D28[target].x, D_800F7D28[target].y);
            d = &D_800D28D8[n];
            dir = func_8007C2C4((u8)target, func_80075D48(D_800F7D28[target].unk30, 0x800));
        } else {
            d = &D_800D29F8[n];
            dir = (s16)(ang + o->unk80);
        }
        ofs = d->ofs;
        len = d->n;
        frame = d->frame;
        dist = d->dist;
        if (side) {
            ofs = (s16)-ofs;
        }
        a = (s16)func_8004CA70(dir, o->unkA);
        dir2 = (s16)func_8004CB38(a, o->unkA);
        b = dir2 / len;
        a += ofs;
        pos.vx = D_800F7D28[23].x + func_80075D48(rsin(a), dist);
        pos.vy = D_800F7D28[23].y + func_80075D48(rcos_v3(a), dist);
        c = (d->n << 8) / len;
        o->unk34 = -(o->unk30 / 4);
        o->unk6 = dir;
        func_8001C3F0(o, id, frame, c, b, side);
        func_8004D734(o, &pos, (u8)len);
        func_800149AC(len);
        q = ((func_8001C7B4(frame) - len) >> 1) + 1;
        o->unk34 = -o->unk30 / q;
        D_800F0F42 = id;
        if (r == 1) {
            o->unk6 = func_8007C2C4((u8)target, func_80075D48(D_800F7D28[target].unk30, 0x800));
            func_8004BCA0(o, id, (u8)target, 0, 1);
        } else {
            D_800F0F42 = id;
            func_8004BD78(o, id, o->unk6 & 0xFFF, 0);
        }
        break;
    case 3:
    case 4:
        if (side == 0) {
            dir2 -= 0x4F;
        } else {
            dir2 += 0x4F;
        }
        o->unk4 = o->unk6 = dir2;
        func_8004DF48(o, id, 0x100, 0, 0x2000, 0x1E000, side);
        for (i = 0; i < 22; i++) {
            func_800804BC(o, r);
        }
        o->unk34 = -o->unk30 / 15;
        D_800F0F42 = id;
        func_8004BF44(o, id, o->unk6 & 0xFFF, 1);
        break;
    }
    func_8004DD58(o);
    func_8004B974(o, id);
    while (func_8002EA64(o) != 1) {
        func_800149AC(1);
    }
}
