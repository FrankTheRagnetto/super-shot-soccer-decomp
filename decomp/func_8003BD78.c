/* player_take_restart_position - Behaviour 0: before a kick-off or other restart, puts a player straight onto his restart spot facing the right way (the kick-off partner beside the centre spot, others outside the circle), then he stands still until given a new job. */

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
  u8 pad0C[0x18 - 0x0C];
  s32 x;
  s32 y;
  u8 pad20[0x8C - 0x20];
  s32 unk8C;
  s32 unk90;
  u8 pad94[0x100 - 0x94];
} Obj;
extern Obj D_800F7D28[24];
extern u16 D_800FB536;
extern u8 D_800EC58E;
unsigned short player_aim_waypoint(Obj *, u8, int);
int player_attack_dir(u8);
void keep_out_of_restart_circle(Obj *);
void player_target_to_formation_spot(Obj *);
int ratan2_v4(int, int);
void player_stop_stand(Obj *, u8);
int player_action_changed(Obj *);
void task_sleep(int);
void player_take_restart_position(Obj *arg0, u8 arg1)
{
  arg0->flags &= 0xDFFF;
  switch (D_800FB536)
  {
    case 0:
      player_aim_waypoint(arg0, arg1, 0);
      if (D_800EC58E == arg1)
    {
      if (arg0->unk90 > 0)
      {
        arg0->unk90 = 0x222221;
      }
      else
      {
        arg0->unk90 = -0x222221;
      }
      if (player_attack_dir(arg1) == 0)
      {
        arg0->unk8C = 0x58BF2;
      }
      else
      {
        arg0->unk8C = -0x58BF2;
      }
    }
    else
    {
      keep_out_of_restart_circle(arg0);
    }
      arg0->x = arg0->unk8C;
      arg0->y = arg0->unk90;
      arg0->heading = (arg0->spin = (arg0->unk0A = ratan2_v4(arg0->x, arg0->y)));
      player_stop_stand(arg0, arg1);
      break;

    case 1:

    case 2:

    case 3:

    case 4:

    case 5:

    case 6:
      player_target_to_formation_spot(arg0);
      keep_out_of_restart_circle(arg0);
      arg0->x = arg0->unk8C;
      arg0->y = arg0->unk90;
      arg0->heading = (arg0->spin = (arg0->unk0A = ratan2_v4(arg0->x - D_800F7D28[23].x, arg0->y - D_800F7D28[23].y)));
      player_stop_stand(arg0, arg1);
      break;

    case 7:

    case 8:
      player_target_to_formation_spot(arg0);
      arg0->x = arg0->unk8C;
      arg0->y = arg0->unk90;
      arg0->heading = (arg0->spin = (arg0->unk0A = ratan2_v4(arg0->x - D_800F7D28[23].x, arg0->y - D_800F7D28[23].y)));
      player_stop_stand(arg0, arg1);
      break;

  }

  while (player_action_changed(arg0) != 1)
  {
    task_sleep(1);
  }

}
