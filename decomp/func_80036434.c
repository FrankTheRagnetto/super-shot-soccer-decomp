/* player_fall_knocked_over_task - Plays the fall of a player knocked over by a hard hit or by the ball: one of eight kinds of tumble, then he gets up and goes back to normal play. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    u16 heading;
    u16 spin;
    s16 unk08;
    u16 unk0A;
    u8 pad0C[0x2C - 0x0C];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8 pad38[0xC2 - 0x38];
    u8 unkC2;
    u8 padC3[0x100 - 0xC3];
} Obj;

extern u8 D_800E9612;
extern u8 D_800E9613;
extern s32 D_800F9458;

int func_80075D48();
void func_8001C3F0();
void func_800149AC();
void func_8004DDB0();
void func_8004DD58();
void func_8001C704();
void func_8004E264();

void func_80036434(Obj *arg0, u8 arg1) {
    u8 kind;
    s32 a, b, c;

    kind = arg0->unkC2;
    arg0->flags |= 0x2000;
    if (kind != 8) {
        if (arg1 < 0xB) {
            D_800E9612 = 8;
        } else {
            D_800E9613 = 8;
        }
    }
    switch (kind) {
    case 1:
        a = 0xFA;
        b = 0x116;
        c = 0x14;
        break;
    case 2:
        a = 0xFC;
        b = 0x110;
        c = 0;
        arg0->speed >>= 1;
        break;
    case 3:
        a = 0xFE;
        b = 0x116;
        c = 0;
        break;
    case 4:
        a = 0x16;
        b = 0x116;
        c = 0;
        arg0->speed >>= 1;
        break;
    case 5:
        a = 8;
        b = 0x110;
        arg0->speed = func_80075D48(D_800F9458, 0xC00);
        c = 0;
        break;
    case 6:
        a = 0x68;
        b = 0x116;
        arg0->speed = 0x12345;
        arg0->unk2C = 0x12345;
        arg0->heading = arg0->spin;
        c = 0;
        break;
    case 7:
        a = 0x6E;
        b = 0x116;
        arg0->speed = 0x12345;
        arg0->unk2C = 0x12345;
        arg0->heading = arg0->spin + 0x800;
        c = 0;
        break;
    case 8:
        a = 0xDC;
        b = 0x110;
        c = 0;
        arg0->accel = 0;
        arg0->speed = 0;
        break;
    }
    func_8001C3F0(arg0, arg1, a, 0x100, 0xE3, c);
    func_800149AC(1);
    if (kind < 6) {
        arg0->accel = -(arg0->speed / 12);
    } else if (kind < 8) {
        func_8004DDB0(arg0, 0x1E);
        arg0->speed = 0;
        arg0->accel = 0;
    }
    func_8004DD58(arg0);
    if (kind == 8) {
        func_800149AC(0x3C);
    }
    arg0->speed = 0;
    arg0->accel = 0;
    func_8001C704(arg0, arg1, b, 0x100, 0xE3, 0);
    if (kind == 5) {
        arg0->unk0A += 0x800;
    }
    arg0->spin = arg0->unk0A;
    func_8004DD58(arg0);
    arg0->flags &= ~0x2000;
    func_8004E264(arg0, arg1);
}
