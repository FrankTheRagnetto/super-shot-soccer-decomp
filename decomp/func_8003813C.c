/* player_run_route_loop - Behaviour 16 and 17: an off-ball player keeps running through his four planned points one after the other (measured from the ball in behaviour 16, fixed spots on the pitch in 17), until he is told to do something else. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad0[2];
  u8 unk2;
  u8 pad3[3];
  s16 unk6;
  u8 pad8[2];
  s16 unkA;
  u8 padC[0x2C - 0xC];
  s32 unk2C;
  u8 pad30[4];
  s32 unk34;
  u8 pad38[0x50 - 0x38];
  s32 unk50;
  s32 unk54;
  u8 pad58[0x6E - 0x58];
  u16 unk6E;
} Obj;
extern s16 D_800F9560[];
int func_8002EA64();
void func_80038080();
void func_800380E8();
int func_8004B598();
void func_800149AC();
int func_80036AC0();
void func_80037850();
int func_80037BE0();
int func_8004CB38();
void func_80037A40();
int func_8004E038();
int func_8004CB70();
void func_8001C3B0();
void func_800383E0();
void func_8003813C(Obj *arg0, u8 arg1)
{
  int dir;
  int r;
  int anim;
  int v;
  u16 t;
  int new_var;
  int n;
  s32 sp18[2];
  n = 0;
  while (func_8002EA64(arg0) == 0)
  {
    if (arg0->unk2 == 0x10)
    {
      func_80038080(arg0, arg1, n);
    }
    else
    {
      func_800380E8(arg0, arg1, n);
    }
    dir = func_8004B598(arg0);
    func_800149AC(1);
    r = func_80036AC0(arg0, arg1, 0x1234322, dir);
    if (r == 0x40)
    {
      arg0->unk2C = arg0->unk54;
      arg0->unk34 = arg0->unk50;
      t = arg0->unk6E & 0xFFFE;
      if ((t == 0x14) || (t == 0))
      {
        func_80037850(arg0, arg1, dir);
        if (func_80037BE0(arg0, arg1, 4, 0x40, dir, 0x38) == (-1))
        {
          return;
        }
        v = 0x2A;
        if (!(anim & 1))
        {
          v = 0x12;
        }
      }
      else
      {
        if (((u32) func_8004CB38(arg0->unkA, dir)) > 0x600)
        {
          func_80037A40(arg0, arg1, dir);
        }
        v = func_8004E038(arg0, 0);
      }
      anim = 0x38;
    }
    else
    {
      new_var = func_8004CB70(dir, D_800F9560[arg1]) < 0;
      anim = 0x3B;
      if (new_var)
      {
        anim = 0x3A;
      }
      arg0->unk2C = arg0->unk54;
      arg0->unk34 = arg0->unk50;
      t = arg0->unk6E & 0xFFFE;
      if ((t == 0x14) || (t == 0))
      {
        func_80037850(arg0, arg1, dir);
        if (func_80037BE0(arg0, arg1, 4, r, dir, 0x38) == (-1))
        {
          return;
        }
        v = 0x2A;
        if (!(anim & 1))
        {
          v = 0x12;
        }
      }
      else
      {
        if (((u32) func_8004CB38(arg0->unkA, dir)) > 0x600)
        {
          func_80037A40(arg0, arg1, dir);
        }
        v = func_8004E038(arg0, 0);
      }
    }
    arg0->unk6 = dir;
    func_8001C3B0(arg0, arg1, anim, 0x1C5, 0xE3, v);
    func_800383E0(arg0, arg1, 8, r, dir, 0x200);
    n = (n + 1) & 3;
  }

}
