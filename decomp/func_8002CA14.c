/* replay_short_play - Shows one short action replay (a foul, an offside and similar moments) from a given camera, starting one to two seconds back, and lets the player skip it. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800F0E88;
extern u8 D_800F0E80;
extern u16 D_800FBE58;
extern u16 D_800FBE50;
extern u16 D_800FBE52;
extern u16 D_800FC1DA;
void func_8002CB98();
char func_8008BC34();
void func_8002C978();
void func_80096710();
void func_8002D0D0();
void func_80076CD8();
void func_800149AC();
int func_80026490();
void func_80096930();
void func_8008BC3C();
void func_8002CC28();
void func_8002CA14(u8 arg0, u8 arg1)
{
  u8 t;
  func_8002CB98(1);
  func_8008BC34();
  switch (arg1)
  {
    case 0:

    case 1:

    case 2:
      func_8002C978(0x5A);
      break;

    case 3:
      t = D_800F0E88 - D_800F0E80;
      if (t < 0x3C)
    {
      t = 0x3C;
    }
      func_8002C978((u8) (t + 0xF));
      break;

    case 4:
      func_8002C978(0x3C);
      break;

  }

  do
  {
    D_800FBE50 = D_800FBE58 << 8;
    func_80096710(8);
    func_8002D0D0(D_800FBE50 << 16);
    func_80076CD8(arg0);
    func_800149AC(4);
    while (func_80026490(0) != 1)
    {
      func_8002D0D0(D_800FBE50 << 16);
      D_800FBE50 += D_800FC1DA;
      if (((u8 *) (&D_800FBE50))[1] >= 0x78)
      {
        ((u8 *) (&D_800FBE50))[1] = 0;
      }
      if (((u8 *) (&D_800FBE50))[1] == D_800FBE52)
      {
        break;
      }
      func_800149AC(1);
    }

  }
  while (0);
  func_80096930(4);
  func_8008BC3C();
  func_8002CC28();
}
