/* fx_init_at_ball - Resets an effect's orientation and places it where the ball is now. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  u8 pad0[0x18];
  s32 x;
  s32 y;
  s32 z;
} Cam;
typedef struct 
{
  s16 m[3][3];
  s16 pad;
  s32 t[3];
} MATRIX;
typedef struct 
{
  u8 pad0[0x1C];
  MATRIX mat;
  s16 vx;
  s16 vy;
  s16 vz;
  s16 vw;
} Obj;
extern Cam D_800F9428;
extern void func_800A0F88(void *dst, s32 c, s32 n);
void func_8006A528(Obj *arg0, s16 arg1)
{
  int new_var;
  s16 *p;
  s32 i;
  arg0->vw = arg1;
  arg0->vx = D_800F9428.x >> 12;
  arg0->vy = (-D_800F9428.z) >> 12;
  arg0->vz = D_800F9428.y >> 12;
  func_800A0F88(&arg0->mat, 0, 0x20);
  new_var = 0x1000;
  i = 2;
  p = (s16 *) (((u8 *) arg0) + 0x2C);
  do
  {
    *p = new_var;
    i--;
    p -= 4;
  }
  while (i >= 0);
}
