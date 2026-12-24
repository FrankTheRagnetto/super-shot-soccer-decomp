/* special_wall_block - Special kinds 24 and 25: a wall comes down across the pitch (kind 24 shakes the camera when it lands) and for up to 5 seconds, if the ball reaches it at the right height, throws it back and frees it. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u16 flags;
  u8 unk02;
  u8 action;
  s16 heading;
  s16 spin;
  s16 unk08;
  s16 unk0A;
  s16 unk0C;
  u8 pad0E[0x18 - 0x0E];
  s32 x;
  s32 y;
  s32 z;
  s32 vz;
  s32 gravity;
  s32 unk2C;
  s32 speed;
  s32 accel;
  u8 pad38[0x100 - 0x38];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C70;
extern s32 D_800FC388[];
int camera_shake_start();
int player_attack_dir();
int special_shot_interrupt();
int special_shot_on_touch();
int ball_launch_start();
int match_event_push();
int task_sleep();
void special_wall_block(u8 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
  s32 count;
  s32 new_var;
  s32 val;
  s32 flag;
  u8 cur;
  count = 0;
  cur = D_800F7C70;
  while (D_800F7C70 == cur)
  {
    val = D_800FC388[2];
    if (arg3 < val)
    {
      arg5 += arg4;
      val -= arg5;
      if (val <= 0)
      {
        val = 0;
        arg4 = 0;
        arg5 = 0;
        if (arg1 == 0x18)
        {
          camera_shake_start(0x80);
        }
      }
      D_800FC388[2] = val;
    }
    flag = 0;
    if (player_attack_dir(arg0) == 0)
    {
      flag = D_800FC388[0] < D_800F7D28[23].x;
    }
    else
    {
      new_var = D_800FC388[0];
      if (D_800F7D28[23].x < new_var)
      {
        flag = 1;
      }
    }
    if (flag == 1)
    {
      if ((val <= D_800F7D28[23].z) && (D_800F7D28[23].z <= (val + arg2)))
      {
        if (D_800F0F42 < 0x17)
        {
          special_shot_interrupt(D_800F0F42);
        }
        special_shot_on_touch(0x17);
        D_800F0EE5 = 0x17;
        D_800F0F42 = 0x17;
        ball_launch_start((s16) (0x1000 - D_800F7D28[23].heading), 0x46000, 0, 0x40000, 0x2000, flag);
        match_event_push(0x12, 0, 0);
      }
      task_sleep(0x1E);
      return;
    }
    task_sleep(1);
    count++;
    if (count >= 300)
    {
      break;
    }
  }

}
