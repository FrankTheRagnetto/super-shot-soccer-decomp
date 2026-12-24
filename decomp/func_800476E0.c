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

int player_reach_ball_for_kick();
int player_task_restart();
void special_shot_start();
int ball_touch_record();
void player_anim_start_turned();
void ball_forecast_get();
int angle_from_point();
int obj_dist_to_point();
int anim_wait_frame();
int fixed_mul();
void special_move_knock_ball_ahead();
int crowd_react_strike();
int crowd_react_hush();
int anim_wait_end();
int ball_push_if_owner();
void task_sleep();
void special_shot_finish();

void special09_leap_dribble(Obj *arg0, u8 arg1) {
    s32 v[2];
    u8 kick;
    s32 h;
    s32 spd;
    s32 r;
    u16 n;

    kick = arg0->kick;
    if (player_reach_ball_for_kick(arg0, arg1, 0x2341) == -1) {
        arg0->kick = 0x6A;
        player_task_restart(arg1);
        return;
    }
    special_shot_start(arg1, kick);
    ball_touch_record(arg0, arg1, 0, 3);
    crowd_react_hush();
    player_anim_start_turned(arg0, arg1, 0x56, 0x100, 0x71, 0);
    arg0->z = 0x1000;
    if (arg0->speed < 0x14000) {
        arg0->speed = 0x14000;
    }
    spd = fixed_mul(arg0->speed, 0x1800);
    ball_forecast_get(10, v);
    h = angle_from_point(arg0, v[0], v[1]);
    r = obj_dist_to_point(arg0, v[0], v[1]);
    arg0->accel = 0;
    arg0->heading = arg0->spin = h;
    arg0->unk2C = arg0->speed = (r + 0x28F5C) / 10;
    anim_wait_frame(arg0, 0xC);
    r = fixed_mul(spd, 0x1199);
    arg0->unk2C = arg0->speed = spd;
    special_move_knock_ball_ahead(arg0, arg1, h, r, 0);
    D_800F7D28[23].kick = 9;
    crowd_react_strike();
    arg0->gravity = 0x1767;
    arg0->vz = 0xA3D1;
    arg0->unkBD = 0x3C;
    anim_wait_end(arg0);
    player_anim_start_turned(arg0, arg1, 0x34, 0x180, 0xE3, 0);
    for (n = 0; n < 60 && D_800F0F42 == 0x17 && arg1 == D_800F0EE5; n++) {
        if (D_800F7D28[23].z < 0x10624 && D_800E9780[arg1] < 0x7A61) {
            D_800F7D28[23].z = D_800F7D28[23].vz = 0;
            D_800F0EE5 = D_800F0F42 = arg1;
            ball_push_if_owner(arg1, arg0->unk0A, D_800F7D28[23].speed, -(D_800F7D28[23].speed / 16));
            break;
        }
        task_sleep(1);
    }
    special_shot_finish(arg1);
    arg0->kick = 0x6A;
    player_task_restart(arg1);
}
