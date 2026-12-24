/* match_wait_event_keep_shape - Waits frame by frame for one of three match events while the teams keep moving into shape. */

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
int task_sleep();
int match_event_wait_any();
int team_positions_update();
void match_wait_event_keep_shape(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var2;
  int new_var3;
  int new_var;
  new_var2 = 0xFFFF & arg0;
  new_var3 = arg1 & 0xFFFF;
  new_var = arg2 & 0xFFFF;
  loop_1:
  team_positions_update();

  if (match_event_wait_any(new_var2, new_var3, new_var) == 0)
  {
    task_sleep(1);
    goto loop_1;
  }
}
