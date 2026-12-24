/* special31_keeper_catch - Special move kind 31 (keeper, Germany and Saudi Arabia): the moment the goalkeeper catches the ball he holds it in his hands with the catch animation, the special camera shot plays, and when the effect ends play goes on. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad0[0x20];
  s32 z;
  u8 pad24[0xD0 - 0x24];
  u8 unkD0;
  u8 kick;
  u8 padD2[0x100 - 0xD2];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F0FA7;
extern s16 D_801029BA;
char func_80058B30();
void func_80045C30();
void func_8002E9EC();
void func_8002EB78();
void func_8001C3F0();
void func_800149AC();
void func_80076C5C();
void func_80076D38();
void func_8004DD58();
s32 func_800147C0();
void func_80045ADC();
void func_8002E960();
void func_80049C68(Obj *arg0, s32 arg1_)
{
  u8 arg1;
  s32 var_s1;
  s32 temp_s2;
  s32 slot;
  arg1 = arg1_;
  func_80058B30(arg1);
  if (D_800F7D28[23].kick != 0x6A)
  {
    func_80045C30(D_800F7D28[23].unkD0);
  }
  D_800F0EE5 = arg1;
  D_800F0F42 = arg1;
  func_8002E9EC(8, arg1, 0);
  func_8002EB78(arg1, 0);
  func_8001C3F0(arg0, arg1, 0x54, 0x100, 0xE3, 0);
  arg0->z = 0;
  func_800149AC(3);
  temp_s2 = arg1 < 0xB;
  var_s1 = 0x84;
  if (temp_s2)
  {
    if (D_800F0FA7 != 0)
    {
      var_s1 = 0x85;
    }
  }
  else
    if (D_800F0FA7 == 0)
  {
    var_s1 = 0x85;
  }
  func_80076C5C();
  func_80076D38(var_s1, arg1);
  func_8004DD58(arg0);
  func_800149AC(8);
  D_801029BA = 0;
  slot = 0xB;
  if (temp_s2)
  {
    slot = 0xA;
  }
  while (func_800147C0(slot) != 0)
  {
    func_800149AC(1);
  }

  func_80045ADC(arg1);
  func_8002E960(arg1);
}
