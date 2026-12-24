/* control_to_pass_receiver_team0 - After a team-0 player passes, hands the controller from the passer to the team-mate receiving the ball. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
extern u8 D_800E9719;
extern u8 D_8010285C;
int control_release_team0();
int control_give_team0();
void control_to_pass_receiver_team0(void)
{
  long long new_var2;
  u8 new_var;
  control_release_team0(D_800E9719);
  new_var = D_8010285C;
  new_var2 = new_var;
  new_var2 = new_var2;
  control_give_team0((int) new_var2);
}
