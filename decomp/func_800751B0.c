/* read_be12 - Reads a 12-bit number stored high byte first in two bytes, used to read angles and values from camera and match-scene scripts. */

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
typedef union 
{
  struct 
  {
    u32 lo : 8;
    u32 hi : 8;
    u32 r : 16;
  } b;
  u32 w;
} U;
s32 func_800751B0(u8 *arg0)
{
  U u;
  if (arg0)
  {
    u.b.hi = arg0[0];
    u.b.lo = arg0[1];
  }
  else
  {
    u.b.hi = arg0[0];
    u.b.lo = arg0[1];
  }
  if (1)
  {
    return u.w & 0xFFF;
  }
}
