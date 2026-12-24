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
void func_80093F7C(u8 *, s32);
void func_8008DFF0(s32);
void func_80089BF8(u16, s32);
void func_800149AC(s32);
void func_80089B08(void)
{
  u16 sel;
  int new_var;
  s32 max;
  sel = 0;
  max = D_8010C774 - 3;
  func_80093F7C(D_80099046, 0);
  new_var = 3;
  while (1)
  {
    if (D_800F0FA0 & 0x4000)
    {
      func_8008DFF0(5);
      if (sel < max)
      {
        sel++;
      }
    }
    if (D_800F0FA0 & 0x1000)
    {
      func_8008DFF0(5);
      if (sel != 0)
      {
        sel--;
      }
    }
    func_80089BF8(sel, 0x189);
    if (D_800F0FB0 & 0x50)
    {
      break;
    }
    func_800149AC(1);
  }

  func_8008DFF0(new_var);
  func_800149AC(1);
}
