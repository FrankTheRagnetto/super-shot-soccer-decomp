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
void func_80093F7C(void *, int);
void func_800149AC(int);
void func_800964EC(int);
u16 func_800909D0(int, u16 *, u16 *, u8 (*)[12], int);
void func_80090944(int, int, int);
void func_80090B00(int);
void func_8008DFF0(int);
s32 func_80090250(void)
{
  u8 grid[3][12];
  u16 a;
  u16 b;
  s32 i;
  s32 j;
  s32 prev;
  unsigned char new_var;
  s32 ret;
  func_80093F7C(D_8009CCF8, 1);
  for (i = 0; i < 3; i++)
  {
    for (j = 11; j >= 0; j--)
    {
      grid[i][j] = 1;
    }

  }

  func_800149AC(0x1F);
  for (i = 0; i < 3; i++)
  {
    if ((grid[2][i + 8] = D_8010C546[i]) == 1)
    {
      func_800964EC(i + 0xA0);
    }
  }

  grid[2][11] = 0;
  func_800149AC(0x32);
  prev = -1;
  D_800E971C = 0;
  b = 0;
  a = 0;
  new_var = 1;
  func_800964EC(0x47);
  while (new_var)
  {
    D_800E971C = func_800909D0(0, &a, &b, grid, 99);
    func_80090944(0x47, a, b);
    if (prev != D_800E971C)
    {
      prev = D_800E971C;
      func_80090B00(prev);
      func_800149AC(1);
    }
    if (D_800F0FB0[0] & 0x40)
    {
      func_8008DFF0(3);
      ret = 0;
      break;
    }
    if (D_800F0FB0[0] & 0x10)
    {
      func_8008DFF0(4);
      ret = -1;
      break;
    }
    func_800149AC(1);
  }

  return ret;
}
