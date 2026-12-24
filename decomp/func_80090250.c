/* team_select_home - The team choice screen: shows the 3x12 grid of teams, keeps the three hidden teams locked until their competition is won and team 35 always locked, and stores the chosen team as the home team. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u16 D_800E971C;
extern u16 D_800F0FB0[2];
extern u8 D_8010C546[];
extern u8 D_8009CCF8[];
void script_start(void *, int);
void task_sleep(int);
void sprite_show(int);
u16 team_grid_cursor_move(int, u16 *, u16 *, u8 (*)[12], int);
void team_grid_icon_place(int, int, int);
void team_preview_left_show(int);
void sfx_play(int);
s32 team_select_home(void)
{
  u8 grid[3][12];
  u16 a;
  u16 b;
  s32 i;
  s32 j;
  s32 prev;
  unsigned char new_var;
  s32 ret;
  script_start(D_8009CCF8, 1);
  for (i = 0; i < 3; i++)
  {
    for (j = 11; j >= 0; j--)
    {
      grid[i][j] = 1;
    }

  }

  task_sleep(0x1F);
  for (i = 0; i < 3; i++)
  {
    if ((grid[2][i + 8] = D_8010C546[i]) == 1)
    {
      sprite_show(i + 0xA0);
    }
  }

  grid[2][11] = 0;
  task_sleep(0x32);
  prev = -1;
  D_800E971C = 0;
  b = 0;
  a = 0;
  new_var = 1;
  sprite_show(0x47);
  while (new_var)
  {
    D_800E971C = team_grid_cursor_move(0, &a, &b, grid, 99);
    team_grid_icon_place(0x47, a, b);
    if (prev != D_800E971C)
    {
      prev = D_800E971C;
      team_preview_left_show(prev);
      task_sleep(1);
    }
    if (D_800F0FB0[0] & 0x40)
    {
      sfx_play(3);
      ret = 0;
      break;
    }
    if (D_800F0FB0[0] & 0x10)
    {
      sfx_play(4);
      ret = -1;
      break;
    }
    task_sleep(1);
  }

  return ret;
}
