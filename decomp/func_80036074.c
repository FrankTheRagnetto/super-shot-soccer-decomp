/* player_fall_tackled_task - Plays the fall of a player brought down by a tackle: he tumbles in the direction he was hit, slides to a stop, gets up and goes back to normal play. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
void func_8001C704(void *, u8, u16, u16, s16, u8);
u8 func_8001C828(void *);
void func_8002E960(u8);
s16 func_8004B708(void *, u8);
void func_8004B974(void *, u8);
s16 func_8004CB70(s16, s16);
void func_8004DD58(void *);
void func_8001C3F0();
void func_8001C598();
void func_800149AC();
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
void func_80036074(Obj *o, u8 id)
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
  sgn = func_8004CB70(o->unk82, func_8004B708(o, o->unkBF)) < 0;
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

  func_8001C3F0(o, id, a2, a3, a4, (u8) sgn);
  if (id < 11)
  {
    D_800E9612 = 4;
  }
  else
  {
    D_800E9613 = 4;
  }
  func_800149AC(1);
  n = func_8001C828(o) >> 1;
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
    func_800149AC(1);
  }

  o->unk34 = -(o->unk30 / n);
  while (!(o->unk70 & 0x80))
  {
    if (kind != 2)
    {
      o->rotY = o->unkA;
    }
    func_800149AC(1);
  }

  switch (kind)
  {
    case 0:
      func_8004B974(o, id);
      break;

    case 1:
      o->unk34 = 0;
      o->unk30 = 0;
      func_8001C704(o, id, 0x116, 0x100, 0x38, (u8) sgn);
      func_8004DD58(o);
      func_8001C598(o, id, 0, 0x100, 0xE3, 0);
      break;

    case 2:
      func_8004B974(o, id);
      func_800149AC(0x14);
      break;

  }

  o->flags &= 0xDFFF;
  func_8002E960(id);
}
