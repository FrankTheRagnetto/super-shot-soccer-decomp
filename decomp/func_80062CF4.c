/* shotfx_run_streak_init - Prepares an upright streak as tall as the player that will stretch from the spot where he starts to wherever he runs (special moves 17 and 22), in the team's effect picture. */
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
  u32 tag;
  u8 r0;
  u8 g0;
  u8 b0;
  u8 code;
  s16 x0;
  s16 y0;
  u8 u0;
  u8 v0;
  u16 clut;
  s16 x1;
  s16 y1;
  u8 u1;
  u8 v1;
  u16 tpage;
  s16 x2;
  s16 y2;
  u8 u2;
  u8 v2;
  u16 pad1;
  s16 x3;
  s16 y3;
  u8 u3;
  u8 v3;
  u16 pad2;
} POLY_FT4;
typedef struct
{
  u8 pad0[0x18];
  MATRIX mat;
  u8 pad38[0x58 - 0x38];
  VECTOR a;
  VECTOR b;
  POLY_FT4 p[2];
  s16 unkC8;
  u8 unkCA;
} Obj62CF4;
typedef struct
{
  u8 pad0[3];
  u8 mode;
  u8 pad4[4];
  u8 w;
  u8 pad9;
  u8 h;
  u8 padB[3];
  u8 u;
  u8 v;
  s16 cx;
  s16 cy;
  u8 pad14[0x14];
} TexInfo;
typedef struct
{
  u8 pad0[4];
  u16 frame;
  u8 col;
  u8 pad7;
} Tbl4B64;
typedef struct
{
  u8 pad[0x14];
} Tbl5CC8;
typedef struct
{
  u8 pad0[0x18];
  s32 x;
  s32 y;
  s32 z;
  u8 pad24[0x64 - 0x24];
  s32 unk64;
  u8 pad68[0x100 - 0x68];
} Player;
extern Tbl4B64 D_800D4B64[];
extern Tbl5CC8 D_800D5CC8[];
extern Player D_800F7D28[];
int func_80059E9C();
int func_800AACD8();
void func_800AAC88();
int func_800AABC8();
int func_800AAC08();
int func_800A0F88();
int func_80075D48();
void func_80062CF4(Obj62CF4 *arg0, u16 arg1, u8 arg2, u8 arg3)
{
  TexInfo tex;
  s32 i;
  Tbl4B64 *d;
  Player *pl;
  d = &D_800D4B64[arg2];
  pl = &D_800F7D28[arg0->unkCA];
  func_80059E9C(&tex, &D_800D5CC8[d->frame], arg3);
  arg0->unkC8 = arg1;
  for (i = 0; i < 2; i++)
  {
    func_800AACD8(&arg0->p[i]);
    func_800AAC88(&arg0->p[i], 1);
    arg0->p[i].r0 = (arg0->p[i].g0 = (arg0->p[i].b0 = d->col));
    arg0->p[i].u0 = (arg0->p[i].u1 = tex.u);
    arg0->p[i].u2 = (arg0->p[i].u3 = tex.u);
    arg0->p[i].v0 = (arg0->p[i].v2 = (tex.v + tex.h) - 1);
    arg0->p[i].v1 = (arg0->p[i].v3 = tex.v);
    if (arg3 == 1)
    {
      arg0->p[i].tpage = func_800AABC8(tex.mode & 3, 1, 0x300, 0x100);
      arg0->p[i].clut = func_800AAC08(tex.cx, tex.cy);
    }
    else
    {
      arg0->p[i].tpage = func_800AABC8(tex.mode & 3, 1, 0x340, 0x100);
      arg0->p[i].clut = func_800AAC08(tex.cx, tex.cy);
    }
  }
  arg0->a.vx = pl->x >> 12;
  arg0->a.vy = (-pl->z) >> 12;
  arg0->a.vz = pl->y >> 12;
  arg0->b = arg0->a;
  arg0->b.vy -= func_80075D48(0xFC962, pl->unk64) >> 12;
  func_800A0F88(&arg0->mat, 0, 0x20);
  for (i = 0; i < 3; i++)
  {
    arg0->mat.m[i][i] = 0x1000;
  }
}
