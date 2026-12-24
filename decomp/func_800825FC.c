/* keeper_penalty_dive - Makes the goalkeeper dive at a penalty: to the side he chose or in the middle, saving it if the ball comes there and diving for nothing if he guessed wrong. */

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
  u8 pad08[0x18 - 0x08];
  s32 x;
  s32 y;
  u8 pad20[0x80 - 0x20];
  s16 unk80;
  s16 unk82;
  u8 pad84[0x100 - 0x84];
} Obj;
typedef struct TrailPoint
{
  s32 x;
  s32 y;
  s32 z;
  s32 w;
} TrailPoint;
typedef struct 
{
  s32 vx;
  s32 vy;
  s32 vz;
} Vec3;
typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
} Entry12;
extern u16 D_800FB596;
s16 pad_direction_world(s32);
void task_sleep();
int keeper_save_move_pick();
void keeper_save_run();
int fixed_mul();
int rsin();
int rcos_v3();
extern Obj D_800F7D28[24];
extern u8 D_800F0EE5;
extern u16 D_800F77BC[];
extern TrailPoint D_800F7918[48];
extern Entry12 D_800D3188[];
void keeper_penalty_dive(Obj *arg0, u8 arg1, u8 arg2, s8 arg3)
{
  Vec3 *v;
  Vec3 pos;
  u8 k;
  s32 idx;
  u16 pad;
  s16 a;
  s32 dir;
  s32 i;
  u8 r;
  s32 d;
  D_800FB596 = arg2;
  pad = arg0->flags & 3;
  v = &pos;
  while (D_800F0EE5 < 0x17)
  {
    if ((arg3 == 0) && (D_800F77BC[pad] & 0xF000))
    {
      arg0->unk80 = pad_direction_world(pad);
    }
    task_sleep(1);
  }

  a = ((arg0->unk80 + 0x100) >> 9) & 7;
  switch (a)
  {
    case 0:

    case 1:

    case 7:
      dir = 1;
      break;

    case 2:

    case 6:
      dir = 0;
      break;

    case 3:

    case 4:

    case 5:
      dir = 2;
      break;

  }

  for (i = 0; i < 60; i++)
  {
    r = keeper_save_move_pick(arg0, arg1, &k, &idx, 0x1199, 0x1199);
    if (r < 0x63)
    {
      if (dir != D_800F7D28[arg2].unk82)
      {
        break;
      }
      if (r < 0xF)
      {
        break;
      }
    }
    task_sleep(1);
  }

  pos.vx = D_800F7918[idx].x;
  pos.vy = D_800F7918[idx].y;
  pos.vz = D_800F7918[idx].z;
  switch (dir)
  {
    case 0:
      if (r >= 5)
    {
      k = 2;
    }
      break;

    case 1:
      if (((u8) (r - 5)) >= 10)
    {
      k = 2;
    }
      if (pos.vy > 0)
    {
      k = 2;
    }
      break;

    case 2:
      if (((u8) (r - 5)) >= 10)
    {
      k = 2;
    }
      if (pos.vy < 0)
    {
      k = 2;
    }
      break;

  }

  if (k == 2)
  {
    switch (dir)
    {
      case 0:
        r = 4;
        a = 0;
        break;

      case 1:
        r = 0xB;
        if (arg0->x <= 0)
      {
        a = arg0->spin + 0x400;
      }
      else
      {
        a = arg0->spin - 0x400;
      }
        break;

      case 2:
        r = 0xB;
        if (arg0->x > 0)
      {
        a = arg0->spin + 0x400;
      }
      else
      {
        a = 0x400;
        a = arg0->spin - a;
      }
        break;

    }

    d = D_800D3188[r].b;
    pos.vx = arg0->x - fixed_mul(rsin(a), d);
    pos.vy = fixed_mul(rcos_v3(a), d);
    pos.vy = arg0->y - pos.vy;
  }
  keeper_save_run(arg0, arg1, r, k, idx, &pos, 0);
}
