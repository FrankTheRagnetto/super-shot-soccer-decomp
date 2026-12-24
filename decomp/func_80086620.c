/* keeper_try_catch - The goalkeeper tries to grab the ball: if the shot can be held (or he snatches it from a player) he becomes the owner, knocking the old owner down; otherwise he is thrown back. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  u8 pad[4];
  s16 x;
  s16 y;
} Arg;
typedef struct 
{
  u8 pad[6];
  s16 y;
  u8 rest[0xF8];
} Obj;
s32 special_shot_on_touch(u8);
s32 angle_diff(s16, s16);
u8 special_shot_family_get(u8);
void player_knocked_over_hit(u8, u8, s16, s32, s32, s32);
void match_event_push(s32, u8, s32);
void ball_hand_holder_set(u8, u8);
void keeper_knocked_back(Arg *, u8);
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern Obj D_800F7D28[];
s32 keeper_try_catch(Arg *arg0, u8 arg1)
{
  s32 near;
  s32 n;
  if ((special_shot_on_touch(arg1) == 0) || (D_800F0F42 < 0x17))
  {
    if (D_800F0F42 < 0x17)
    {
      near = (near = (s16) angle_diff(arg0->x, (D_800F7D28 + D_800F0F42)->y)) < 0x401;
      n = near;
      if (special_shot_family_get(arg1) == 0x1E)
      {
        n = near + 6;
      }
      else
      {
        n++;
      }
      player_knocked_over_hit(arg1, D_800F0F42, arg0->x, n, 1, 1);
    }
    D_800F0EE5 = arg1;
    D_800F0F42 = arg1;
    match_event_push(8, arg1, 0);
    ball_hand_holder_set(arg1, 0);
    return 0;
  }
  keeper_knocked_back(arg0, arg1);
  return -1;
}
