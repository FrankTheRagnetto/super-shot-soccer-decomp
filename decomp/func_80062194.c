/* shotfx_spin_model_at_ball_draw - Each frame draws a team's 3D effect shape spinning round at the ball's spot during the common after-special effect, and says when its time is up. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  s16 m[3][3];
  s32 t[3];
} MATRIX;
typedef struct 
{
  s32 vx;
  s32 vy;
  s32 vz;
  s32 pad;
} VECTOR;
typedef struct 
{
  s16 vx;
  s16 vy;
  s16 vz;
  s16 pad;
} SVECTOR;
typedef struct 
{
  u8 pad[0x18];
  s32 x;
  s32 y;
  s32 z;
} Ball;
typedef struct 
{
  MATRIX *m0;
  MATRIX *m1;
  VECTOR v;
  u16 cnt;
} Thing;
typedef struct 
{
  s32 a;
  u16 lim;
  u8 idx;
  u8 pad;
} Ent8;
typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
  s32 d[3];
} Ent18;
extern Ent8 D_800D4A0C[];
extern Ent18 D_800EC480[];
extern Ent18 D_800EC4F8[];
extern s32 D_800E9628;
extern u8 D_800ECE78[];
extern MATRIX D_800FBE18;
extern Ball D_800F9428;
int matrix_set_translation();
int RotMatrixYXZ_gte();
int memset();
int matrix_compose_gte();
int gte_set_matrix();
void model_draw_all();
int fx_timer_tick();
s32 shotfx_spin_model_at_ball_draw(Thing *p, u8 arg1, u8 arg2)
{
  Ent8 *e;
  Ent18 *t;
  u8 *buf;
  VECTOR v;
  s32 i;
  Ball *b;
  u32 n;
  b = &D_800F9428;
  e = &D_800D4A0C[arg1];
  buf = D_800ECE78 + (D_800E9628 << 13);
  if (arg2 == 1)
  {
    t = &D_800EC480[e->idx];
  }
  else
  {
    t = &D_800EC4F8[e->idx];
  }
  n = p->cnt;
  if (n == 0)
  {
    fx_timer_tick(&p->cnt, arg2);
    return 0;
  }
  if (n >= e->lim)
  {
    return 1;
  }
  {
    {
      SVECTOR r;
      v = p->v;
      r.vx = 0;
      r.vz = 0;
      r.vy = p->cnt << 9;
      matrix_set_translation(p->m0, &v);
      RotMatrixYXZ_gte(&r, p->m0);
      memset(p->m1, 0, 0x20);
      for (i = 0; i < 3; i++)
      {
        p->m1->m[i][i] = 0x1000;
      }

      matrix_compose_gte(p->m0, p->m1, p->m0);
      matrix_compose_gte(&D_800FBE18, p->m0, p->m0);
      gte_set_matrix(p->m0);
      model_draw_all(buf, D_800E9628, t->c, 0xB);
      p->v.vx = b->x >> 12;
      p->v.vy = (-b->z) >> 12;
      p->v.vz = b->y >> 12;
    }
  }
  fx_timer_tick(&p->cnt, arg2);
  return 0;
}
