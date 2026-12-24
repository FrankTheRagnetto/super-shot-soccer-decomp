/* teams_refresh_for_restart - Before play restarts applies any line-up changes (substitutions), reloads the players changed, resets players and ball, sets each team's attitude from the score, and picks the player each controller moves. (name and description are a best reading, not yet confirmed) */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
extern u8 D_800E9620;
extern u8 D_800F77AD;
extern u8 D_800F77C8;
extern u8 D_800F7C70;
void task_sleep();
int player_heads_refresh();
int lineup_changes_apply();
int star_players_pick();
int player_looks_undo();
int players_load_abilities();
int match_objects_reset();
int team_attitude_update();
int music_request_play();
void teams_refresh_for_restart(void)
{
  u8 new_var;
  u8 temp_s0;
  D_800F77AD = 0;
  task_sleep(4);
  do
  {
    temp_s0 = D_800F7C70;
    new_var = 0;
    D_800F77C8 = new_var;
    player_looks_undo();
    lineup_changes_apply(new_var);
    new_var = temp_s0;
    lineup_changes_apply(1);
  }
  while (0);
  match_objects_reset(1);
  team_attitude_update();
  D_800E9620 = new_var;
  D_800F7C70 = new_var;
  players_load_abilities();
  if (player_heads_refresh() == 1)
  {
    task_sleep(1);
    music_request_play(3, 1);
  }
  star_players_pick();
  task_sleep(1);
  D_800F77AD = 4;
}
