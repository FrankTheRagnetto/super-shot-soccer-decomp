/* goal_scene_info_setup - Prepares the panel with the goal's details for the celebration: takes the goal just recorded, picks the panel of the scoring team and places it below the screen, centred. */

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
typedef struct 
{
  u8 *p;
  s16 f4;
  s16 f6;
  u8 f8;
} G;
typedef struct 
{
  u8 pad[8];
  u16 w;
  u8 pad2[0x24 - 10];
} T;
extern G D_800FB648;
extern u8 D_8010C774;
extern u8 D_8010C768[];
extern T D_800D1398[];
void goal_scene_info_setup(void)
{
  T *new_var;
  if (D_8010C774 != 0)
  {
    D_800FB648.p = D_8010C768;
  }
  D_800FB648.f8 = *D_800FB648.p;
  new_var = (T *) (((u8 *) D_800D1398) + ((*D_800FB648.p) * 0x24));
  D_800FB648.f6 = 0x8C;
  D_800FB648.f4 = -(new_var->w >> 1);
}
