/* player_attack_dir - Tells which way a player's team is attacking (flips when the teams change ends). */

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
extern u8 D_800F0FA7;
u8 player_attack_dir(short arg0)
{
  if (((u32) (arg0 & 0xFFFF)) >= 0xBU)
  {
    return D_800F0FA7 ^ 1;
  }
  if (D_800F0FA7)
  {
    return D_800F0FA7;
  }
  else
  {
    return D_800F0FA7;
  }
}
