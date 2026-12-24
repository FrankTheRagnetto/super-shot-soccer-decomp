/* ball_rebound_off_player - The ball hits a player who is not controlling it and bounces back off him with part of its speed in a slightly random direction, or, if it is slower than he is, he can simply take it; a still-powerful special shot knocks him over. */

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
  u8 pad38[0x40 - 0x38];
  s32 unk40[8];
  s16 unk60;
  s16 pad62;
  s16 unk64;
  u8 pad66[0x6C - 0x66];
  u16 unk6C;
  u16 unk6E;
  u8 pad70[0x73 - 0x70];
  u8 unk73;
  u16 unk74;
  u8 pad76[0x80 - 0x76];
  s16 unk80;
  s16 unk82;
  s32 unk84;
  u8 pad88[0x8C - 0x88];
  s32 unk8C;
  s32 unk90;
  s32 unk94;
  s32 target_x;
  s32 target_y;
  u8 padA0[0xB8 - 0xA0];
  s32 unkB8;
  u8 padBC;
  u8 unkBD;
  u8 padBE;
  u8 unkBF;
  u8 shot_power;
  u8 padC1;
  u8 unkC2;
  u8 unkC3[5];
  u8 padC8;
  u8 unkC9;
  u8 formation;
  u8 padCB;
  s32 unkCC;
  u8 unkD0;
  u8 kick;
  u8 unkD2;
  u8 padD3[0xD8 - 0xD3];
  s32 prev_x;
  s32 prev_y;
  s32 prev_z;
  u8 padE4[0x100 - 0xE4];
} Obj;
typedef char sss_check_Obj[((sizeof(Obj)) == 0x100) ? (1) : (-1)];
extern Obj D_800F7D28[];
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
int special_shot_on_touch();
int player_knocked_by_ball();
void ball_step_back_one_frame();
int fixed_mul();
int rand_byte();
int special_shot_interrupt();
int player_gain_ball();
int dribble_push_ball_ahead();
int ball_push_down_if_owner();
int ball_launch_start();
int ball_touch_record();
int match_event_push();
int control_request_switch_to();
void ball_rebound_off_player(Obj *arg0, u8 arg1, u16 arg2, s32 arg3, s32 arg4)
{
  s32 doit;
  s32 spd;
  s32 h;
  s32 flag;
  s16 ang;
  if (special_shot_on_touch(arg1) == 1)
  {
    player_knocked_by_ball(arg1);
    return;
  }
  doit = 1;
  ball_step_back_one_frame();
  arg0->unkBD = 4;
  spd = D_800F7D28[23].speed;
  if (spd > arg0->speed)
  {
    spd = fixed_mul(spd, arg2);
    h = fixed_mul(D_800F7D28[23].vz, arg2);
    flag = 1;
    ang = (rand_byte() - 0x80) * 8;
    ang = D_800F7D28[23].heading + ((s16) (ang + 0x800));
  }
  else
    if (arg3 == 1)
  {
    if (arg1 != D_800F0EE5)
    {
 do { } while (0);
      if (D_800F0EE5 != 0x17)
      {
        special_shot_interrupt(D_800F0EE5);
      }
    }
    player_gain_ball(arg0, 5, arg1);
    dribble_push_ball_ahead(arg0, arg1, arg0->unk0A, 4, 0x1CCC, 0x1B4E8);
    doit = 0;
    ball_push_down_if_owner(arg1, 0, 0x555553);
  }
  else
  {
    spd = fixed_mul(arg0->speed, 0xCCC);
    ang = (rand_byte() - 0x80) * 8;
    h = 0;
    flag = 0;
    ang = ang + arg0->unk0A;
  }
  if (doit == 1)
  {
    ball_launch_start(ang, spd, D_800F7D28[23].accel, h, 0x2000, flag);
    D_800F7C71 = arg1;
    ball_touch_record(arg0, arg1, 7, 3);
    match_event_push(7, arg1, 0);
  }
  if ((((arg1 != 0) && (arg1 != 0xB)) && (arg4 == 1)) && (arg0->unk02 < 0x13))
  {
    control_request_switch_to(arg1);
  }
}
