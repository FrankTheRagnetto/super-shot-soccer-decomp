/* dribble_cut_turn_sprint - The faster version of the cutting turn with the ball: a sprinting or dashing player cuts sharply to one side, loses some speed and runs off the new way with the ball. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 a; s32 b; } V2;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x2C - 0x0C];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x40 - 0x38];
    s32 unk40[8];
    u8  pad60[0x6E - 0x60];
    u16 unk6E;
    u8  pad70[0x7E - 0x70];
    s16 unk7E;
    s16 unk80;
    u8  pad82[0xC9 - 0x82];
    u8  unkC9;
} Obj;

extern u8 D_800D2B48[];
extern u8 D_800D2B78[];
int func_8004CB70();
void func_8004E2F4();
void func_80030434();
void func_8004D734();
void func_800149AC();
void func_8004D524();
void func_8004DDB0();
int func_80075D48();
void func_80030324();
void func_8004DD58();
void func_8001C3F0();
int func_8004CA70();
int func_800306B0();

void func_80032314(Obj *arg0, u8 arg1) {
    V2 a;
    V2 b;
    s16 h;
    s16 y;
    u8 c;
    s32 s5;
    s32 s4;
    s32 n;
    u16 f;

    h = arg0->unk80;
    c = arg0->unkC9;
    y = arg0->unk0A;
    if (func_8004CB70(arg0->spin, h) <= 0) {
        func_8004E2F4(arg0, arg1, D_800D2B48, 0x2D);
        s5 = -0x200;
        s4 = -0xE3;
    } else {
        func_8004E2F4(arg0, arg1, D_800D2B78, 0x2D);
        s5 = 0x200;
        s4 = 0xE3;
    }
    if ((arg0->unk6E & 0xFFFE) == 0x62) {
        func_80030434(&b, arg0, arg1, y, 6, 0x1CCC, 0x1B4E8);
        a = b;
        func_8004D734(arg0, &a, 6);
        s4 = 0;
        func_800149AC(2);
        arg0->spin = h;
        func_8004D524(arg0, 4, 0, 0x1B4E8);
        func_8004DDB0(arg0, 6);
        arg0->unk7E = 0xE3;
    } else {
        arg0->unk7E = 0x22;
        func_80030434(&b, arg0, arg1, y, 9, 0x1CCC, 0x369D0);
        a = b;
        func_8004D734(arg0, &a, 9);
        func_800149AC(2);
        arg0->spin = h;
        func_8004D524(arg0, 7, s5, 0x7AE14);
        func_8004DDB0(arg0, 7);
        arg0->unk7E = 0xB;
    }
    arg0->heading = h;
    arg0->speed = func_80075D48(arg0->speed, 0xB33);
    arg0->accel = 0x1000;
    arg0->unk2C = arg0->unk40[3];
    func_80030324(arg0, arg1, (s16)(h + s4), 0xC, 0x1CCC, 0x369D0);
    func_8004DD58(arg0);
    f = arg0->unk6E;
    if ((f & 0xFFFE) == 0x62) {
        n = 0x28;
        if (!(f & 1)) {
            n = 0x10;
        }
    } else {
        n = 0x10;
        if (!(f & 1)) {
            n = 0x28;
        }
    }
    if (c != 2) {
        func_8001C3F0(arg0, arg1, 0x34, 0x180, 0xE3, n);
    } else {
        arg0->unk2C = arg0->unk40[7];
        func_8001C3F0(arg0, arg1, 0x38, 0x1C0, 0xE3, n);
    }
    arg0->spin = h;
    arg0->heading = h;
    func_800306B0(arg0, arg1, 1, h, (s16)func_8004CA70(h, y), 8, 8);
}
