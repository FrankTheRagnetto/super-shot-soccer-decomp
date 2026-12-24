/* period_end_whistle - Blows the referee's whistle that ends a period (two blasts at half time, three at the end of the match) and stops all the match jobs and special shots. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
void func_80021070(s8 arg0)
{
  int new_var;
  int new_var2;
  func_8008DFF0(1);
  new_var2 = arg0;
  func_800149AC(0x1E);
  if (new_var2 == 1)
  {
    func_8008DFF0(1);
    func_800149AC(0x1E);
  }
  func_8008DFF0(2);
  func_800149AC(0xF);
  func_80096930(4);
  func_800147A8(3);
  new_var = 0xD;
  func_800147A8(4);
  func_800147A8(0xC);
  func_800147A8(new_var);
  func_800147A8(9);
  new_var2 = 1;
  func_80044F18(new_var2);
  func_8002E844();
}
