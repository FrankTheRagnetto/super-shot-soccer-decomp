/* script_start - Starts a 2D screen animation script as background task 6. */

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
extern s32 D_80093FCC;
int task_start_arg2();
void script_start(s32 arg0, unsigned int arg1)
{
  task_start_arg2((s32) (&D_80093FCC), (void (*)(u16 *, u8, u16)) 6, arg0, arg1);
}
