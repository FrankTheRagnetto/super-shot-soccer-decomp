/* replay_short_play - Shows one short action replay (a foul, an offside and similar moments) from a given camera, starting one to two seconds back, and lets the player skip it. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800F0E88;
extern u8 D_800F0E80;
extern u16 D_800FBE58;
extern u16 D_800FBE50;
extern u16 D_800FBE52;
extern u16 D_800FC1DA;
void match_freeze();
char stub_8008BC34();
void replay_set_start();
void fade_in_black();
void replay_frame_show();
void camera_script_start();
void task_sleep();
int skip_button_pressed();
void fade_out_black_wait();
void stub_8008BC3C();
void match_unfreeze();
void replay_short_play(u8 arg0, u8 arg1)
{
  u8 t;
  match_freeze(1);
  stub_8008BC34();
  switch (arg1)
  {
    case 0:

    case 1:

    case 2:
      replay_set_start(0x5A);
      break;

    case 3:
      t = D_800F0E88 - D_800F0E80;
      if (t < 0x3C)
    {
      t = 0x3C;
    }
      replay_set_start((u8) (t + 0xF));
      break;

    case 4:
      replay_set_start(0x3C);
      break;

  }

  do
  {
    D_800FBE50 = D_800FBE58 << 8;
    fade_in_black(8);
    replay_frame_show(D_800FBE50 << 16);
    camera_script_start(arg0);
    task_sleep(4);
    while (skip_button_pressed(0) != 1)
    {
      replay_frame_show(D_800FBE50 << 16);
      D_800FBE50 += D_800FC1DA;
      if (((u8 *) (&D_800FBE50))[1] >= 0x78)
      {
        ((u8 *) (&D_800FBE50))[1] = 0;
      }
      if (((u8 *) (&D_800FBE50))[1] == D_800FBE52)
      {
        break;
      }
      task_sleep(1);
    }

  }
  while (0);
  fade_out_black_wait(4);
  stub_8008BC3C();
  match_unfreeze();
}
