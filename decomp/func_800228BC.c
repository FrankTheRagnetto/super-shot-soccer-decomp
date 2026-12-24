/* restart_goal_kick - Runs a goal kick: stops play, cancels special shots, puts the ball at the corner of the goal area, gives the goalkeeper control, shows the goal-kick caption and camera, then lets play restart when he kicks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[0x30];
    s32 speed;
    u8 pad34[0x100 - 0x34];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800FBE5C;
extern s16 D_800FB536;
extern u8 D_800E9620;
extern u8 D_800F7C70;
extern s16 D_800FB58C;
extern u8 D_800ECDF8;
extern u8 D_800F7CD6;

void restart_prepare();
void ball_pos_save();
void restart_whistle_and_pause();
void special_shots_cancel();
void teams_refresh_for_restart();
void ball_restore_saved_pos();
void offside_reset();
void outfield_restart_positions();
void ball_place_goal_kick();
void ball_hand_holder_clear();
void controlled_set_team0();
void controlled_set_team1();
void player_task_restart();
void camera_script_start();
void goal_net_reset_wrap();
void match_event_announce();
void task_sleep();
void players_anim_blend_clear();
void GsSetLsMatrix_v2();
void players_idle_to_computer();
void restart_play_on();
void control_switch_task_team1();
int match_wait_event_keep_shape();
void control_switch_task_team0();
void control_resume_with_keepers();

void restart_goal_kick(u8 arg0, u16 arg1)
{
    restart_prepare(0);
    ball_pos_save(0xFE400000);
    D_800FBE5C = 7;
    restart_whistle_and_pause(0);
    special_shots_cancel(0);
    teams_refresh_for_restart(1);
    D_800FB536 = 3;
    D_800E9620 = arg0;
    D_800F7C70 = arg0;
    ball_restore_saved_pos();
    offside_reset();
    outfield_restart_positions(1);
    ball_place_goal_kick(arg1);
    ball_hand_holder_clear();
    if (arg1 < 11) {
        controlled_set_team0(0, 15);
    } else {
        controlled_set_team1(11, 15);
    }
    player_task_restart(0);
    player_task_restart(11);
    camera_script_start(0x29);
    goal_net_reset_wrap();
    match_event_announce(5, arg0);
    task_sleep(2);
    players_anim_blend_clear();
    GsSetLsMatrix_v2(4);
    players_idle_to_computer();
    task_sleep(15);
    while (D_800F7D28[arg1].speed > 0) {
        task_sleep(1);
    }
    restart_play_on(1);
    if (arg1 < 11) {
        control_switch_task_team1();
        D_800FB58C = match_wait_event_keep_shape(7, 5, 0);
        control_switch_task_team0();
    } else {
        control_switch_task_team0();
        D_800FB58C = match_wait_event_keep_shape(0x27, 0x25, 0);
        control_switch_task_team1();
    }
    control_resume_with_keepers();
    D_800ECDF8 = 1;
    D_800F7CD6 = 1;
    D_800FBE5C = 12;
}
