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
int func_800149AC();
int func_8004CB38();
int func_8004CB70();
int func_8004B55C();
int func_8004B598();
int func_80036AC0();
void func_80037E28(Obj *o, u8 arg1, u8 arg2, u16 arg3, s16 arg4, s16 arg5)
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
  func_800149AC(1);
  t = func_8004CB38(o->unk0A, arg4);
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
  if (func_8004CB70(o->unk0A, arg4) > 0)
  {
    v = arg5;
  }
  else
  {
    v = -arg5;
  }
  if (((s16) func_8004CB38(o->unk0C, v)) >= 0xE4)
  {
    t = v / a;
    func_8004CB70(o->unk0C, v);
  }
  else
  {
    o->unk0C = 0;
  }
  base = func_8004B55C(o);
  for (i = 0; i < arg2; i++)
  {
    {
      o->spin = func_8004B598(o);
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
      func_800149AC(1);
      d = func_8004B55C(o);
      if (((d < 0x4840) || (d < base)) || (o->unk02 != o->action))
      {
        return;
      }
    }
  }

  while (1)
  {
    o->spin = func_8004B598(o);
    d = func_8004B55C(o);
    if (((base < d) || (func_80036AC0(o, arg1, d, arg4) != arg3)) || (o->unk02 != o->action))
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
    func_800149AC(1);
  }

}
