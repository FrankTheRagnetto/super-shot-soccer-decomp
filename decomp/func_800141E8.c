/* memcard_overlay_run - Loads the memory-card program from the disc and runs its screen (load, save options or cup progress), then returns its answer. */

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
extern s8 D_800E9621;
extern u32 D_800E9654;
extern u8 D_800F77AD;
int set_clear_color();
int pad_init();
int pad_read_all();
int fatal_error();
int task_sleep();
int archive_read_entry();
void tim_load();
int fade_in_black();
int fade_out_black();
int PadStopCom();
int func_80123EAC();
s32 memcard_overlay_run(s16 arg0)
{
  int new_var;
  s32 temp_s0;
  if (((u32) D_800E9654) > 0x80122FFFU)
  {
    fatal_error(0x53, 0xE);
  }
  fade_out_black(0xF);
  D_800E9621 = (s8) arg0;
  tim_load(0x194);
  D_800F77AD = 0;
  PadStopCom();
  task_sleep(1);
  archive_read_entry(0x233, 0x80123000U, 0x800000);
  temp_s0 = func_80123EAC(arg0);
  PadStopCom();
  set_clear_color(0, 0, 0);
  fade_in_black(8);
  new_var = 1;
  task_sleep(2);
  pad_init();
  task_sleep(new_var);
  pad_read_all();
  task_sleep(new_var);
  return temp_s0;
}
