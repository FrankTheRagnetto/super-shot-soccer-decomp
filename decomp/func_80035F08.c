/* player_knocked_over_hit - Knocks a player over after a hard hit (body collision, a goalkeeper bumping him, a hard ball); if he had the ball it goes loose, credited to the victim when the hitter was a goalkeeper. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u16 flags;
  u8 unk02;
  u8 action;
  u8 pad04[0x82 - 0x04];
  s16 unk82;
  u8 pad84[0xBD - 0x84];
  u8 unkBD;
  u8 padBE;
  u8 unkBF;
  u8 padC0;
  u8 padC1;
  u8 unkC2;
  u8 padC3[0x100 - 0xC3];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u8 D_800E9612;
extern u8 D_800E9613;
void special_shot_interrupt(u8);
void ball_touch_record(Obj *, u8, int, int);
void player_task_start(void *, Obj *, u8);
void control_switch_on_knockdown(u8);
void player_fall_knocked_over_task();
void player_knocked_over_hit(u8 who, u8 i, int arg2, int arg3, int arg4, int arg5)
{
  Obj *new_var;
  Obj *o;
  (&D_800F7D28[i])->unkBD = 10;
  (&D_800F7D28[i])->unkBF = who;
  (&D_800F7D28[i])->unk02 = 0x17;
  (&D_800F7D28[i])->unkC2 = arg3;
  (&D_800F7D28[i])->unk82 = arg2;
  (&D_800F7D28[i])->flags |= 0x2000;
  if (arg5 == 1)
  {
    special_shot_interrupt(i);
  }
  if (D_800F0F42 == i)
  {
    D_800F0F42 = 0x17;
    D_800F0EE5 = 0x17;
    D_800F7C71 = who;
    if ((who == 0) || (who == 11))
    {
      ball_touch_record(&D_800F7D28[i], i, 7, 3);
    }
    else
    {
      ball_touch_record(&D_800F7D28[who], who, 7, 3);
    }
  }
  else
    if (D_800F0EE5 == i)
  {
    D_800F0EE5 = (float) 0x17;
  }
  new_var = &D_800F7D28[i];
  player_task_start(player_fall_knocked_over_task, new_var, i);
  control_switch_on_knockdown(i);
  if (arg4 == 1)
  {
    if (who < 11)
    {
      D_800E9612 = 3;
    }
    else
    {
      D_800E9613 = 3;
    }
  }
}
