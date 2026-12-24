/* ball_step_with_goal - Moves the ball one frame and checks five points along its way, so that it reacts when it crosses a line or meets the goal frame or net. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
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
  s8 unkC9;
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
typedef struct TrailPoint
{
  s32 x;
  s32 y;
  s32 z;
  s32 w;
} TrailPoint;
extern Obj D_800F7D28[24];
extern TrailPoint D_800F7918[48];
extern Obj D_80102A60;
extern s8 D_801029E0;
extern u8 D_800DC364[];
int ball_in_net_step();
int object_flight_step();
int point_goal_area_code();
int ball_zone_change_react();
void ball_step_with_goal(void)
{
  u8 s[5];
  s32 x[6];
  s32 y[6];
  s32 z[6];
  u8 *new_var;
  u8 i;
  if (D_801029E0 != 0)
  {
    ball_in_net_step();
    return;
  }
  D_80102A60.heading = D_800F7D28[23].heading;
  D_80102A60.x = D_800F7D28[23].x;
  x[0] = D_800F7D28[23].x;
  D_80102A60.y = D_800F7D28[23].y;
  y[0] = D_800F7D28[23].y;
  D_80102A60.z = D_800F7D28[23].z;
  z[0] = D_800F7D28[23].z;
  D_80102A60.vz = D_800F7D28[23].vz;
  D_80102A60.speed = D_800F7D28[23].speed;
  D_80102A60.accel = D_800F7D28[23].accel;
  D_80102A60.gravity = D_800F7D28[23].gravity;
  D_80102A60.unk6C = D_800F7D28[23].unk6C;
  x[4] = D_800F7918[0].x;
  y[4] = D_800F7918[0].y;
  z[4] = D_800F7918[0].z;
  x[2] = (x[0] + x[4]) >> 1;
  y[2] = (y[0] + y[4]) >> 1;
  z[2] = (z[0] + z[4]) >> 1;
  x[1] = (x[0] + x[2]) >> 1;
  y[1] = (y[0] + y[2]) >> 1;
  z[1] = (z[0] + z[2]) >> 1;
  x[3] = (x[2] + x[4]) >> 1;
  y[3] = (y[2] + y[4]) >> 1;
  z[3] = (z[2] + z[4]) >> 1;
  object_flight_step(&D_80102A60);
  for (i = 0; i < 5; i++)
  {
    s[i] = point_goal_area_code(x[i], y[i], z[i]);
  }

  for (i = 0; i < 4; i++)
  {
    new_var = &D_800DC364[(u8) (s[i] + (s[i + 1] * 13))];
    if (ball_zone_change_react(*new_var, x[i], y[i], z[i], (s8) i) != 0)
    {
      break;
    }
  }

}
