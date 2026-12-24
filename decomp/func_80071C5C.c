/* fx_anim_record_get - Finds one 60-byte record of effect-sprite keyframes (a short header and up to six 8-byte frames) used by special-shot effect pictures. (name and description are a best reading, not yet confirmed) */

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
s32 D_80010F90();
void *fx_anim_record_get(int arg0)
{
  s32 (*new_var)();
  new_var = ((arg0 & 0xFFFF) * 0x3C) + D_80010F90;
  return new_var;
}
