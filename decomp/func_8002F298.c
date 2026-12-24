/* player_charged_kick_task - Plays the long charged kick (a cross into the area when far up the pitch): the player steps onto the ball, strikes it with the power built up by the button, then returns to normal play. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad0[6];
  s16 unk6;
  u8 pad8[2];
  s16 unkA;
  u8 padC[0x24 - 0xC];
  s32 unk24;
  s32 unk28;
  u8 pad2C[4];
  s32 unk30;
  s32 unk34;
  u8 pad38[0xC1 - 0x38];
  u8 unkC1;
} Obj;
typedef struct Kick
{
  s32 unk0;
  s16 unk4;
  u8 unk6;
  u8 unk7;
  u16 unk8;
  u16 unkA;
} Kick;
extern Kick D_800D29F8[];
extern s16 D_800F9560[];
int func_8002FC84();
int func_8002E960();
int func_8007BA2C();
int func_8002FB58();
int func_8004CB38();
void func_8001C3F0();
void func_8003426C();
void func_800149AC();
u32 func_8001C7B4();
void func_8004BF44();
void func_8004DD58();
void func_8001C598();
void func_8002F298(Obj *arg0, u8 arg1)
{
  int dir;
  int r;
  Kick *k;
  u16 anim;
  int new_var;
  s16 off;
  u8 cnt;
  s32 w;
  u16 ang;
  u16 i;
  if (func_8002FC84(arg0, arg1, 0x2341) == (-1))
  {
    func_8002E960(arg1);
    return;
  }
  dir = func_8007BA2C(arg0, arg1);
  r = func_8002FB58(arg0, arg1, dir);
  k = &D_800D29F8[r & 0xF];
  anim = k->unk8;
  off = k->unk4;
  cnt = k->unk6;
  w = k->unk0;
  if (r & 0x80)
  {
    anim++;
    off = -off;
    new_var = (dir + k->unkA) & 0xFFF;
    ang = new_var;
  }
  else
  {
    ang = (dir - k->unkA) & 0xFFF;
  }
  func_8001C3F0(arg0, arg1, anim, 0x100, ((s16) func_8004CB38(ang, arg0->unkA)) / cnt, 0);
  func_8003426C(arg0, arg1, cnt, dir, (s16) (ang + off), w, 0);
  arg0->unk28 = 0x1000;
  arg0->unk6 = ang;
  arg0->unkC1 = cnt;
  arg0->unk24 = 0;
  for (i = 0; i < cnt; i++)
  {
    func_800149AC(1);
    arg0->unkC1--;
  }

  arg0->unk34 = (-arg0->unk30) / ((u8) ((func_8001C7B4(anim) >> 2) + 1));
  func_8004BF44(arg0, arg1, dir, 0);
  func_8004DD58(arg0);
  arg0->unk6 = D_800F9560[arg1];
  func_8001C598(arg0, arg1, 0, 0x100, 0xE3, 0);
  func_800149AC(4);
  func_8002E960(arg1);
}
