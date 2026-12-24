/* restart_foul_or_offside - Runs the restart after a foul or offside: shows any card, then sets up a penalty if the foul was inside the area or a free kick otherwise, and waits for the kick. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: The variable `one` (`one = 1;`, then `first == one` twice and `D_800FB585 = one;`) in place of a plain 1, and `r = 7; D_800FBE5C = r;` in place of a plain 7.
   Why: The natural C gives 342 of the 381 words. The original reloads the constant 1 at each use, which gcc does only for a variable that found no free register; and keeping the 7 in a variable stops gcc from merging two endings that the original keeps apart. */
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
extern s16 D_800DF5E8[];
extern u8 D_800ECDC8;
extern s32 D_800F9548[];
extern s32 D_800FB578[];
extern u16 D_800FB586;
extern u16 D_800FB588;
extern u8 D_800FB585;
extern u8 D_800FBE40;

void restart_prepare();
void ball_pos_save();
void crowd_react_foul();
void match_event_announce();
void restart_whistle_and_pause();
void special_shots_cancel();
void ball_restore_saved_pos();
int ball_in_attacked_box();
void foul_card_check();
void task_sleep();
void teams_refresh_for_restart();
int player_attack_dir();
void offside_reset();
void outfield_restart_positions();
void keepers_task_restart();
void ball_touch_history_reset();
void ball_place_penalty();
void ball_place_free_kick();
void set_piece_kicker_replace();
void controlled_set_team0();
void controlled_set_team1();
void controlled_auto_team1();
void controlled_auto_team0();
void player_apply_requested_action();
void camera_script_start();
void goal_net_reset_wrap();
void players_anim_blend_clear();
void GsSetLsMatrix_v2();
void players_idle_to_computer();
void restart_play_on();
void team_positions_update();
void offside_line_compute();
int match_event_next();
void match_pause_for_restart();
void fade_out_black_wait();
void match_resume_for_restart();
void control_switch_tasks_start();
void control_resume_with_keepers();
int special_kind7_active();
void players_start_block_special();
void camera_cutscene_end();
void match_event_listen_start();

