/* run_to_target_until_class_changes - Keeps a computer-moved player going toward his target spot, correcting his direction every frame, until he gets there, his situation changes or he is given a new action. (name and description are a best reading, not yet confirmed) */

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
  s16 heading;
  s16 spin;
  s16 unk08;
  s16 unk0A;
  s16 unk0C;
  u8 pad0E[0x7E - 0x0E];
  s16 unk7E;
  u8 pad80[0x100 - 0x80];
} Obj;
int task_sleep();
int angle_diff();
int angle_sub_signed();
int obj_dist2_to_target();
int angle_from_anchor();
int move_situation_class();
void run_to_target_until_class_changes(Obj *o, u8 arg1, u8 arg2, u16 arg3, s16 arg4, s16 arg5)
{
  u16 i;
  u16 a;
  u16 b;
  s16 t;
  s16 v;
  u32 base;
  u32 d;
  if (o->unk7E < 0xE3)
  {
    o->unk7E = 0xE3;
  }
  task_sleep(1);
  t = angle_diff(o->unk0A, arg4);
  a = 1;
  if (o->unk7E > 0)
  {
    a = (t / o->unk7E) >> 1;
  }
  if (a == 0)
  {
    a = 1;
  }
  b = a;
  if (angle_sub_signed(o->unk0A, arg4) > 0)
  {
    v = arg5;
  }
  else
  {
    v = -arg5;
  }
  if (((s16) angle_diff(o->unk0C, v)) >= 0xE4)
  {
    t = v / a;
    angle_sub_signed(o->unk0C, v);
  }
  else
  {
    o->unk0C = 0;
  }
  base = obj_dist2_to_target(o);
  for (i = 0; i < arg2; i++)
  {
    {
      o->spin = angle_from_anchor(o);
      if (a != 0)
      {
        a--;
      }
      else
        if (b != 0)
      {
        b--;
      }
      o->heading = o->unk0A;
      task_sleep(1);
      d = obj_dist2_to_target(o);
      if (((d < 0x4840) || (d < base)) || (o->unk02 != o->action))
      {
        return;
      }
    }
  }

  while (1)
  {
    o->spin = angle_from_anchor(o);
    d = obj_dist2_to_target(o);
    if (((base < d) || (move_situation_class(o, arg1, d, arg4) != arg3)) || (o->unk02 != o->action))
    {
      return;
    }
    if (a != 0)
    {
      if (o)
      {
        a--;
      }
      else
      {
        a--;
      }
    }
    else
      if (b != 0)
    {
      b--;
    }
    o->heading = o->unk0A;
    task_sleep(1);
  }

}
