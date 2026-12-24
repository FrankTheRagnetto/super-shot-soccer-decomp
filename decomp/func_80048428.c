/* special14_dash_with_ball - Special kind 14: the player shoots forward at very high speed with the (hidden) ball carried along with his body, then stops with the ball at his feet. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 unk0; s16 unk2; u8 pad[0x38 - 4]; } Anim;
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
    u8  pad38[0x73 - 0x38];
    u8  unk73;
    u8  pad74[0x88 - 0x74];
    Anim *unk88;
    s32 unk8C;
    u8  pad90[0xD1 - 0x90];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[24];

int player_reach_ball_for_kick();
int player_task_restart();
void special_shot_start();
void ball_touch_record();
void player_anim_start_turned();
void ball_forecast_get();
int angle_from_point();
int obj_dist_to_point();
void anim_wait_frame();
void crowd_react_strike();
void point_behind_obj();
void task_sleep();
void ball_stick_to_feet();
void special_shot_finish();
void anim_wait_end();

void special14_dash_with_ball(Obj *arg0, u8 arg1) {
    s32 v[2];
    u8 kick;
    s16 spin;
    s32 h;
    s32 t;

    kick = arg0->kick;
    if (player_reach_ball_for_kick(arg0, arg1, 0x2341) == -1) {
        arg0->kick = 0x6A;
        player_task_restart(arg1);
        return;
    }
    special_shot_start(arg1, kick);
    ball_touch_record(arg0, arg1, 0, 3);
    player_anim_start_turned(arg0, arg1, 0x92, 0x100, 0x71, 0);
    spin = arg0->spin;
    if (arg0->speed < 0x14000) {
        arg0->speed = 0x14000;
    }
    ball_forecast_get(8, v);
    h = angle_from_point(arg0, v[0], v[1]);
    t = obj_dist_to_point(arg0, v[0], v[1]);
    arg0->unk2C = arg0->speed = t / 8;
    arg0->accel = 0;
    arg0->heading = arg0->spin = h;
    anim_wait_frame(arg0, 8);
    arg0->spin = arg0->heading = spin;
    arg0->speed = arg0->accel = 0;
    anim_wait_frame(arg0, 0xE);
    crowd_react_strike();
    arg0->speed = 0x60000;
    point_behind_obj(arg0, arg1, 0xBBBBB8, arg0->spin, &D_800F7D28[23].unk8C);
    D_800F7D28[23].speed = D_800F7D28[23].accel = 0;
    {
    Obj *b = D_800F7D28;
    goto test;
loop:
    b[23].x = arg0->x;
    b[23].y = arg0->y;
    {
    Anim *an = arg0->unk88;
    an += arg0->unk73 >> 1;
    b[23].z = arg0->z - (an->unk2 << 12);
    }
    task_sleep(1);
test:
    if (arg0->unk73 < 0x2C) {
        goto loop;
    }
    }
    D_800F7D28[23].z = D_800F7D28[23].vz = 0;
    arg0->speed = arg0->accel = 0;
    ball_stick_to_feet(arg0, arg1, 0x369D0, arg0->spin);
    D_800F7D28[23].z = 0;
    D_800F7D28[23].gravity = 0x2000;
    D_800F7D28[23].heading = arg0->heading;
    D_800F7D28[23].speed = D_800F7D28[23].accel = 0;
    special_shot_finish(arg1);
    anim_wait_end(arg0);
    arg0->kick = 0x6A;
    player_task_restart(arg1);
}
