/* match_session_run - Runs one whole match from start to finish: shows the cup, league or knockout screen first, loads everything, starts the game, waits until it ends or the player quits, then cleans up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u16 D_800DF5E8[];
extern u8 D_800E9664;
extern u8 D_800EC570;
extern u8 D_800ECDF9;
extern u8 D_800F0E96;
extern u8 D_800F77AD;
extern s8 D_800F7C18;
extern s32 D_800F7C34;
extern u8 D_800F9550;
extern s8 D_800F0FA6;
extern u8 D_800F0FA7;
extern u8 D_800D0808[][2];
extern u8 D_800F955C;
extern u8 D_800F955D;
extern s32 D_800ECE40;
extern s8 D_801034E9;
extern s32 D_8002090C;

void set_clear_color();
void screen_mode_set();
void task_start();
int task_is_active();
void load_both_team_data_call(void);
void camera_init_projection(void);
void world_coord_init(void);
void match_kill_tasks(void);
void tournament_round_screen();
void team_skill_levels_set(void);
void match_teams_reset(void);
void sky_ground_colors_init(void);
void match_objects_reset();
void camera_script_start();
void prematch_setup_start();
void goal_scene_init(void);
void team_sound_banks_free(void);
void match_options_apply(void);
void goal_net_setup(void);
void match_kits_choose();
void script_stop(void);
void fade_set_layer();
void fade_in_black();
void fade_out_black();
void fade_set_black(void);
void fade_clear(void);
void frame_buffers_reset();
void options_screen_run();
void league_table_screen();
void knockout_bracket_screen();
void task_sleep();
void pad_buttons_default_set();
void star_players_pick();
void fade_out_black_wait();

void match_session_run(s32 arg0) {
    frame_buffers_reset();
    fade_clear();
    D_800F0FA6 = 0;
    if (arg0 == 1) {
        options_screen_run(1);
    }
    switch (D_800ECDF9) {
    case 1:
        tournament_round_screen(1, D_800F9550);
        break;
    case 2:
        league_table_screen(1);
        break;
    case 3:
        knockout_bracket_screen(1);
        break;
    }
    task_sleep(2);
    if (D_800F0FA6 > 0) {
        return;
    }
    script_stop();
    match_kits_choose(0);
    fade_out_black(1);
    screen_mode_set(2);
    D_800F77AD = 0;
    load_both_team_data_call();
    pad_buttons_default_set();
    D_800F955C = D_800D0808[D_800E9664][0];
    D_800F955D = D_800D0808[D_800E9664][1];
    match_objects_reset(0);
    D_800ECE40 = 0;
    D_800F7C34 = 0;
    match_options_apply();
    D_800EC570 = 0;
    D_801034E9 = 1;
    task_start((u8 *)load_both_team_data_call + 0x20, 3);
    while (D_800EC570 == 0) {
        task_sleep(1);
    }
    D_800F7C18 = 0;
    D_800F0E96 = 0;
    D_800F0FA7 = 0;
    team_skill_levels_set();
    set_clear_color(0, 0, 0);
    fade_set_black();
    fade_in_black(8);
    D_800F77AD = 2;
    match_teams_reset();
    D_800DF5E8[0] = 9;
    D_800DF5E8[1] = 9;
    prematch_setup_start(0);
    while (D_800EC570 < 7) {
        task_sleep(1);
    }
    sky_ground_colors_init();
    fade_set_black();
    fade_in_black(0x1E);
    camera_script_start(0x49);
    camera_init_projection();
    world_coord_init();
    D_800F77AD = 5;
    fade_set_layer(7);
    while (D_800EC570 < 9 || D_801034E9 == 1) {
        task_sleep(1);
    }
    fade_set_layer(0);
    match_objects_reset(1);
    goal_net_setup();
    goal_scene_init();
    star_players_pick();
    task_start(&D_8002090C, 2);
    D_800F77AD = 4;
    while (D_800F0FA6 == 0 && task_is_active(2) == 1) {
        task_sleep(1);
    }
    fade_out_black_wait(8);
    match_kill_tasks();
    script_stop();
    D_800F77AD = 0;
    team_sound_banks_free();
    task_sleep(2);
}
