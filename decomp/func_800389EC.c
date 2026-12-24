/* take_ball_passing_by - While a player waits for a pass or a loose ball, if the ball is low, close and about to roll past him, he takes it at once and taps it ahead the way he faces; tells the caller if he did. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  u8 pad_0[0x10];
  s32 f10;
  s32 f14;
  s32 f18;
  s32 f1C;
  s32 f20;
  u8 pad_24[0x100 - 0x24];
} Obj;
extern u32 D_800E9780[];
extern Obj D_800F7D28[];
extern Obj D_800F7918;
s32 angle_from_point(u16 *, s32, s32);
s32 angle_diff(s32, s32);
volatile unsigned short player_gain_ball(u16 *, s32, u8);
void dribble_push_ball_ahead(u16 *, u8, s16, s32, s32, s32);
s32 take_ball_passing_by(u16 *arg0, u8 arg1)
{
  s32 a;
  u16 **new_var;
  new_var = &arg0;
  if (0x67C9 > D_800E9780[arg1])
  {
    if (D_800F7D28[23].f20 > 0x44443)
    {
      return 0;
    }
    a = angle_from_point(*new_var, D_800F7D28[23].f18, D_800F7D28[23].f1C);
    if (((s16) angle_diff(a, angle_from_point(*new_var, D_800F7918.f10, D_800F7918.f14))) > 0x400)
    {
      player_gain_ball(*new_var, 5, arg1);
      dribble_push_ball_ahead(*new_var, arg1, *((s16 *) (((u8 *) (*new_var)) + 0xA)), 4, 0x1CCC, 0x1B4E8);
      return 1;
    }
  }
  return 0;
}
