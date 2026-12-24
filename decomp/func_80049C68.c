/* special31_keeper_catch - Special move kind 31 (keeper, Germany and Saudi Arabia): the moment the goalkeeper catches the ball he holds it in his hands with the catch animation, the special camera shot plays, and when the effect ends play goes on. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad0[0x20];
  s32 z;
  u8 pad24[0xD0 - 0x24];
  u8 unkD0;
  u8 kick;
  u8 padD2[0x100 - 0xD2];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F0FA7;
extern s16 D_801029BA;
char special31_keeper_catch_signal();
void special_shot_interrupt();
void match_event_push();
void ball_hand_holder_set();
void player_anim_start_turned();
void task_sleep();
void camera_cutscene_end();
void camera_special_scene_start();
void anim_wait_end();
s32 task_is_active();
void special_shot_finish();
void player_task_restart();
void special31_keeper_catch(Obj *arg0, s32 arg1_)
{
  u8 arg1;
  s32 var_s1;
  s32 temp_s2;
  s32 slot;
  arg1 = arg1_;
  special31_keeper_catch_signal(arg1);
  if (D_800F7D28[23].kick != 0x6A)
  {
    special_shot_interrupt(D_800F7D28[23].unkD0);
  }
  D_800F0EE5 = arg1;
  D_800F0F42 = arg1;
  match_event_push(8, arg1, 0);
  ball_hand_holder_set(arg1, 0);
  player_anim_start_turned(arg0, arg1, 0x54, 0x100, 0xE3, 0);
  arg0->z = 0;
  task_sleep(3);
  temp_s2 = arg1 < 0xB;
  var_s1 = 0x84;
  if (temp_s2)
  {
    if (D_800F0FA7 != 0)
    {
      var_s1 = 0x85;
    }
  }
  else
    if (D_800F0FA7 == 0)
  {
    var_s1 = 0x85;
  }
  camera_cutscene_end();
  camera_special_scene_start(var_s1, arg1);
  anim_wait_end(arg0);
  task_sleep(8);
  D_801029BA = 0;
  slot = 0xB;
  if (temp_s2)
  {
    slot = 0xA;
  }
  while (task_is_active(slot) != 0)
  {
    task_sleep(1);
  }

  special_shot_finish(arg1);
  player_task_restart(arg1);
}
