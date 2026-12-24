/* cd_mode_audio - Switches the CD drive to music playing mode at the chosen volume. */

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
extern u8 D_80104FB8;
extern s8 D_8010715C;
void cd_mode_audio(unsigned int arg0)
{
  int new_var;
  u8 sp10;
  SsSetSerialAttr(0, 0, 1);
  music_volume_set_level(arg0);
  SsSetMVol(0x7F, 0x7F);
  sp10 = 5;
  new_var = 0xE;
  cd_command_retry(new_var, &sp10, 0);
  if (D_80104FB8 == 2)
  {
    task_sleep(3);
  }
  D_80104FB8 = 1;
  D_8010715C = 0;
}
