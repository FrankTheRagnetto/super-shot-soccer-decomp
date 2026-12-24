/* special_pass_12_ball_aim - For the special pass of kind 18 (Brazil, Japan, Yugoslavia), picks the spot ahead of the receiving team-mate in the direction his team attacks, clamps it inside the pitch, and sets the ball's direction, speed and arrival time so it flies fast and flat to meet him. */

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
  u8 pad38[0x6C - 0x38];
  u16 unk6C;
  u16 unk6E;
  u8 pad70[0x8C - 0x70];
  s32 unk8C;
  s32 unk90;
  s32 unk94;
  u8 pad98[0xB8 - 0x98];
  s32 unkB8;
  u8 padBC[0x100 - 0xBC];
} Obj;
extern Obj D_800F7D28[24];
int func_8004B5D0();
int func_8004B634();
int func_80026070();
int func_8007D194();
int func_8007D260();
int func_80075D9C();
int func_80075D48();
int rsin();
int rcos_v3();
int func_8004B600();
int SquareRoot0_v3();
int func_8004CB38();
int func_8007DD14();
void func_8007DB04(u8 arg0, s32 arg1)
{
  s32 a;
  s32 x;
  s32 y;
  s32 h;
  s32 r;
  s32 c;
  x = D_800F7D28[arg0].x;
  y = D_800F7D28[arg0].y;
  h = func_8004B5D0(&D_800F7D28[23], x, y);
  a = 0xC00;
  r = func_8004B634(&D_800F7D28[23], x, y);
  if (func_80026070(arg0) == 0)
  {
    a = 0x400;
  }
  r = func_8007D260(func_8007D194(r, h, a, 1), arg1, 1);
  c = arg1;
  if (c < 0x1E000)
  {
    c = 0x1E000;
  }
  if (c > 0x2C000)
  {
    c = 0x2C000;
  }
  D_800F7D28[23].unk6C = func_80075D9C(r, c);
  x -= func_80075D48(rsin(a), r);
  y -= func_80075D48(rcos_v3(a), r);
  if (x > 0x1955557)
  {
    x = 0x1955557;
  }
  else
    if (x < (-0x1955557))
  {
    x = -0x1955557;
  }
  D_800F7D28[23].unk8C = x;
  D_800F7D28[23].unk90 = y;
  D_800F7D28[23].unk94 = 0;
  D_800F7D28[23].heading = func_8004B5D0(&D_800F7D28[23], x, y);
  r = func_8004B600(&D_800F7D28[23], x, y);
  D_800F7D28[23].unkB8 = r;
  r = SquareRoot0_v3(r) << 12;
  D_800F7D28[23].unk6C += ((s16) func_8004CB38(D_800F7D28[arg0].heading, a)) >> 7;
  func_8007DD14(r);
}
