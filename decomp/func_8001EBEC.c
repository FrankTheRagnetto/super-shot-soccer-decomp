/* anim_first_joint_angle_get_unused - Would read one turning angle of the first body joint from a given frame of a player animation; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef int s32;
typedef struct 
{
  u8 pad[0xE];
  u8 v;
  u8 rest[0x29];
} E;
extern u8 *D_800F9528;
s32 anim_first_joint_angle_get_unused(u16 a, u8 b)
{
  E *e;
  s32 new_var;
  new_var = ((s32 *) D_800F9528)[a >> 1];
  e = (E *) (D_800F9528 + new_var);
  e = e + (b >> 1);
  return ((s32) (e->v << 24)) >> 20;
}
