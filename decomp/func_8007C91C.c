/* ball_parry_launch - Sends the ball off in a given direction, strength (halved) and lift; used when the goalkeeper punches or fumbles a shot away. */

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
extern s32 D_80079C8C;
extern u16 D_800F7D28;
int task_start();
int ball_path_refresh();
int fixed_mul();
int ball_kick_reset();
int ball_set_launch_angle();
int sfx_play();
void ball_parry_launch(s32 arg0, s16 arg1, s16 arg2)
{
  int new_var;
  sfx_play(9);
  ball_kick_reset();
  new_var = 0x1730;
  *((s32 *) (((char *) (&D_800F7D28)) + new_var)) = fixed_mul(arg0, 0x800);
  *((s16 *) (((char *) (&D_800F7D28)) + 0x1704)) = arg2;
  *((s32 *) (((char *) (&D_800F7D28)) + 0x1728)) = 0x2000;
  ball_set_launch_angle(arg1);
  ball_path_refresh();
  task_start(&D_80079C8C, 0x27);
}
