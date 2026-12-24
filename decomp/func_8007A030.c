/* ball_relaunch - Changes the flying ball's direction, speed, slowdown, lift and gravity without restarting its movement job (used for bounces and deflections). */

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
extern u16 D_800F7D28;
extern s32 D_801029C8;
void ball_relaunch(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  char *new_var;
  new_var = (char *) (&D_800F7D28);
  *((s16 *) (new_var + 0x1704)) = arg0;
  *((s32 *) (((char *) (&D_800F7D28)) + 0x1730)) = arg1;
  *((s32 *) (((char *) (&D_800F7D28)) + 0x1734)) = arg2;
  *((s32 *) (((char *) (&D_800F7D28)) + 0x1724)) = arg3;
  *((s16 *) (((char *) (&D_800F7D28)) + 0x1706)) = 0;
  *((s32 *) (((char *) (&D_800F7D28)) + 0x1728)) = arg4;
  ball_landing_point_set();
  ball_path_refresh();
  *((s32 *) (((char *) (&D_801029C8)) + 0)) = 0;
  *((s32 *) (((char *) (&D_801029C8)) + 4)) = 0;
}
