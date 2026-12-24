/* player_stumble_lose_ball - Makes a player hit by the shockwave special stumble: he stops, and if he had the ball it pops away from him, then he gets up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0xD0 - 0x38];
    u8  unkD0;
    u8  padD1[0x100 - 0xD1];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u8 D_800E9624;

void player_stop_stand();
void player_anim_start_turned();
void ball_touch_record();
void match_event_push();
void ball_launch_start();
void special_shot_interrupt();
void anim_wait_frame();
void anim_wait_end();
void player_task_restart();

void player_stumble_lose_ball(Obj *obj, u8 idx) {
    obj->accel = 0;
    obj->speed = 0;
    obj->flags |= 0x2000;
    if (D_800F0F42 == idx) {
        D_800F7D28[23].accel = 0;
        D_800F7D28[23].speed = 0;
    }
    player_stop_stand(obj, idx);
    player_anim_start_turned(obj, idx, 0xE4, 0x100, 0xE3, 0);
    if (D_800F0F42 == idx) {
        D_800F7C71 = idx;
        ball_touch_record(obj, idx, 1, 0);
        D_800F0F42 = 0x17;
        D_800F0EE5 = 0x17;
        D_800F7D28[23].gravity = 0x2000;
        D_800E9624 = 1;
        match_event_push(3, idx, 0);
        ball_launch_start(D_800F7D28[23].heading, 0x14000, 0, 0, D_800F7D28[23].gravity, 0);
        special_shot_interrupt(idx);
        if (idx < 0xB) {
            D_800F7D28[23].unkD0 = 0xC;
        } else {
            D_800F7D28[23].unkD0 = 1;
        }
    }
    anim_wait_frame(obj, 0xE);
    obj->speed = 0x5D9F;
    anim_wait_frame(obj, 0x2A);
    obj->speed = 0;
    anim_wait_end(obj);
    player_anim_start_turned(obj, idx, 0x116, 0x100, 0xE3, 0);
    anim_wait_end(obj);
    obj->flags &= 0xDFFF;
    player_stop_stand(obj, idx);
    player_task_restart(idx);
}
