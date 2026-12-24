/* one_two_receiver_set_team1 - When a team-1 player plays the special pass (pass kind 2), locks the team-mate receiving it into a first-time return pass to the passer (a one-two). (name and description are a best reading, not yet confirmed) */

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
extern u16 D_800F7D28;
extern u8 D_8010285D;
void one_two_receiver_set_team1(s32 arg0)
{
  u16 *new_var;
  u8 temp_a0;
  void *temp_a0_2;
  temp_a0 = arg0 & 0xFF;
  D_8010285D = temp_a0;
  new_var = &D_800F7D28;
  temp_a0_2 = (typeof(D_800F7D28) *) ((char *) ((typeof(D_800F7D28) *) (((char *) new_var) + (temp_a0 << 8))));
  *((s8 *) (((char *) temp_a0_2) + 3)) = 0x19;
  *((u16 *) (((char *) temp_a0_2) + 0)) = (u16) ((*((u16 *) (((char *) temp_a0_2) + 0))) & 0xFFF8);
}
