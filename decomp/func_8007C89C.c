/* ball_knock_away - Makes the ball bounce off a player who blocks or parries it, at a set speed with a little lift (much harder when his team's special 0x15 is on). */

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
  u8 pad[0x1704];
  s16 unk1704;
  u8 pad2[0x22];
  s32 unk1728;
  u8 pad3[4];
  s32 unk1730;
} W;
extern W D_800F7D28;
extern s16 D_800DCDC8;
extern s32 D_800DCDCC;
extern void D_80079C8C();
void sfx_play(s32);
void ball_kick_reset(void);
void ball_set_launch_angle(s16, s32);
void ball_path_refresh(void);
void task_start(void *, s32);
void ball_knock_away(s16 arg0, s32 arg1)
{
  s32 new_var;
  sfx_play(9);
  ball_kick_reset();
  D_800F7D28.unk1704 = arg0;
  D_800F7D28.unk1730 = arg1;
  new_var = D_800DCDCC;
  D_800F7D28.unk1728 = new_var;
  new_var = D_800DCDC8;
  ball_set_launch_angle(new_var, D_800DCDCC);
  ball_path_refresh();
  task_start(D_80079C8C, 0x27);
}
