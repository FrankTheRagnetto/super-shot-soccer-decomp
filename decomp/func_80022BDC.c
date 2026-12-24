/* restart_throw_in - Runs a throw-in: stops play, cancels special shots, puts the ball on the sideline where it went out, picks the thrower and gives him control, shows the throw-in caption and camera, then lets play restart when the ball is thrown. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800FBE5C;
extern s16 D_800FB536;
extern u8 D_800E9620;
extern u8 D_800F7C70;
extern s16 D_800FB58C;
extern u8 D_800ECDF8;
extern u8 D_800F7CD6;
extern u8 D_800F0F42;
extern u8 D_800F77AC;
extern u8 D_800F0EE5;
extern u16 D_800FB588;
extern s32 D_800F9444;
void func_800237AC();
void func_80023EA8();
void func_80024814();
void func_80044F18();
void func_80024B1C();
void func_80023ED4();
void func_80026B18();
void func_800740FC();
void func_80074224();
void func_80025608();
void func_80022AA8();
void func_80073B94();
void func_80073BF4();
void func_80073F70();
void func_80076CD8();
void func_8004ED80();
void func_8008BCCC();
void func_80088870();
void func_800149AC();
void func_8001D744();
void GsSetLsMatrix_v2();
void func_80074010();
void func_8002380C();
void func_800721C4();
int func_80023ADC();
void func_8007219C();
void func_8007436C();
char func_80076C5C();
void func_80022BDC(u8 arg0, u16 arg1)
{
  func_800237AC(0);
  func_80023EA8(0xFE400000);
  D_800FBE5C = 7;
  func_80024814(0);
  func_80044F18(0);
  func_80024B1C(1);
  D_800FB536 = 1;
  D_800E9620 = arg0;
  D_800F7C70 = arg0;
  func_80026B18();
  func_80023ED4();
  func_800740FC(1);
  func_80074224(1);
  func_80025608(arg1);
  func_80022AA8();
  D_800F0F42 = 0x17;
  D_800F0EE5 = D_800F77AC;
  D_800FB588 = D_800F77AC;
  if (arg1 < 11)
  {
    func_80073B94(D_800F77AC, 9);
  }
  else
  {
    func_80073BF4(D_800F77AC, 9);
  }
  func_80073F70(D_800F77AC);
  if (D_800F9444 < 0)
  {
    func_80076CD8(0x23);
  }
  else
  {
    func_80076CD8(0x24);
  }
  func_800149AC(2);
  func_8004ED80();
  func_8008BCCC();
  func_80088870(1, arg0);
  func_800149AC(2);
  func_8001D744();
  GsSetLsMatrix_v2(4);
  func_80074010();
  func_8002380C(1);
  if (arg1 < 11)
  {
    func_800721C4();
    D_800FB58C = func_80023ADC(5, 7, 8);
    func_8007219C();
  }
  else
  {
    func_8007219C();
    D_800FB58C = func_80023ADC(0x25, 0x27, 0x28);
    func_800721C4();
  }
  func_8007436C();
  D_800ECDF8 = 1;
  D_800F7CD6 = 1;
  func_80076C5C();
  D_800FBE5C = 12;
}
