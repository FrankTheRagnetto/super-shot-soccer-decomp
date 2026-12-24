/* pause_menu_run - Runs the pause menu during a match: Continue, team settings (formation and style), camera, or Quit, moving with the d-pad and choosing with Cross, Start or Triangle closing it. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800FC1D8;
extern u16 D_800F0FB0[];
extern char D_800988AC[];
extern char D_800988BE[];
extern char D_800989A6[];
extern char D_800989CA[];
extern char D_800989EE[];
extern char D_80098A12[];
extern char D_80098A36[];
int script_start();
int sfx_play();
int task_sleep();
int script_channel_start();
int menu_cursor_updown();
int pause_team_settings_run();
int pause_camera_select_run();
int pause_quit_confirm();
int script_channel_stop();
int script_is_running();
void pause_menu_run(void)
{
  u16 sp10;
  s32 loop;
  if (D_800FC1D8 == 0)
  {
    script_start(D_800988AC, 0);
  }
  else
  {
    script_start(D_800988BE, 0);
  }
  sfx_play(3);
  task_sleep(1);
  script_channel_start(1, D_800989A6);
  task_sleep(8);
  sp10 = 0;
  loop = 1;
  do
  {
    if (D_800F0FB0[D_800FC1D8] & 0x810)
    {
      loop = 0;
    }
    if (menu_cursor_updown(D_800FC1D8, &sp10, 4, 1) == 1)
    {
      switch (sp10)
      {
        case 0:
          script_channel_start(1, D_800989A6);
          break;
        case 1:
          script_channel_start(1, D_800989CA);
          break;
        case 2:
          script_channel_start(1, D_800989EE);
          break;
        case 3:
          script_channel_start(1, D_80098A12);
          break;
      }
      task_sleep(4);
    }
    if (D_800F0FB0[D_800FC1D8] & 0x40)
    {
      sfx_play(3);
      switch (sp10)
      {
        case 0:
          loop = 0;
          break;
        case 1:
          pause_team_settings_run();
          break;
        case 2:
          pause_camera_select_run();
          break;
        case 3:
          pause_quit_confirm();
          break;
      }
      task_sleep(1);
    }
    task_sleep(1);
  } while (loop != 0);
  sfx_play(4);
  script_channel_stop(1);
  script_channel_stop(2);
  script_channel_start(0, D_80098A36);
  while (script_is_running() == 1)
  {
    task_sleep(1);
  }
}
