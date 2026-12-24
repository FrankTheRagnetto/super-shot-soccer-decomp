/* special_shockwave - Special kind 27 (without the ball): a shockwave that for 1.5 seconds makes every outfield player standing near the user stumble (whoever has the ball loses it), ending early once the ball changes hands. (name and description are a best reading, not yet confirmed) */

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
extern u8 D_800F0F42;
extern s32 func_8004AD18;
extern s32 func_8004AE88;
void func_800145E4();
int func_800149AC();
int func_8002E9C0();
int func_80045ADC();
void func_8004ADD4(s32 arg0, s32 arg1)
{
  s32 var_a1;
  s32 var_s0;
  u32 temp_s1;
  u8 temp_s2;
  temp_s1 = arg1 & 0xFF;
  func_8002E9C0(&func_8004AD18, arg0, temp_s1);
  var_a1 = 0xF;
  if (temp_s1 < 0xBU)
  {
    var_a1 = 0xE;
  }
  func_800145E4(&func_8004AE88, var_a1, arg0, temp_s1);
  temp_s2 = D_800F0F42;
  var_s0 = 0;
  loop_3:
  func_800149AC(1);

  var_s0 += 1;
  if (var_s0 < 0x5A)
  {
    if (temp_s2 == D_800F0F42)
    {
      goto loop_3;
    }
  }
  func_80045ADC(temp_s1);
}
