/* special09_leap_dribble - Special kind 9: the player knocks the ball forward in the air, leaps after it, then sprints and takes it back when it comes down close to him (he has one second to do it). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 unk0; s16 unk2; u8 pad[0x38 - 4]; } Anim;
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
    u8  pad38[0x73 - 0x38];
    u8  unk73;
    u8  pad74[0x88 - 0x74];
    Anim *unk88;
    s32 unk8C;
    u8  pad90[0xBD - 0x90];
    u8  unkBD;
    u8  padBE[0xD1 - 0xBE];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u32 D_800E9780[];

int func_8002FC84();
int func_8002E960();
void func_800459B8();
int func_8004EF9C();
void func_8001C3F0();
void func_8002EAC8();
int func_8004B5D0();
int func_8004B634();
int func_8004DDB0();
int func_80075D48();
void func_8004BE78();
int func_8008EE90();
int func_8008EE80();
int func_8004DD58();
int func_8004CC7C();
void func_800149AC();
void func_80045ADC();

void func_800476E0(Obj *arg0, u8 arg1) {
    s32 v[2];
    u8 kick;
    s32 h;
    s32 spd;
    s32 r;
    u16 n;

    kick = arg0->kick;
    if (func_8002FC84(arg0, arg1, 0x2341) == -1) {
        arg0->kick = 0x6A;
        func_8002E960(arg1);
        return;
    }
    func_800459B8(arg1, kick);
    func_8004EF9C(arg0, arg1, 0, 3);
    func_8008EE80();
    func_8001C3F0(arg0, arg1, 0x56, 0x100, 0x71, 0);
    arg0->z = 0x1000;
    if (arg0->speed < 0x14000) {
        arg0->speed = 0x14000;
    }
    spd = func_80075D48(arg0->speed, 0x1800);
    func_8002EAC8(10, v);
    h = func_8004B5D0(arg0, v[0], v[1]);
    r = func_8004B634(arg0, v[0], v[1]);
    arg0->accel = 0;
    arg0->heading = arg0->spin = h;
    arg0->unk2C = arg0->speed = (r + 0x28F5C) / 10;
    func_8004DDB0(arg0, 0xC);
    r = func_80075D48(spd, 0x1199);
    arg0->unk2C = arg0->speed = spd;
    func_8004BE78(arg0, arg1, h, r, 0);
    D_800F7D28[23].kick = 9;
    func_8008EE90();
    arg0->gravity = 0x1767;
    arg0->vz = 0xA3D1;
    arg0->unkBD = 0x3C;
    func_8004DD58(arg0);
    func_8001C3F0(arg0, arg1, 0x34, 0x180, 0xE3, 0);
    for (n = 0; n < 60 && D_800F0F42 == 0x17 && arg1 == D_800F0EE5; n++) {
        if (D_800F7D28[23].z < 0x10624 && D_800E9780[arg1] < 0x7A61) {
            D_800F7D28[23].z = D_800F7D28[23].vz = 0;
            D_800F0EE5 = D_800F0F42 = arg1;
            func_8004CC7C(arg1, arg0->unk0A, D_800F7D28[23].speed, -(D_800F7D28[23].speed / 16));
            break;
        }
        func_800149AC(1);
    }
    func_80045ADC(arg1);
    arg0->kick = 0x6A;
    func_8002E960(arg1);
}
