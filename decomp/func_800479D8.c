/* special11_juggle_run - Special kind 11: the player lifts the ball and juggles it forward in the air, hitting it on up to three times while he runs under it, then brings it down and has it at his feet again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x70 - 0x38];
    u8  unk70;
    u8  pad71[0x7E - 0x71];
    s16 unk7E;
    s16 unk80;
    u8  pad82[0xBD - 0x82];
    u8  unkBD;
    u8  padBE[0xD0 - 0xBE];
    u8  unkD0;
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;
typedef struct { s32 x; s32 y; s32 r; s32 pad; } Spot;

extern Obj D_800F7D28[24];
extern Spot D_800F7918[];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;

int func_8002FC84();
void func_8002E960();
void func_800459B8();
void func_8004EF9C();
void func_8001C3F0();
s16 func_8004B5D0();
int func_8004B634();
int func_8004CB38();
void func_8004CD60();
void func_8004DDB0();
int func_80075D48();
int func_80075D64();
void func_8007A030();
void func_8008EE80();
void func_8008EE90();
void func_8004DD58();
void func_800149AC();
void func_80045ADC();

void func_800479D8(Obj *arg0, u8 arg1) {
    s32 v[2];
    s32 ok;
    u8 kick;
    s32 h;
    s32 i;
    s32 n;
    s32 dist;
    s32 spd;

    kick = arg0->kick;
    if (func_8002FC84(arg0, arg1, 0x8A1) == -1) {
        arg0->kick = 0x6A;
        func_8002E960(arg1);
        return;
    }
    func_800459B8(arg1, kick);
    func_8004EF9C(arg0, arg1, 0, 3);
    func_8008EE80();
    arg0->speed = arg0->accel = 0;
    D_800F7D28[23].speed = D_800F7D28[23].accel = 0;
    func_8004CD60(arg0, arg1, 0x28F5C, arg0->spin);
    func_8001C3F0(arg0, arg1, 0xD6, 0x100, 0x71, 0);
    h = arg0->heading = arg0->spin;
    func_8004DDB0(arg0, 0xC);
    if (D_800F0F42 == arg1) {
        D_800F7D28[23].kick = 0xB;
        D_800F7D28[23].unkD0 = arg1;
        func_8007A030(h, 0xA000, 0, 0x12800, 0x2000);
    }
    func_8004DDB0(arg0, 0x14);
    arg0->speed = 0xA000;
    func_8004DDB0(arg0, 0x1E);
    if (D_800F0F42 == arg1) {
        D_800F0F42 = 0x17;
        func_8007A030(h, 0x12800, 0, 0x28000, 0x2000);
        func_8008EE90();
    }
    arg0->unkBD = 0x3C;
    func_8004DD58(arg0);
    arg0->speed = arg0->unk2C = 0x1E000;
    ok = 1;
    for (i = 0; i < 3; i++) {
        for (n = 0; n < 0x30 && D_800F7918[n].r > 0xB17E3; n++) {
        }
        dist = func_8004B634(arg0, D_800F7918[n].x, D_800F7918[n].y);
        arg0->heading = arg0->spin = func_8004B5D0(arg0, D_800F7918[n].x, D_800F7918[n].y);
        if (n == 0) {
            n = 1;
        }
        spd = (dist - 0x5F92C) / n;
        if (spd > 0x3C000) {
            spd = 0x3C000;
        }
        arg0->speed = spd;
        func_8001C3F0(arg0, arg1, 0x38, 0x1C5, 0xE3, 0x10);
        func_8004DDB0(arg0, 0x16);
        func_800149AC(2);
        if (arg1 != D_800F0EE5) {
            ok = 0;
            break;
        }
        func_8001C3F0(arg0, arg1, 0xD8, 0x100, 0x38, 0);
        arg0->unkBD = 0x3C;
        func_8004DDB0(arg0, 9);
        spd = 0x30000;
        if (i == 0) {
            spd = 0x27800;
        }
        h = arg0->unk80;
        dist = func_80075D64(0x1000 - (s16)func_8004CB38(arg0->spin, h), 0x1000);
        spd = func_80075D48(spd, dist);
        if (arg1 != D_800F0EE5) {
            ok = 0;
            break;
        }
        func_8007A030(h, spd, 0, 0x25000, 0x2000);
        arg0->speed = func_80075D48(arg0->speed, dist);
        arg0->spin = h;
        arg0->unk7E = 0x71;
        while (!(arg0->unk70 & 0x80)) {
            arg0->heading = arg0->unk0A;
            func_800149AC(1);
        }
        arg0->unkBD = 0x3C;
    }
    if (ok == 1) {
        for (n = 0; n < 0x30 && D_800F7918[n].r > 0x28F5B; n++) {
        }
        dist = func_8004B634(arg0, D_800F7918[n].x, D_800F7918[n].y);
        arg0->heading = arg0->spin = func_8004B5D0(arg0, D_800F7918[n].x, D_800F7918[n].y);
        if (n == 0) {
            n = 1;
        }
        spd = (dist - 0x51EB8) / n;
        if (spd > 0x3C000) {
            spd = 0x3C000;
        }
        arg0->speed = spd;
        func_8001C3F0(arg0, arg1, 0x38, 0x1C5, 0x71, 0x10);
        func_800149AC(n);
        if (D_800F0F42 == 0x17 && D_800F0EE5 == arg1) {
            D_800F0F42 = arg1;
            D_800F7D28[23].vz = 0;
        }
    }
    func_80045ADC(arg1);
    arg0->kick = 0x6A;
    func_8002E960(arg1);
}
