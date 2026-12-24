/* ball_place_corner - Puts the ball still at the corner of the pitch nearest to where it went out and sets both teams' shapes for the corner kick. */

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
  u8 pad08[0x18 - 0x08];
  s32 x;
  s32 y;
  s32 z;
  s32 vz;
  s32 gravity;
  s32 unk2C;
  s32 speed;
  s32 accel;
  u8 pad38[0x6B - 0x38];
  u8 unk6B;
  u8 pad6C[0x100 - 0x6C];
} Obj;
extern Obj D_800F7D28[];
extern u16 D_800F1072;
extern u16 D_800F1016;
extern u8 D_800F0FA7;
extern u8 D_800F77AC;
int point_quadrant_bits();
int ball_trail_reset();
int formation_zone_set();
void team_positions_update();
void ball_place_corner(u16 arg0)
{
  s32 r;
  u16 t;
  r = point_quadrant_bits(D_800F7D28[23].x, D_800F7D28[23].y, 0, 0);
  switch (r)
  {
    case 0:
      D_800F7D28[23].x = 0x1B851EC;
      D_800F7D28[23].y = -0x11DDBBC;
      t = 0;
      break;

    case 1:
      D_800F7D28[23].x = -0x1BBBBBC;
      D_800F7D28[23].y = -0x11A71EC;
      t = 0;
      break;

    case 2:
      D_800F7D28[23].x = 0x1BBBBBC;
      D_800F7D28[23].y = 0x11A71EC;
      t = 1;
      break;

    case 3:
      D_800F7D28[23].x = -0x1B851EC;
      D_800F7D28[23].y = 0x11DDBBC;
      t = 1;
      break;

  }

  D_800F7D28[23].vz = 0;
  D_800F7D28[23].z = 0;
  D_800F7D28[23].accel = 0;
  D_800F7D28[23].speed = 0;
  D_800F7D28[23].gravity = 0;
  ball_trail_reset();
  D_800F1016 = (D_800F1072 = t + 0x29);
  if (arg0 < 0xB)
  {
    if (D_800F0FA7 == 0)
    {
      D_800F1072 = (t ^ 1) + 0x29;
    }
    else
    {
      D_800F1016 = (t ^ 1) + 0x29;
    }
    t = D_800F1016;
  }
  else
  {
    if (D_800F0FA7 == 0)
    {
      D_800F1072 = (t ^ 1) + 0x29;
    }
    else
    {
      D_800F1016 = (t ^ 1) + 0x29;
    }
    t = D_800F1072;
  }
  formation_zone_set(1, t & 0xFF);
  team_positions_update();
  if (D_800F7D28[D_800F77AC].unk6B == 1)
  {
    switch (r)
    {
      case 0:
        D_800F7D28[23].x = 0x1B851EC;
        D_800F7D28[23].y = -0x11DDBBC;
        break;

      case 1:
        D_800F7D28[23].x = -0x1BBBBBC;
        D_800F7D28[23].y = -0x11A71EC;
        break;

      case 2:
        D_800F7D28[23].x = 0x1BBBBBC;
        D_800F7D28[23].y = 0x11A71EC;
        break;

      case 3:
        D_800F7D28[23].x = -0x1B851EC;
        D_800F7D28[23].y = 0x11DDBBC;
        break;

    }

  }
}
