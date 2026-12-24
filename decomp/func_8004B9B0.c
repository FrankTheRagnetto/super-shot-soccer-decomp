/* player_gain_ball - Gives the ball to a player who has just won or controlled it: ends any special shot it interrupts, tells the match who has it and resets both teams' plans if possession changed; if the ball is still an unstoppable special he is knocked over instead. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad00[0xD0];
  u8 unkD0;
  u8 kick;
  u8 padD2[0x100 - 0xD2];
} Obj;
typedef struct 
{
  u8 pad00[0x2C];
  s32 unk2C;
  s32 unk30;
  u8 pad34[0x4C - 0x34];
  s32 unk4C;
} Arg;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800E9624;
extern u8 D_800F7C70;
extern s32 D_800FC230;
extern s32 D_800FC250;
int special_shot_on_touch();
void player_knocked_by_ball();
void special_shot_interrupt();
void match_event_push();
void team_ai_plan_reset();
void player_gain_ball(Arg *arg0, u8 arg1, u8 arg2)
{
  s32 v;
  Obj *new_var;
  s32 side;
  s32 hi;
  s32 bside;
  if (special_shot_on_touch(arg2) == 1)
  {
    player_knocked_by_ball(arg2);
    return;
  }
  new_var = D_800F7D28;
  side = arg2 < 11;
  hi = side ^ 1;
  bside = new_var[23].unkD0 > 10;
  if ((new_var[23].kick != 0x6A) && (hi != bside))
  {
    special_shot_interrupt(D_800F0F42);
  }
  else
    if (D_800F0F42 < 0x17)
  {
    special_shot_interrupt(D_800F0F42);
  }
  D_800E9624 = 0xC;
  D_800F0F42 = arg2;
  D_800F0EE5 = arg2;
  match_event_push(arg1, arg2, 0);
  v = arg0->unk4C;
  arg0->unk2C = v;
  if (v < arg0->unk30)
  {
    arg0->unk30 = v;
  }
  if (arg2 < 11)
  {
    if (D_800F7C70 == 1)
    {
      team_ai_plan_reset(&D_800FC230, 1, 1);
      team_ai_plan_reset(&D_800FC250, 0xC, 0);
    }
  }
  else
    if (D_800F7C70 == 0)
  {
    team_ai_plan_reset(&D_800FC230, 1, 0);
    team_ai_plan_reset(&D_800FC250, 0xC, 1);
  }
}
