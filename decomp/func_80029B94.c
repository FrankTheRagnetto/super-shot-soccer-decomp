/* formation_zone_update_fwd - Works out in which of the 40 pitch zones the ball is and, if it changed, makes all players pick their new formation place. */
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
extern u16 D_800F0E94;
extern s8 D_800FB609;

s32 formation_zone_update_fwd(s32 x, s32 y)
{
    s32 zone;
    Obj *o;
    s32 i;

    zone = !(x > 0x1569CFC);
    if (x <= 0xED2429) zone++;
    if (x <= 0x83C12E) zone++;
    if (x < -0x1A5E34) zone++;
    if (x < -0x83C12F) zone++;
    if (x < -0xED242A) zone++;
    if (x < -0x1569CFD) zone++;
    if (y > -0xB8A94A) zone += 8;
    if (y > -0x4F1A9E) zone += 8;
    if (y > 0x4F1A9E) zone += 8;
    if (y > 0xB8A94A) zone += 8;
    if (D_800F0E94 != zone || D_800FB609 == 1) {
        D_800F0E94 = zone;
        D_800FB609 = 0;
        o = D_800F7D28;
        for (i = 0; i < 22; i++, o++) {
            if ((u8)(o->action - 0x10) < 2) {
                o->action = 2;
            }
            o->formation = 0x3E;
        }
        return 1;
    }
    return 0;
}
