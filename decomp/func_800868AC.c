/* keeper_restart_role - Tells the goalkeeper logic who took the last restart: his own team (0), the other team (1), or nobody any more because the ball has since rebounded off the frame (2). (name and description are a best reading, not yet confirmed) */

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
extern u8 D_800E9620;
s32 keeper_restart_role(u8 arg0)
{
  if (D_800E9620 == 2)
  {
    return 2;
  }
  if (((u32) (arg0 & 0xFF)) < 0xBU)
  {
    if (arg0)
    {
      return D_800E9620 != 0;
    }
    else
    {
      return D_800E9620 != 0;
    }
  }
  return D_800E9620 != 1;
}
