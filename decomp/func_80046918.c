/* special_palette_backup - Saves the two normal colour palettes that special-shot scenes swap, so they can be put back afterwards. (name and description are a best reading, not yet confirmed) */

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
extern volatile unsigned char D_800D16A4;
extern s32 D_800FC2A0;
extern s32 D_800FC320;
extern s32 D_800FC370;
void special_palette_backup(void)
{
  D_800FC370 = 0;
  StoreImage(&D_800D16A4, &D_800FC2A0);
  StoreImage((&D_800D16A4) + 8, &D_800FC320);
}
