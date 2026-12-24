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
void period_end_whistle(s8 arg0)
{
  int new_var;
  int new_var2;
  sfx_play(1);
  new_var2 = arg0;
  task_sleep(0x1E);
  if (new_var2 == 1)
  {
    sfx_play(1);
    task_sleep(0x1E);
  }
  sfx_play(2);
  task_sleep(0xF);
  fade_out_black_wait(4);
  task_kill(3);
  new_var = 0xD;
  task_kill(4);
  task_kill(0xC);
  task_kill(new_var);
  task_kill(9);
  new_var2 = 1;
  special_shots_cancel(new_var2);
  match_kill_object_tasks();
}
