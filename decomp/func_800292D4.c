/* attack_dir_of_side_in_play - Tells which way the team that has the restart / play is attacking. */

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
extern u8 D_800F7C70;
s32 attack_dir_of_side_in_play(void)
{
  u8 new_var;
  if (D_800F7C70 != 0)
  {
    new_var = D_800F0FA7;
    return 0 == new_var;
    new_var = 0;
 do { } while (new_var);
  }
  return D_800F0FA7 != 0;
}
