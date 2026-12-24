/* special_spin_dribble_start - Starts special kind 16: the player whirls round for half a second, faster and faster, and if he still has the ball he sets off with it in special mode (ball hidden) for up to 2 seconds. (name and description are a best reading, not yet confirmed) */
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
extern u8 D_800F0F42;
extern u8 D_800F94F9;
s32 player_reach_ball_for_kick(Obj *, u8, s32);
void player_task_restart(u8);
void special_shot_start(u8, u8);
void ball_touch_record(Obj *, u8, s32, s32);
void task_sleep(s32);
void crowd_react_strike(void);

void special_spin_dribble_start(Obj *obj, u8 i)
{
    u8 kick = obj->kick;
    s16 spin0;
    s16 a;
    s32 step;
    u16 n;
    s32 t;
    s32 buf[2];

    if (player_reach_ball_for_kick(obj, i, 0x2341) == -1) {
        obj->kick = 0x6A;
        player_task_restart(i);
        return;
    }
    special_shot_start(i, kick);
    ball_touch_record(obj, i, 0, 3);
    n = 0;
    step = 0x2D0000;
    spin0 = obj->spin;
    obj->accel = 0;
    obj->speed = 0;
    a = spin0;
    do {
        t = step;
        step += 0x2D0000;
        a += t >> 16;
        obj->unk0A = a;
        obj->spin = a;
        task_sleep(1);
        n++;
    } while (n < 30);
    if (i == D_800F0F42) {
        crowd_react_strike();
        obj->flags |= 0x400;
        D_800F94F9 = 0x10;
        obj->heading = spin0;
        obj->spin = spin0;
    }
    player_task_restart(i);
}
