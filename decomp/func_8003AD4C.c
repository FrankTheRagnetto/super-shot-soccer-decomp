/* set_piece_run_up_and_kick - Makes the taker of a corner, free kick or penalty run up to the ball and kick it as chosen (pass, pass into space, charged kick, shot or penalty); holding the button during the run-up adds power. */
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
void func_8001C598();
void func_8001C704();
int func_8001C7B4();
int func_8004B600();
void func_8004BCA0();
void func_8004BD78();
void func_8004BF44();
int func_8004CA70();
int func_8004CB38();
void func_8004D734();
void func_8004DD58(void *);
int func_80075D48();
int rcos_v3();
int rsin();

extern Kick D_800D2A1C[];
extern Kick D_800D2A88[];
extern Kick D_800D2AC4[];
extern u16 D_800F7910[];
extern u16 D_800F77C4[];
extern u16 D_800F7D0C[];
extern u16 D_800F77BC[];
int func_8004B908();
void func_8004C174();
void func_8004C26C();
void func_800878F0();
int func_8008EE80();

void func_8003AD4C(Obj *o, u8 id, s16 dir, u16 mode, u8 target)
{
    VECTOR pos;
    s16 ang;
    u16 frame;
    s32 side;
    u8 btn;
    s16 b;
    s32 held;
    u8 k;
    u8 cnt;
    s32 n;
    s32 r;
    Kick *d;
    s32 ofs;
    u8 len;
    s32 dist;
    s32 a;
    u16 c;
    s16 t;

    side = o->side;
    if (side == 0) {
        ang = D_800F9560[id];
    } else {
        ang = -D_800F9560[id];
    }
    o->unk4 = o->unk6 = dir;
    func_8001C704(o, id, 0x128, 0x100, 0x22, (u8)side);
    o->unk30 = 0;
    o->unk2C = 0x14000;
    o->unk34 = 0x400;
    func_800149AC(1);
    if (o->flags & 4) {
        k = o->flags & 3;
        switch (mode & 0xF0) {
        case 0x10:
        case 0x20:
            btn = D_800F7910[k];
            break;
        case 0x30:
            btn = D_800F77C4[k];
            break;
        case 0x40:
        case 0x50:
            btn = D_800F7D0C[k];
            break;
        case 0x60:
            btn = 0;
            break;
        }
        o->unkC0 = 1;
        held = 1;
    } else {
        cnt = o->unkC0;
    }
    while (D_800E9780[id] >= 0x67CA) {
        ang = D_800F9560[id];
        if (D_800E9780[id] > 0x18124) {
            t = func_8004CB38(dir, ang) >> 1;
            if (side == 0) {
                ang = ang + t;
            } else {
                ang = ang - t;
            }
        }
        o->unk4 = o->unk6 = ang;
        if (o->flags & 4) {
            if (held == 1 && (btn & D_800F77BC[k]) > 0) {
                if ((mode & 0xF0) == 0x40 || (mode & 0xF0) == 0x50) {
                    func_800878F0(id);
                }
                o->unkC0++;
            } else {
                held = 0;
            }
        } else if (cnt != 0) {
            cnt--;
            if ((mode & 0xF0) == 0x40 || (mode & 0xF0) == 0x50) {
                func_800878F0(id);
            }
        }
        func_800149AC(1);
    }
    n = 0;
    switch (mode & 0xF0) {
    case 0x10:
    case 0x20:
        r = func_8004B600(o, D_800F7D28[target].x, D_800F7D28[target].y);
        if (target > 0x16 || r > 0x718E4) {
            n = 12;
        }
        d = &D_800D28D8[n];
        break;
    case 0x30:
        d = D_800D29F8;
        break;
    case 0x40:
        func_8004B908(o, id);
        d = D_800D2A1C;
        break;
    case 0x50:
        t = o->unk82 & 0xFFF;
        if (t > 0xE00) {
            n = 2;
        } else {
            n = t > 0xA00;
        }
        d = &D_800D2AC4[n];
        break;
    case 0x60:
        func_8008EE80();
        func_8004B908(o, id);
        d = D_800D2A88;
        break;
    }
    ofs = d->ofs;
    len = d->n;
    frame = d->frame;
    dist = d->dist;
    if (side) {
        ofs = (s16)-ofs;
    }
    a = (s16)func_8004CA70(dir, o->unkA);
    b = (s16)func_8004CB38(a, o->unkA) / len;
    a += ofs;
    pos.vx = D_800F7D28[23].x + func_80075D48(rsin(a), dist);
    pos.vy = D_800F7D28[23].y + func_80075D48(rcos_v3(a), dist);
    c = ((d->n << 8) + 0x80) / len;
    o->unk34 = -(o->unk30 / 4);
    o->unk6 = dir;
    func_8001C3F0(o, id, frame, c, b, (u8)side);
    func_8004D734(o, &pos, len);
    func_800149AC(len);
    o->unk34 = -o->unk30 / (u8)(((func_8001C7B4(frame) - len) >> 1) + 1);
    D_800F0F42 = id;
    switch (mode & 0xF0) {
    case 0x10:
        func_8004BCA0(o, id, target, 0, 1);
        break;
    case 0x20:
        func_8004BD78(o, id, dir, 0);
        break;
    case 0x30:
        func_8004BF44(o, id, dir, 4);
        break;
    case 0x40:
        func_8004C174(o, id, dir, mode & 0xF);
        break;
    case 0x50:
        func_8004C174(o, id, o->unk80, 1);
        break;
    case 0x60:
        func_8004C26C(o, id, dir, 7);
        break;
    }
    func_8004DD58(o);
    o->unk6 = D_800F9560[id];
    func_8001C598(o, id, 0, 0x100, 0xE3, 0);
    func_800149AC(4);
}
