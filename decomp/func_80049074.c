/* special10_spin_sweep - Special kind 10: the player stops the ball, steps up to it and turns a full circle, knocking down the opponents near him as the sweep passes them (goalkeepers excluded). (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 unk06;
    u8 pad08[0x30 - 0x08];
    s32 speed; s32 accel;
    u8 pad38[0x6E - 0x38];
    u16 unk6E;
    u8 pad70[0xD1 - 0x70];
    u8 unkD1;
    u8 padD2[0x100 - 0xD2];
} Obj;
extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern s16 D_800F9560[];
int player_reach_ball_for_kick();
int player_task_restart();
int ball_stop_if_owner();
int special_shot_start();
int SquareRoot0_v3();
int player_anim_start_turned();
int task_sleep();
int crowd_react_strike();
int angle_diff();
void player_knocked_down_by_tackle();
int anim_wait_end();
void special_shot_finish();

void special10_spin_sweep(Obj *arg0, u8 arg1) {
    u8 st;
    s32 v;
    s16 ang;
    s32 start;
    s32 i;
    s32 j;
    u16 anim;
    s32 unused[4];

    st = arg0->unkD1;
    if (player_reach_ball_for_kick(arg0, arg1, 0xB64) == -1) {
        arg0->unkD1 = 0x6A;
        player_task_restart(arg1);
        return;
    }
    ball_stop_if_owner(arg1);
    special_shot_start(arg1, st);
    v = (SquareRoot0_v3(D_800E9780[arg1]) << 12) - 0x28F5C;
    if (v < 0) {
        v = 0;
    }
    arg0->speed = v / 4;
    arg0->accel = 0;
    player_anim_start_turned(arg0, arg1, 0x9E, 0x100, 0x71, 0);
    ang = D_800F7D28[arg1].unk06;
    task_sleep(4);
    crowd_react_strike();
    start = 1;
    arg0->accel = 0;
    arg0->speed = 0;
    if (arg1 < 11) {
        start = 12;
    }
    for (i = 0; i < 25; i++) {
        ang += 0xA3;
        for (j = start; j < start + 10; j++) {
            if ((D_800F7D28[j].flags & 0x8000) && D_800E9780[j] < 0x48C84) {
                anim = D_800F7D28[j].unk6E & 0xFFFE;
                if ((s16)angle_diff(ang, D_800F9560[j]) >= 0x556 && anim != 0xAC && anim != 0xDE && anim != 0xE0) {
                    player_knocked_down_by_tackle(arg1, (u8)j, D_800F9560[j], 2, 0);
                }
            }
        }
        task_sleep(1);
    }
    anim_wait_end(arg0);
    special_shot_finish(arg1);
    arg0->unkD1 = 0x6A;
    player_task_restart(arg1);
}
