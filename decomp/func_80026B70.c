/* point_box_region - Tells where a point lies compared with a rectangle: 0 inside, or 1 to 8 for the eight areas around it (behind, in front, to the sides, corners). */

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
extern char D_800D10C4;
u16 point_box_region(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
  s32 var_a2;
  var_a2 = arg0 < arg2;
  if (arg0 < arg3)
  {
    var_a2 = (var_a2 | 2) & 0xFF;
  }
  if (arg1 < arg4)
  {
    var_a2 |= 4;
  }
  if (arg1 < arg5)
  {
    var_a2 |= 8;
  }
  return (u16) (*(var_a2 + (&D_800D10C4)));
}
