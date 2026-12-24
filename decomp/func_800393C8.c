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
s16 func_8004B708(void *, u8);
s32 func_8004CB38(s16, s16);
s32 func_800393C8(void *arg0)
{
  s16 a = func_8004CB38((D_800F7D28 + D_800F0EE5)->x6, func_8004B708(arg0, D_800F0EE5));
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
