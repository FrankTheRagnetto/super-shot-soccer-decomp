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
void func_8007CA80(void);
void func_8007E218(void);
volatile unsigned int func_8002DB80(void);
void func_80014550(void (*)(), s32);
void func_80079F84(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
  G *g;
  if (1 == arg5)
  {
    func_8007CA80();
  }
  g = &D_800F7D28;
  g->a = arg0;
  g->e = arg1;
  g->f = arg2;
  g->c = arg3;
  g->d = arg4;
  g->b = 0;
  func_8007E218();
  func_8002DB80();
  D_801029C8[0] = 0;
  D_801029C8[1] = 0;
  func_80014550(D_80079C8C, 0x27);
}
