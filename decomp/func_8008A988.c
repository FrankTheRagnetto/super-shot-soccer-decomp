/* goal_scene_init - When a match loads, prepares the 3D goal-celebration effect: places its 18 pieces, sets its camera view and its light. */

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
extern s8 D_801034E8;
int func_8008B164();
void func_8008B1B0();
int func_8008B2B0();
void func_8008A988(void)
{
  func_8008B2B0();
  func_8008B164();
  func_8008B1B0();
  D_801034E8 = (char) 0;
}
