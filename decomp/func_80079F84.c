/* ball_launch_start - Sends the ball off with a given direction, speed, slowdown, lift and gravity and starts the ball's movement job; used for knocks, stops, pushes and pop-aways. */

typedef int s32;
typedef short s16;
typedef struct 
{
  char pad[0x1704];
  s16 a;
  s16 b;
  char pad2[0x1C];
  s32 c;
  s32 d;
  s32 pad3;
  s32 e;
  s32 f;
} G;
extern G D_800F7D28;
extern s32 D_801029C8[];
void D_80079C8C();
void ball_kick_reset(void);
void ball_landing_point_set(void);
volatile unsigned int ball_path_refresh(void);
void task_start(void (*)(), s32);
void ball_launch_start(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
  G *g;
  if (1 == arg5)
  {
    ball_kick_reset();
  }
  g = &D_800F7D28;
  g->a = arg0;
  g->e = arg1;
  g->f = arg2;
  g->c = arg3;
  g->d = arg4;
  g->b = 0;
  ball_landing_point_set();
  ball_path_refresh();
  D_801029C8[0] = 0;
  D_801029C8[1] = 0;
  task_start(D_80079C8C, 0x27);
}
