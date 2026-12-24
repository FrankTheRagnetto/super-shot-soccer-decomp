/* kick_direction_from_input - Reads which way a kick should go: the d-pad direction (turned to match the camera) for a human player, or the computer player's chosen aim. */

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef struct 
{
  s32 a;
  s32 b;
  s16 x8;
  u16 xA;
  u16 xC;
  u16 xE;
  u16 x10;
} G;
typedef struct 
{
  u16 x0;
  u16 x2;
  u16 x4;
  u16 x6;
  char pad[0x78];
  u16 x80;
} S;
extern G D_801029C8;
extern u16 D_800F0E98[];
extern u16 D_800F958C;
s16 kick_direction_from_input(S *arg0, u8 arg1, s32 arg2)
{
  u16 t;
  s32 new_var;
  D_801029C8.x10 = arg0->x6;
  if (arg0->x0 & 4)
  {
    D_801029C8.xA = arg0->x0 & 3;
    t = D_800F0E98[D_801029C8.xA];
    D_801029C8.xC = t;
    if (((s16) t) < 0)
    {
      if ((new_var = arg2) == 0)
      {
        return arg0->x6 & 0xFFF;
      }
      return 0x400;
    }
    return (t + D_800F958C) & 0xFFF;
  }
  else
  {
    u16 v;
    D_801029C8.xA = 0;
    v = arg0->x80 & 0xFFF;
 do { D_801029C8.xC = v | 0x8000; return v; } while (0);
  }
}
