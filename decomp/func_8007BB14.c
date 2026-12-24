/* ball_kick_to_point - Kicks the ball in an arc so it lands on a given spot on the pitch at a given height, optionally without the kick sound. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x40 - 0x38];
    s32 unk40[8];
    s16 unk60; s16 pad62; s16 unk64;
    u8 pad66[0x6C - 0x66];
    u16 unk6C; u16 unk6E;
    u8 pad70[0x73 - 0x70];
    u8 unk73; u16 unk74;
    u8 pad76[0x80 - 0x76];
    s16 unk80; s16 unk82; s32 unk84;
    u8 pad88[0x8C - 0x88];
    s32 unk8C; s32 unk90; s32 unk94; s32 target_x; s32 target_y;
    u8 padA0[0xB8 - 0xA0];
    s32 unkB8; u8 padBC; u8 unkBD; u8 padBE; u8 unkBF; u8 shot_power; u8 padC1; u8 unkC2; u8 unkC3[5];
    u8 padC8; s8 unkC9; u8 formation; u8 padCB; s32 unkCC; u8 unkD0; u8 kick; u8 unkD2;
    u8 padD3[0xD8 - 0xD3];
    s32 prev_x; s32 prev_y; s32 prev_z;
    u8 padE4[0x100 - 0xE4];
} Obj;
extern Obj D_800F7D28[24];
extern void D_80079C8C();
void func_8008DFF0(s32);
void func_8007CA80(void);
s32 func_8004B634(Obj *, s32, s32);
s32 func_8004B5D0(Obj *, s32, s32);
s32 func_80075D64(s32, s32);
s32 func_80075D9C(s32, s32);
void func_8002DB80(void);
void func_80014550(void *, s32);

s32 func_8007BB14(s32 a0, s32 a1, s32 tx, s32 ty, s32 tz, s32 quiet)
{

    s32 d, t, ang, v;


    if (quiet != 1) {
        func_8008DFF0(0xA);
    }
    func_8007CA80();

    D_800F7D28[23].unk8C = tx;
    D_800F7D28[23].unk90 = ty;
    D_800F7D28[23].unk94 = tz;
    d = func_8004B634(&D_800F7D28[23], tx, ty);
    t = func_80075D64(d + 0x640000, 0x4C000);
    ang = func_8004B5D0(&D_800F7D28[23], tx, ty);
    v = func_80075D64(d, t);

    D_800F7D28[23].vz = ((v >> 12) / 2) << 13;
    D_800F7D28[23].unk6C = v >> 12;
    D_800F7D28[23].gravity = 0x2000;
    D_800F7D28[23].speed = t;
    d = D_800F7D28[23].z - tz;
    D_800F7D28[23].heading = ang;
    if (d != 0) {
        D_800F7D28[23].vz -= func_80075D9C(d, D_800F7D28[23].unk6C);
    }
    func_8002DB80();
    func_80014550(D_80079C8C, 0x27);
    return ang;
}
