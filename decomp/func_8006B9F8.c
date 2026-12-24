/* fx18_wake_init - Prepares the two long strips that trail on both sides of the curling special shot (kind 18): gets their pictures ready, empties the path memory and sets the start frame. */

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
  POLY_FT4 p[2][2][10];
  MATRIX mat;
  u8 pad678[0x82E - 0x678];
  s16 unk82E;
  u8 unk830;
  u8 unk831;
} Obj6B9F8;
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
  u16 v[7];
} Tbl5224;
typedef struct 
{
  u8 pad[0x14];
} Tbl5CC8;
extern Tbl5224 D_800D5224[];
extern Tbl5CC8 D_800D5CC8[];
int func_80059E9C();
int func_800AACD8();
void func_800AAC88();
int func_800AABC8();
int func_800AAC08();
int func_800A0F88();
void func_8006B9F8(Obj6B9F8 *arg0, u16 arg1, u8 arg2, u8 arg3)
{
  TexInfo tex;
  s32 i;
  s32 k;
  Tbl5224 *d;
  s32 j;
  d = &D_800D5224[arg2];
  func_80059E9C(&tex, &D_800D5CC8[d->v[5]], arg3);
  for (i = 0; i < 2; i++)
  {
    for (j = 0; j < 2; j++)
    {
      for (k = 0; k < 10; k++)
      {
        func_800AACD8(&arg0->p[i][j][k]);
        func_800AAC88(&arg0->p[i][j][k], 1);
        arg0->p[i][j][k].r0 = (arg0->p[i][j][k].g0 = (arg0->p[i][j][k].b0 = 0xFF));
        arg0->p[i][j][k].u0 = (arg0->p[i][j][k].u1 = (tex.u + tex.w) - 1);
        arg0->p[i][j][k].u2 = (arg0->p[i][j][k].u3 = tex.u);
        arg0->p[i][j][k].v0 = (arg0->p[i][j][k].v2 = (tex.v + tex.h) - 1);
        arg0->p[i][j][k].v1 = (arg0->p[i][j][k].v3 = tex.v);
        if (arg3 == 1)
        {
          arg0->p[i][j][k].tpage = func_800AABC8(tex.mode & 3, 1, 0x300, 0x100);
          arg0->p[i][j][k].clut = func_800AAC08(tex.cx, tex.cy);
        }
        else
        {
          arg0->p[i][j][k].tpage = func_800AABC8(tex.mode & 3, 1, 0x340, 0x100);
          arg0->p[i][j][k].clut = func_800AAC08(tex.cx, tex.cy);
        }
      }

    }

  }

  func_800A0F88(&arg0->mat, 0, 0x20);
  for (i = 0; i < 3; i++)
  {
    arg0->mat.m[i][i] = 0x1000;
  }

  arg0->unk831 = i * 0;
  arg0->unk830 = 0;
  arg0->unk82E = arg1;
}
