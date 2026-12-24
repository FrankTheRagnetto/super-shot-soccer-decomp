/* restart_kickoff - Runs a kick-off: resets players and ball, sets up the kicker, fades the picture in, blows the whistle and waits for the kick-off pass before play goes on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_800ECDC8;
extern u16 D_800FB536;
extern u8 D_800FB530;
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800FBE5C;
extern u8 D_800F7C70;
extern u16 D_800FB58C;
extern u8 D_800F7CD6;
extern u8 D_800ECDF8;

void offside_reset();
void ball_touch_history_reset(void);
void ambient_start_crowd(void);
void teams_refresh_for_restart(s32);
void goal_net_reset_wrap(void);
void match_objects_reset(s32);
void kickoff_setup(void);
void players_start_all_tasks(void);
void control_setup_kickoff(s32);
void camera_cutscene_end(void);
void fade_in_black(s32);
void task_sleep(s32);
void restart_play_on(s32);
void match_event_announce(s32, u8);
void team_positions_update(void);
u16 match_event_wait_any(s32, s32, s32);
void control_resume_with_keepers(void);
s32 control_switch_tasks_start(void);

void restart_kickoff(void) {
    u16 temp_v0;

    D_800ECDC8 = 0;
    D_800FB536 = 0;
    D_800FB530 = 0;
    D_800F0EE5 = 0x17;
    D_800F0F42 = 0x17;
    offside_reset();
    ball_touch_history_reset();
    ambient_start_crowd();
    teams_refresh_for_restart(1);
    goal_net_reset_wrap();
    match_objects_reset(1);
    kickoff_setup();
    players_start_all_tasks();
    control_setup_kickoff(0);
    D_800FBE5C = 8;
    camera_cutscene_end();
    fade_in_black(4);
    task_sleep(1);
    restart_play_on(1);
    match_event_announce(0, D_800F7C70);
    while (1) {
        team_positions_update();
        temp_v0 = match_event_wait_any(5, 0x25, 0);
        if (temp_v0 != 0) {
            break;
        }
        task_sleep(1);
    }
    do {
        D_800FB58C = temp_v0;
    } while (0);
    D_800FBE5C = 1;
    D_800F7CD6 = 1;
    do {
        D_800ECDF8 = 1;
    } while (0);
    control_resume_with_keepers();
    task_sleep(1);
    control_switch_tasks_start();
}
