/* tackler_fall_after_miss - When a defender fails a shoulder challenge, he is the one who falls: he tumbles, slides to a stop and gets up. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
void player_anim_start(void *, u8, u16, u16, s16, u8);
u8 anim_frames_left(void *);
void player_stop_stand(void *, u8);
void anim_wait_end(void *);
u8 rand_byte(void);
void player_anim_start_turned();
void player_anim_start_add_turn();
void task_sleep();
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
} Obj;
void tackler_fall_after_miss(Obj *o, u8 id, s16 dir)
{
  s32 a2;
  s32 big;
  u8 kind;
  u8 n;
  u16 i;
  o->flags |= 0x2000;
  kind = rand_byte() >= 0xCD;
  a2 = 0x102;
  if (!kind)
  {
    a2 = 0x104;
  }
  player_anim_start_turned(o, id, a2, 0x100, 0x38, 0);
  big = 0x14000;
  if (big < o->unk30)
  {
    o->unk30 = big;
  }
  o->dir = dir;
  o->unk34 = 0x5000;
  o->unk2C = big;
  task_sleep(1);
  n = anim_frames_left(o) >> 1;
  if (n < 4)
  {
    n = 4;
  }
  for (i = 0; i < ((u16) n); i++)
  {
    o->rotY = o->unkA;
    task_sleep(1);
  }

  o->unk34 = -(o->unk30 / n);
  while (!(o->unk70 & 0x80))
  {
    o->rotY = o->unkA;
    task_sleep(1);
  }

  if (!kind)
  {
    player_stop_stand(o, id);
  }
  else
  {
    o->unk34 = 0;
    o->unk30 = 0;
    player_anim_start(o, id, 0x116, 0x100, 0x38, 0);
    anim_wait_end(o);
    player_anim_start_add_turn(o, id, 0, 0x100, 0xE3, 0);
  }
  o->flags &= 0xDFFF;
}