void restart_foul_or_offside(u8 arg0, u8 arg1, u16 arg2) {
    s32 mode;
    s32 home;
    s32 one;
    s32 first;
    s32 r;

    restart_prepare(0);
    ball_pos_save(0xFE400000);
    crowd_react_foul();
    D_800FBE5C = 2;
    D_800FB578[0] = D_800F9548[0];
    D_800FB578[1] = D_800F9548[1];
    if (arg0 != 0x10) {
        match_event_announce(2, arg1);
        restart_whistle_and_pause(1);
        special_shots_cancel(0);
        ball_restore_saved_pos();
        mode = ball_in_attacked_box(arg2) != 1;
        D_800F7C70 = D_800E9620 = arg1;
        D_800FBE40 = 0x14;
        D_800FBE5C = mode + 4;
        foul_card_check((u8)D_800FB586, (u8)D_800FB588);
    } else {
        match_event_announce(3, arg1);
        restart_whistle_and_pause(1);
        special_shots_cancel(0);
        ball_restore_saved_pos();
        mode = 2;
        D_800FBE40 = 0x18;
        D_800FBE5C = 6;
        task_sleep(2);
    }
    one = 1;
    first = 1;
    D_800E9620 = arg1;
    D_800F7C70 = arg1;
    teams_refresh_for_restart(1);
    home = arg2 < 11;
loop:
    if (D_800F9548[1] > 0x1222000) {
        D_800F9548[1] = 0x1222000;
    }
    if (D_800F9548[1] < -0x1222000) {
        D_800F9548[1] = -0x1222000;
    }
    if (D_800F9548[0] > 0x1BD70A4) {
        D_800F9548[0] = 0x1BD70A4;
    }
    if (D_800F9548[0] < -0x1BD70A4) {
        D_800F9548[0] = -0x1BD70A4;
    }
    if (mode != 0 && D_800F9548[1] > -0x4B17E3 && D_800F9548[1] < 0x4B17E3) {
        if (player_attack_dir(arg2) == 0) {
            if (D_800F9548[0] > 0x18CCCC6) {
                D_800F9548[0] = 0x18CCCC6;
                if (D_800F9548[1] < 0) {
                    D_800F9548[1] = -0x4CCCCB;
                } else {
                    D_800F9548[1] = 0x4CCCCB;
                }
            }
        } else {
            if (D_800F9548[0] < -0x18CCCC6) {
                D_800F9548[0] = -0x18CCCC6;
                if (D_800F9548[1] < 0) {
                    D_800F9548[1] = -0x4CCCCB;
                } else {
                    D_800F9548[1] = 0x4CCCCB;
                }
            }
        }
    }
    ball_restore_saved_pos();
    offside_reset();
    outfield_restart_positions(1);
    keepers_task_restart(1);
    ball_touch_history_reset();
    D_800F0F42 = 0x17;
    if (mode == 0) {
        D_800FB536 = 7;
        ball_place_penalty(arg2);
        if (home) {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[0];
        } else {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[1] + 11;
        }
        set_piece_kicker_replace();
        if (home) {
            controlled_set_team0(D_800F77AC, 11);
            task_sleep(1);
            controlled_set_team1(11, 5);
        } else {
            controlled_set_team1(D_800F77AC, 11);
            task_sleep(1);
            controlled_set_team0(0, 5);
        }
        player_apply_requested_action(D_800F77AC);
        camera_script_start(0x2B);
        goal_net_reset_wrap();
        if (first == one) {
            match_event_announce(7, arg1);
        }
        task_sleep(2);
        players_anim_blend_clear();
        task_sleep(2);
        GsSetLsMatrix_v2(4);
        players_idle_to_computer();
        restart_play_on(1);
        D_800FBE5C = 7;
    } else {
        if (mode == 1) {
            D_800FB536 = 5;
        } else {
            D_800FB536 = 6;
        }
        ball_place_free_kick(arg2);
        if (home) {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[0];
        } else {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[1] + 11;
        }
        set_piece_kicker_replace();
        if (home) {
            controlled_set_team0(D_800F77AC, 12);
            controlled_auto_team1();
        } else {
            controlled_set_team1(D_800F77AC, 12);
            controlled_auto_team0();
        }
        player_apply_requested_action(D_800F77AC);
        camera_script_start(0x2C);
        goal_net_reset_wrap();
        if (first == one) {
            match_event_announce(4, arg1);
        }
        task_sleep(2);
        players_anim_blend_clear();
        task_sleep(2);
        GsSetLsMatrix_v2(4);
        players_idle_to_computer();
        restart_play_on(1);
        r = 7;
        D_800FBE5C = r;
    }
    first = 0;
    D_800FB585 = one;
    while (1) {
        team_positions_update();
        if (home) {
            offside_line_compute(12);
        } else {
            offside_line_compute(1);
        }
        if ((r = match_event_next()) != 0) {
            D_800FB58C = r;
            break;
        }
        if (home) {
            if (D_800F77AC != D_800DF5E8[0]) {
                match_pause_for_restart();
                fade_out_black_wait(8);
                teams_refresh_for_restart(1);
                match_resume_for_restart();
                D_800ECDC8 = 0;
                goto loop;
            }
        } else {
            if (D_800F77AC != D_800DF5E8[1] + 11) {
                match_pause_for_restart();
                fade_out_black_wait(8);
                teams_refresh_for_restart(1);
                match_resume_for_restart();
                D_800ECDC8 = 0;
                goto loop;
            }
        }
        task_sleep(1);
    }
    control_switch_tasks_start();
    control_resume_with_keepers();
    if (special_kind7_active() == 0) {
        players_start_block_special();
    } else {
        camera_cutscene_end();
    }
    D_800F7CD6 = 1;
    D_800ECDF8 = 1;
    match_event_listen_start();
    D_800FBE5C = 12;
}
