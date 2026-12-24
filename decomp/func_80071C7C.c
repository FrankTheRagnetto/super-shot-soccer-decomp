/* sprite_anim_get - Finds the description of a small sprite animation (which pictures to show and for how long) by its number, for the special-shot effects. */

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
s32 D_80011134();
u8 *sprite_anim_get(unsigned int arg0)
{
  return ((arg0 & 0xFFFF) * 0x14) + D_80011134;
}
