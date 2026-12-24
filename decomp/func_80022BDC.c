/* restart_throw_in - Runs a throw-in: stops play, cancels special shots, puts the ball on the sideline where it went out, picks the thrower and gives him control, shows the throw-in caption and camera, then lets play restart when the ball is thrown. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800FBE5C;
extern s16 D_800FB536;
extern u8 D_800E9620;
extern u8 D_800F7C70;
extern s16 D_800FB58C;
extern u8 D_800ECDF8;
extern u8 D_800F7CD6;
extern u8 D_800F0F42;
extern u8 D_800F77AC;
extern u8 D_800F0EE5;
extern u16 D_800FB588;
extern s32 D_800F9444;
void restart_prepare();
void ball_pos_save();
void restart_whistle_and_pause();
void special_shots_cancel();
void teams_refresh_for_restart();
void ball_restore_saved_pos();
void offside_reset();
void outfield_restart_positions();
void keepers_task_restart();
void ball_place_throw_in();
void throw_in_taker_pick();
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
int match_wait_event_keep_shape();
void control_switch_task_team0();
void control_resume_with_keepers();
char camera_cutscene_end();
void restart_throw_in(u8 arg0, u16 arg1)
{
  restart_prepare(0);
  ball_pos_save(0xFE400000);
  D_800FBE5C = 7;
  restart_whistle_and_pause(0);
  special_shots_cancel(0);
  teams_refresh_for_restart(1);
  D_800FB536 = 1;
  D_800E9620 = arg0;
  D_800F7C70 = arg0;
  offside_reset();
  ball_restore_saved_pos();
  outfield_restart_positions(1);
  keepers_task_restart(1);
  ball_place_throw_in(arg1);
  throw_in_taker_pick();
  D_800F0F42 = 0x17;
  D_800F0EE5 = D_800F77AC;
  D_800FB588 = D_800F77AC;
  if (arg1 < 11)
  {
    controlled_set_team0(D_800F77AC, 9);
  }
  else
  {
    controlled_set_team1(D_800F77AC, 9);
  }
  player_apply_requested_action(D_800F77AC);
  if (D_800F9444 < 0)
  {
    camera_script_start(0x23);
  }
  else
  {
    camera_script_start(0x24);
  }
  task_sleep(2);
  ball_touch_history_reset();
  goal_net_reset_wrap();
  match_event_announce(1, arg0);
  task_sleep(2);
  players_anim_blend_clear();
  GsSetLsMatrix_v2(4);
  players_idle_to_computer();
  restart_play_on(1);
  if (arg1 < 11)
  {
    control_switch_task_team1();
    D_800FB58C = match_wait_event_keep_shape(5, 7, 8);
    control_switch_task_team0();
  }
  else
  {
    control_switch_task_team0();
    D_800FB58C = match_wait_event_keep_shape(0x25, 0x27, 0x28);
    control_switch_task_team1();
  }
  control_resume_with_keepers();
  D_800ECDF8 = 1;
  D_800F7CD6 = 1;
  camera_cutscene_end();
  D_800FBE5C = 12;
}
