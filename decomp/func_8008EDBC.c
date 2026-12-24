/* ambient_start_crowd - Starts (or brings back) the crowd noise over two seconds and starts the job that makes the crowd react to the play. */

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
extern s32 D_8008EF10;
extern s32 D_8010C550;
int task_start();
int ambient_play();
int ambient_fade_to();
int ambient_get_volume();
void ambient_stop();
void ambient_start_crowd(void)
{
  if (ambient_get_volume(0) == 0)
  {
    ambient_play(0, 0, 0x80, 0x78);
    ambient_play(1, 0, 0x80, 0x78);
  }
  else
  {
    ambient_fade_to(0, 0x80, 0x78);
    ambient_fade_to(1, 0x80, 0x78);
  }
  ambient_stop(3);
  ambient_stop(6);
  D_8010C550 = 0;
  task_start(&D_8008EF10, 8);
}
