/* memcard_load_competition - Runs the memory-card screen to load a saved competition, then rebuilds the menu screen and puts back the two sound volumes stored in the loaded options. */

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
extern u8 D_800F77AD;
extern u8 D_8010C538;
s32 memcard_load_competition(s16 arg0)
{
  s32 temp_s1;
  char *new_var;
  int new_var2;
  new_var2 = 0x13;
  temp_s1 = memcard_overlay_run(arg0);
  frame_buffers_reset();
  screen_mode_set(5);
  tim_load(0x191);
  new_var = ((char *) (&D_8010C538)) + new_var2;
  D_800F77AD = 2;
  sound_set_sfx_volume(*((u8 *) new_var));
  new_var = &D_8010C538;
  music_volume_set_level(*((u8 *) (((char *) new_var) + 0x12)));
  return temp_s1;
}
