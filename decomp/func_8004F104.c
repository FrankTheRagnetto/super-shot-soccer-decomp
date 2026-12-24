/* ball_step_back_one_frame - Moves the ball back to where it was one frame earlier, so that it bounces off a player from outside his body. */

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
typedef struct 
{
  u8 pad[0x1704];
  s16 ang;
  u8 pad2[0x12];
  s32 x;
  s32 z;
  s32 y;
  s32 dy;
  u8 pad3[8];
  s32 speed;
} W;
extern W D_800F7D28;
s32 rsin(s32);
s32 rcos_v3(s32);
s32 func_80075D48(s32, s32);
void func_8002EB04(s32, s32);
void func_8004F104(void)
{
  W *w = &D_800F7D28;
  s16 ang = w->ang;
  s32 spd = w->speed;
 do { w->x += func_80075D48(rsin(ang), spd); w->z += func_80075D48(rcos_v3(ang), spd); w->y -= w->dy; } while (0);
  func_8002EB04(w->y, w->dy);
}
