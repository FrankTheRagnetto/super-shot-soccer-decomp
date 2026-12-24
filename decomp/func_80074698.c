/* control_to_pass_receiver_team1 - After a team-1 player passes, hands the controller from the passer to the team-mate receiving the ball. */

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
extern u8 D_800E971A;
extern u8 D_8010285D;
void control_release_team1();
int control_give_team1();
void control_to_pass_receiver_team1(void)
{
  u8 new_var;
  control_release_team1(D_800E971A);
  control_give_team1(new_var = D_8010285D);
}
