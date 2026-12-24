/* special22_charge_tackle - Special kind 22, the charging tackle (without the ball): the player rushes at great speed at the ball carrier for up to 12 frames, following him, until he hits someone, then slows to a stop. */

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
  u8 pad0E[0x18 - 0x0E];
  s32 x;
  s32 y;
  s32 z;
  s32 vz;
  s32 gravity;
  s32 unk2C;
  s32 speed;
  s32 accel;
  u8 pad38[0x74 - 0x38];
  u16 unk74;
  u8 pad76[0x100 - 0x76];
} Obj;
extern u8 D_800E9612[];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern s16 D_800F9560[];
u32 func_8004CB70();
void func_8001C3F0();
u16 func_8004F280();
int func_800149AC();
int func_8004AB98();
u32 func_8001C828();
int func_8004DD58();
int func_8001C598();
int func_80045ADC();
int func_8002E960();
void func_8004A978(Obj *arg0, u8 arg1)
{
  s32 spd;
  s32 i;
  u32 n;
  u8 t;
  u16 v;
  u16 w;
  u16 r;
  i = 0;
  func_8001C3F0(arg0, arg1, 0xE6, 0x40, 0xE3, func_8004CB70(arg0->unk0A, D_800F9560[arg1]) >> 31);
  spd = 0x50000;
  v = func_8004F280(arg0, D_800F0F42, 0x50000, 0, spd, 0x369D0, 0xF);
  arg0->heading = v;
  arg0->spin = v;
  arg0->speed = spd;
  arg0->unk2C = spd;
  arg0->accel = 0;
  t = D_800F0EE5;
  for (i = 0; i < 12; i++)
  {
    w = D_800F9560[arg1];
    arg0->heading = w;
    arg0->spin = w;
    r = func_8004F280(arg0, D_800F0F42, 0x50000, 0, spd, 0x369D0, 0xF);
    arg0->heading = r;
    arg0->spin = r;
    func_800149AC(1);
    if (func_8004AB98(arg0, arg1, t) == 1)
    {
      if (arg1 < 11)
      {
        D_800E9612[0] = 8;
      }
      else
      {
        D_800E9612[1] = 8;
      }
      break;
    }
  }

  arg0->unk74 = 0x100;
  n = func_8001C828(arg0);
  if (n < 2)
  {
    n = 2;
  }
  arg0->accel = -(arg0->speed / ((s32) n));
  func_8004DD58(arg0);
  arg0->accel = 0;
  arg0->speed = 0;
  func_8001C598(arg0, arg1, 0, 0x100, 0xE3, 0);
  func_80045ADC(arg1);
  func_8002E960(arg1);
}
