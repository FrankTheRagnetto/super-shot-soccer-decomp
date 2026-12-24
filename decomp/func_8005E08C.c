/* shotfx_spin_pair_draw_unused - Would draw two spinning 3D pieces around a player; leftover test code the shipped game never calls. */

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
typedef struct Obj
{
  u8 pad00[0x0A];
  s16 unk0A;
  u8 pad0C[0x18 - 0x0C];
  s32 x;
  s32 y;
  s32 z;
  u8 pad24[0x100 - 0x24];
} Obj;
typedef struct 
{
  MATRIX *m;
  SVECTOR rot;
  u16 count;
  u8 obj;
} Work;
typedef struct 
{
  u8 pad[8];
  s32 unk8;
  u8 pad2[0x18 - 0xC];
} Ent;
extern Obj D_800F7D28[24];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];
extern Ent D_800EC480[];
extern MATRIX D_800FBE18;
void memset();
long RotMatrixYXZ_gte();
void matrix_set_translation();
void matrix_compose_gte();
void gte_set_matrix();
void model_draw_all();
s32 shotfx_spin_pair_draw_unused(Work *w)
{
  VECTOR v;
  MATRIX **new_var;
  Obj *o;
  Ent *e;
  u8 *pk;
  s32 i;
  s32 j;
  o = &D_800F7D28[w->obj];
  pk = D_800ECE78[D_800E9628];
  for (i = 0; i < 2; i++)
  {
    w->rot.vx = 0;
    w->rot.vy = o->unk0A;
    w->rot.vz += 0x200 + (i * 0x800);
    e = &D_800EC480[i];
    memset(w->m, 0, 0x20);
    for (j = 0; j <= (3 - 1); j++)
    {
      w->m->m[j][j] = 0x1000;
    }

    v.vx = o->x >> 12;
    new_var = &w->m;
    v.vy = (-o->z) >> 12;
    v.vz = o->y >> 12;
    RotMatrixYXZ_gte(&w->rot, *new_var);
    matrix_set_translation(w->m, &v);
    matrix_compose_gte(&D_800FBE18, w->m, *new_var);
    gte_set_matrix(*new_var);
    model_draw_all(pk, D_800E9628, e->unk8, 0xB);
  }

  w->count++;
  return 0;
}
