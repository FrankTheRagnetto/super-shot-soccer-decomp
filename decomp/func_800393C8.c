/* tackle_angle_class - Tells from which side a defender comes at the ball holder: 0 face to face, 1 from the side, 2 from behind; this picks the kind of challenge. */

typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef struct 
{
  char pad[6];
  s16 x6;
  char pad2[0xF8];
} P;
extern u8 D_800F0EE5;
extern P D_800F7D28[];
s16 angle_between_objects(void *, u8);
s32 angle_diff(s16, s16);
s32 tackle_angle_class(void *arg0)
{
  s16 a = angle_diff((D_800F7D28 + D_800F0EE5)->x6, angle_between_objects(arg0, D_800F0EE5));
  if (a > 0x600)
  {
    if (1)
    {
    }
    return 0;
  }
  if (a >= 0x18F)
  {
    return 1;
  }
  return 2;
}
