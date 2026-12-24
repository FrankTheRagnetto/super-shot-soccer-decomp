/* dribble_turn_back - When the player in control is running with the ball (not sprinting) and pushes the pad back behind him, he stops, swivels round with a turning touch and dribbles off the new way. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad00[4];
  s16 heading;
  s16 spin;
  s16 unk08;
  s16 unk0A;
  u8 pad0C[0x2C - 0x0C];
  s32 unk2C;
  s32 speed;
  s32 accel;
  u8 pad38[0x4C - 0x38];
  s32 unk4C;
  u8 pad50[0x6E - 0x50];
  u16 unk6E;
  u8 pad70[0x7E - 0x70];
  s16 unk7E;
  s16 unk80;
} Obj;
int dribble_catch_up_ball();
int angle_sub_signed();
void player_anim_start_turned();
void player_run_to_ball_point();
void task_sleep();
void dribble_push_ball_ahead();
void anim_wait_end();
void player_anim_start_add_turn();
void dribble_follow_through();
void dribble_turn_back(Obj *obj, u8 arg1)
{
  s16 h;
  s32 flag;
  s32 k;
  s16 t;
  h = obj->unk80;
  if (dribble_catch_up_ball(obj, arg1, 0x30, 0x180, 0xB64) == (-1))
  {
    return;
  }
  obj->speed = 0;
  obj->accel = 0;
  if (angle_sub_signed(obj->spin, h) <= 0)
  {
    flag = 0;
    t = obj->unk0A + 0x71C;
  }
  else
  {
    flag = 1;
    t = obj->unk0A - 0x71C;
  }
  obj->spin = t;
  player_anim_start_turned(obj, arg1, 0x6A, 0x180, 0xB, flag);
  player_run_to_ball_point(obj, 6, 0x800, 0x1B4E8);
  task_sleep(5);
  obj->unk7E = 0x16C;
  obj->spin = h;
  obj->accel = 0x2000;
  obj->heading = h;
  obj->speed = 0;
  obj->unk2C = obj->unk4C;
  dribble_push_ball_ahead(obj, arg1, h, 0xE, 0x1CCC, 0x1B4E8);
  anim_wait_end(obj);
  k = 0x1C;
  if (!(obj->unk6E & 1))
  {
    k = 4;
  }
  player_anim_start_add_turn(obj, arg1, 0x24, 0x180, 0xE3, k);
  obj->spin = h;
  obj->heading = h;
  dribble_follow_through(obj, arg1, 1, h, h, 8, 8);
}
