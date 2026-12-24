/* ball_object_reset - Puts the ball object back to a clean state: on the pitch at the centre spot, not moving or spinning, with its normal gravity and bounce. */

typedef struct 
{
  unsigned short a;
  short p0;
  short b[5];
  short p1;
  int p2[2];
  int c[4];
  int d;
  int e;
  int f;
  int g;
  char p3[0xD8 - 0x38];
  int h[3];
  char p4[0x100 - 0xE4];
} P;
extern P D_800F7D28[];
void ball_object_reset(void)
{
  short new_var;
  new_var = 2;
  D_800F7D28[23].a = 0x8000;
  D_800F7D28[23].c[0] = 0;
  D_800F7D28[23].h[0] = 0;
  D_800F7D28[23].c[1] = 0;
  D_800F7D28[23].h[1] = 0;
  D_800F7D28[23].d = 0x2000;
  D_800F7D28[23].c[new_var] = 0;
  D_800F7D28[23].h[new_var] = 0;
  D_800F7D28[23].c[3] = 0;
  D_800F7D28[23].b[0] = 0;
  D_800F7D28[23].b[1] = 0;
  D_800F7D28[23].b[2] = 0;
  D_800F7D28[23].b[3] = 0;
  D_800F7D28[23].b[4] = 0;
  D_800F7D28[23].e = 0x100000;
  D_800F7D28[23].f = 0;
  D_800F7D28[23].g = 0;
}
