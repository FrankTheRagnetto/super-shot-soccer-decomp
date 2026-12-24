/* player_rating_a - Gives the first of six ability ratings on the player data screen: 0 for goalkeepers, byte 7 for defenders, and the better of byte 7 and shooting power for midfielders and forwards. (name and description are a best reading, not yet confirmed) */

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
int func_800795C0();
int func_80079650();
u8 func_80079678(s32 arg0, s32 arg1)
{
  s32 temp_s0;
  s32 temp_s1;
  s32 temp_v0_2;
  u8 var_s2;
  u8 var_v0;
  void *temp_v0;
  temp_s1 = arg0 & 0xFF;
  temp_s0 = arg1 & 0xFF;
  temp_v0 = func_800795C0(temp_s1, temp_s0);
  var_s2 = *((u8 *) (((char *) temp_v0) + 7));
  temp_v0_2 = func_80079650(temp_s1, temp_s0);
  if (temp_v0_2 == 0)
  {
    var_s2 = 0;
    goto block_7;
  }
  if ((temp_v0_2 >= 0) && (temp_v0_2 < (temp_s1 = 4)))
  {
    var_v0 = var_s2;
    if (temp_v0_2 >= 2)
    {
      var_v0 = var_s2;
      if (var_s2 < ((u8) (*((u8 *) (((char *) temp_v0) + 0xB)))))
      {
        var_s2 = *((u8 *) (((char *) temp_v0) + 0xB));
        goto block_7;
      }
    }
  }
  else
  {
    block_7:
    var_v0 = var_s2;

  }
  return var_v0;
}
