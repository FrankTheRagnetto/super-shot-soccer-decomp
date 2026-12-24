/* player_lunge_tackle - A standing tackle: the defender lunges a leg toward where the ball carrier is going and, for the length of the move, tries to take the ball. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad0[4];
  s16 unk4;
  s16 unk6;
  u8 pad8[2];
  s16 unkA;
  u8 padC[0x2C - 0xC];
  s32 unk2C;
  s32 unk30;
  s32 unk34;
  u8 pad38[0x6E - 0x38];
  u16 unk6E;
  u8 unk70;
} Obj;
extern u32 D_800E9780[];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
u8 run_cycle_phase();
int fixed_mul();
int SquareRoot0_v3();
int intercept_heading_get();
int angle_diff();
void player_anim_start_turned();
void ball_foot_holder_set();
void task_sleep();
void lunge_tackle_contact_step();
u32 anim_frames_left();
void tackle_foot_mark_clear_if();
int player_stop_stand();
void player_lunge_tackle(Obj *arg0, u8 arg1)
{
  int new_var;
  int far;
  int v;
  int i;
  u8 k;
  u32 n;
  new_var = 0x28000;
  far = 0;
  arg0->unk34 = 0x5800;
  arg0->unk2C = new_var;
  if (((u16) (arg0->unk6E - 0x24)) < 0x4C)
  {
    far = ((u8) (run_cycle_phase() - 0xD)) >= 0xA;
    arg0->unk30 = fixed_mul(arg0->unk30, 0x800);
  }
  else
  {
    arg0->unk30 = 0xA000;
  }
  if (D_800E9780[arg1] < 0xB64)
  {
    v = arg0->unk6;
  }
  else
  {
    v = intercept_heading_get(arg0, D_800F0F42, arg0->unk30, 0x5800, 0x28000, (SquareRoot0_v3(D_800E9780[D_800F0F42]) << 12) + 0xDA74, 0xF);
    if (((s16) angle_diff(v, arg0->unkA)) > 0x400)
    {
      v = arg0->unkA;
    }
  }
  arg0->unk4 = v;
  arg0->unk6 = v;
  player_anim_start_turned(arg0, arg1, 0xE2, 0x100, 0xE3, far);
  if (far == 0)
  {
    ball_foot_holder_set(arg1, 1);
  }
  else
  {
    ball_foot_holder_set(arg1, 3);
  }
  k = D_800F0EE5;
  for (i = 4; i >= 0; i--)
  {
    task_sleep(1);
    lunge_tackle_contact_step(arg0, arg1, k);
  }

  n = anim_frames_left(arg0);
  if (n < 2)
  {
    n = 2;
  }
  arg0->unk34 = -(arg0->unk30 / ((s32) n));
  while (!(arg0->unk70 & 0x80))
  {
    task_sleep(1);
    lunge_tackle_contact_step(arg0, arg1, k);
  }

  tackle_foot_mark_clear_if(arg1);
  player_stop_stand(arg0, arg1);
}
