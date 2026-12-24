/* carrier_chase_side - For a player close to an opponent who has the ball, tells whether he is chasing him from the side or behind rather than standing between him and the goal, and whether the ball is in front, to the left, to the right or behind him (0 = not chasing). (name and description are a best reading, not yet confirmed) */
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
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
extern u8 D_800F0F42;
s32 angle_from_attacked_goal(Obj *, u8);
s32 angle_diff(s32, s32);
s32 angle_sub_signed(s32, s32);

s32 carrier_chase_side(Obj *obj, u8 i)
{
    s32 ret = 0;
    s32 d;

    if (D_800E9780[i] <= 0xDEA98) {
        if (i < 11) {
            if (D_800F0F42 < 11 || D_800F0F42 == 0x17) {
                return 0;
            }
        } else if (D_800F0F42 >= 11) {
            return 0;
        }
        d = (s16)angle_diff(angle_from_attacked_goal(&D_800F7D28[D_800F0F42], D_800F0F42), D_800F9560[i]);
        if (d > 0x400) {
            d = (s16)angle_diff(obj->unk0A, D_800F9560[i]);
            if (d < 0x200) {
                ret = 1;
            } else if (d < 0x600) {
                ret = 3;
                if (angle_sub_signed(obj->unk0A, D_800F9560[i]) < 0) {
                    ret = 2;
                }
            } else {
                ret = 4;
            }
        }
    }
    return ret;
}
