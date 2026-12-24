/* restart_corner - Runs a corner kick: stops play, places the ball at the corner, picks the kicker, shows the caption and camera, then waits for the kick; sets it all up again if the kicker is changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800FBE5C;
extern s16 D_800FB536;
extern u8 D_800E9620;
extern u8 D_800F7C70;
extern u16 D_800FB58C;
extern u8 D_800ECDF8;
extern u8 D_800F7CD6;
extern u8 D_800F0F42;
extern u8 D_800F77AC;
extern u8 D_800F0EE5;
extern u8 D_800DF5E8[];
extern u8 D_800ECDC8;

void restart_prepare();
void ball_pos_save();
void restart_whistle_and_pause();
void special_shots_cancel();
void teams_refresh_for_restart();
void ball_restore_saved_pos();
void offside_reset();
void outfield_restart_positions();
void keepers_task_restart();
void ball_place_corner();
void set_piece_kicker_replace();
void controlled_set_team0();
void controlled_set_team1();
void player_apply_requested_action();
void camera_script_start();
void ball_touch_history_reset();
void goal_net_reset_wrap();
void match_event_announce();
void task_sleep();
void players_anim_blend_clear();
void GsSetLsMatrix_v2();
void players_idle_to_computer();
void restart_play_on();
void control_switch_task_team1();
int set_piece_wait_kick();
void control_switch_task_team0();
void control_resume_with_keepers();
char camera_cutscene_end();
void match_pause_for_restart();
void fade_out_black_wait();
void match_resume_for_restart();

void restart_corner(u8 arg0, u16 arg1)
{
    s32 home;

    restart_prepare(0);
    ball_pos_save(0xFE400000);
    D_800FBE5C = 7;
    restart_whistle_and_pause(0);
    special_shots_cancel(0);
    teams_refresh_for_restart(1);
loop:
        D_800FB536 = 2;
        D_800F7C70 = D_800E9620 = arg0;
        offside_reset();
        home = arg1 < 11;
        ball_restore_saved_pos();
        outfield_restart_positions(1);
        keepers_task_restart(1);
        ball_place_corner(arg1);
        if (home) {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[0];
        } else {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[2] + 11;
        }
        set_piece_kicker_replace();
        D_800F0F42 = 0x17;
        if (home) {
            controlled_set_team0(D_800F77AC, 10);
        } else {
            controlled_set_team1(D_800F77AC, 10);
        }
        player_apply_requested_action(D_800F77AC);
        task_sleep(2);
        camera_script_start(0x27);
        ball_touch_history_reset();
        goal_net_reset_wrap();
        match_event_announce(6, arg0);
        task_sleep(2);
        players_anim_blend_clear();
        GsSetLsMatrix_v2(4);
        players_idle_to_computer();
        restart_play_on(1);
        if (home) {
            control_switch_task_team1();
            if ((D_800FB58C = set_piece_wait_kick(5, 7, 8, 0)) != 0) {
                control_switch_task_team0();
                goto end;
            }
        } else {
            control_switch_task_team0();
            if ((D_800FB58C = set_piece_wait_kick(0x25, 0x27, 0x28, 1)) != 0) {
                goto exit2;
            }
        }
        match_pause_for_restart();
        fade_out_black_wait(8);
        teams_refresh_for_restart(1);
        match_resume_for_restart();
        D_800ECDC8 = 0;
        goto loop;
exit2:
    control_switch_task_team1();
end:
    control_resume_with_keepers();
    D_800ECDF8 = 1;
    D_800F7CD6 = 1;
    camera_cutscene_end();
    D_800FBE5C = 12;
}
