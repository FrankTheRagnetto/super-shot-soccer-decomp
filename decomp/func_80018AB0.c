/* knockout_advance_round - Plays out a knockout round: the player's team always goes through, every other tie is decided by a coin toss; returns how many teams are left. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern s32 D_800D08EC;
extern s32 D_800D08F0;
extern u8 D_800FA130[][17];
s32 func_800A0F98();
s32 func_80018AB0(s32 arg0)
{
  s32 i;
  s32 j;
  s32 w;
  int new_var;
  s32 n;
  s32 r;
  i = (new_var = 0);
  j = new_var;
  if (D_800D08EC > new_var)
  {
    do
    {
      if ((D_800FA130[D_800D08F0][i] == arg0) || (D_800FA130[D_800D08F0][i + 1] == arg0))
      {
        w = arg0;
      }
      else
        if (func_800A0F98() & 1)
      {
        w = D_800FA130[D_800D08F0][i];
      }
      else
      {
        w = D_800FA130[D_800D08F0][i + 1];
      }
      i += 2;
      D_800FA130[D_800D08F0 + 1][j++] = w;
    }
    while (i < D_800D08EC);
  }
  n = D_800D08EC >> 1;
  r = D_800D08F0 + 1;
  D_800FA130[r][j] = 0xFF;
  D_800D08EC = n;
  D_800D08F0 = r;
  return n;
}
