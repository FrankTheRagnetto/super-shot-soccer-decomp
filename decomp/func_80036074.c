/* player_fall_tackled_task - Plays the fall of a player brought down by a tackle: he tumbles in the direction he was hit, slides to a stop, gets up and goes back to normal play. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
void player_anim_start(void *, u8, u16, u16, s16, u8);
u8 anim_frames_left(void *);
void player_task_restart(u8);
s16 angle_between_objects(void *, u8);
void player_stop_stand(void *, u8);
s16 angle_sub_signed(s16, s16);
void anim_wait_end(void *);
void player_anim_start_turned();
void player_anim_start_add_turn();
void task_sleep();
extern s8 D_800E9612;
extern s8 D_800E9613;
typedef struct Obj
{
  u16 flags;
  u16 pad02;
  s16 rotY;
  s16 dir;
  u16 pad08;
  s16 unkA;
  u8 pad0C[0x2C - 0x0C];
  s32 unk2C;
  s32 unk30;
  s32 unk34;
  u8 pad38[0x70 - 0x38];
  u8 unk70;
  u8 pad71[0x82 - 0x71];
  s16 unk82;
  u8 pad84[0xBF - 0x84];
  u8 unkBF;
  u8 padC0[2];
  u8 unkC2;
} Obj;
void player_fall_tackled_task(Obj *o, u8 id)
{
  s32 a2;
  s32 a3;
  s32 a4;
  u8 neg;
  s32 sgn;
  s32 big;
  u8 kind;
  u8 n;
  u16 i;
  kind = o->unkC2;
  sgn = angle_sub_signed(o->unk82, angle_between_objects(o, o->unkBF)) < 0;
  switch (kind)
  {
    case 0:
      a2 = 0x104;
      goto common;

    case 1:
      a2 = 0x102;
      common:
    a4 = 0x38;

      if (0x14000 < o->unk30)
    {
      o->unk30 = 0x14000;
    }
      a3 = 0x100;
      o->unk34 = 0x5000;
      o->unk2C = 0x14000;
      o->dir = o->unk82;
      break;

    case 2:
      a2 = 0xAC;
      big = 0x14000;
      a4 = 0x71;
      a3 = 0x100;
      o->unk30 = big;
      o->unk34 = 0x5000;
      o->unk2C = big;
      o->dir = o->unk82;
      o->rotY = o->unk82 + 0x800;
      break;

  }

  player_anim_start_turned(o, id, a2, a3, a4, (u8) sgn);
  if (id < 11)
  {
    D_800E9612 = 4;
  }
  else
  {
    D_800E9613 = 4;
  }
  task_sleep(1);
  n = anim_frames_left(o) >> 1;
  if (n < 4)
  {
    n = 4;
  }
  for (i = 0; i < ((u16) n); i++)
  {
    if (kind != 2)
    {
      o->rotY = o->unkA;
    }
    task_sleep(1);
  }

  o->unk34 = -(o->unk30 / n);
  while (!(o->unk70 & 0x80))
  {
    if (kind != 2)
    {
      o->rotY = o->unkA;
    }
    task_sleep(1);
  }

  switch (kind)
  {
    case 0:
      player_stop_stand(o, id);
      break;

    case 1:
      o->unk34 = 0;
      o->unk30 = 0;
      player_anim_start(o, id, 0x116, 0x100, 0x38, (u8) sgn);
      anim_wait_end(o);
      player_anim_start_add_turn(o, id, 0, 0x100, 0xE3, 0);
      break;

    case 2:
      player_stop_stand(o, id);
      task_sleep(0x14);
      break;

  }

  o->flags &= 0xDFFF;
  player_task_restart(id);
}
