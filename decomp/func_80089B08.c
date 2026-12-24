/* result_goal_list_scroll - On the end-of-match result screen, shows the list of goals and lets the player scroll it up and down until he presses a button to go back. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_80099046[];
extern u8 D_8010C774;
extern u16 D_800F0FA0;
extern u16 D_800F0FB0;
void script_start(u8 *, s32);
void sfx_play(s32);
void result_goal_list_rows_draw(u16, s32);
void task_sleep(s32);
void result_goal_list_scroll(void)
{
  u16 sel;
  int new_var;
  s32 max;
  sel = 0;
  max = D_8010C774 - 3;
  script_start(D_80099046, 0);
  new_var = 3;
  while (1)
  {
    if (D_800F0FA0 & 0x4000)
    {
      sfx_play(5);
      if (sel < max)
      {
        sel++;
      }
    }
    if (D_800F0FA0 & 0x1000)
    {
      sfx_play(5);
      if (sel != 0)
      {
        sel--;
      }
    }
    result_goal_list_rows_draw(sel, 0x189);
    if (D_800F0FB0 & 0x50)
    {
      break;
    }
    task_sleep(1);
  }

  sfx_play(new_var);
  task_sleep(1);
}
