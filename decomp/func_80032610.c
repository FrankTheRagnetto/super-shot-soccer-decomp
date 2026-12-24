/* dash_dribble_start - When the player in control presses dash with the ball from almost standing, he knocks it further ahead in the chosen direction and sprints after it. */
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
extern s16 D_800F9560[24];
s32 dribble_catch_up_ball(Obj *, u8, s32, s32, s32);
s32 angle_sub_signed(s32, s32);
void player_steer_to_ball_trail(Obj *, u8, s32, s32, s32);
void obj_anim_change(Obj *, u8, s32, s32, s32, s32);
void task_sleep(s32);
void dribble_push_ball_ahead(Obj *, u8, s32, s32, s32, s32);
void dribble_follow_through(Obj *, u8, s32, s32, s32, s32, s32);

void dash_dribble_start(Obj *obj, u8 i)
{
    s16 h = obj->unk80;
    s16 a = obj->unk0A;
    s32 dir;

    if (dribble_catch_up_ball(obj, i, 0x38, 0x1C0, 0x1210) != -1) {
        dir = angle_sub_signed(obj->spin, h) > 0;
        obj->spin = h;
        player_steer_to_ball_trail(obj, i, 4, 0, 0);
        obj->heading = D_800F9560[i];
        obj_anim_change(obj, i, 0x38, 0x1C0, 0xE3, dir);
        task_sleep(3);
        obj->accel = obj->unk40[6];
        obj->unk2C = obj->unk40[7];
        dribble_push_ball_ahead(obj, i, h, 0x14, 0x1CCC, 0x369D0);
        dribble_follow_through(obj, i, 2, h, a, 0x14, 1);
    }
}
