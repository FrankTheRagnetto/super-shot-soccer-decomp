/* goal_scene_draw - Draws the goal scene's 3D model each frame: four flying pieces, each followed by three copies that trail behind it, plus the two side pieces. */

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
typedef struct GsCOORDINATE2
{
  u32 flg;
  MATRIX coord;
  MATRIX workm;
  void *param;
  struct GsCOORDINATE2 *super;
  struct GsCOORDINATE2 *sub;
} GsCOORDINATE2;
typedef struct 
{
  u32 attribute;
  GsCOORDINATE2 *coord2;
  u32 *tmd;
  u32 id;
  u32 pad;
} GsDOBJ2;
typedef struct 
{
  u32 length;
  void *org;
  u32 offset;
  u32 point;
  void *tag;
} GsOT;
typedef struct 
{
  s32 pad;
  s32 x;
  s32 y;
  s32 z;
  u8 rest[0x28 - 0x10];
} Src28;
typedef struct 
{
  u8 b[8];
} Ent8;
extern s32 D_800E9628;
extern GsOT D_800ECDD0[];
extern GsDOBJ2 D_80102CB8[];
extern GsCOORDINATE2 D_80102E40;
extern Ent8 D_80102E90;
extern MATRIX D_80102E98;
extern GsCOORDINATE2 D_80102EB8[];
extern Ent8 D_80103458[];
extern s8 D_801034E8;
extern Src28 D_801046D0[];
void func_8008B43C(void *, void *);
int func_800ACA88();
int func_800AD848();
int func_800AC028();
int func_800ABFF8();
int func_800AE4D8();
void func_8008BD8C(void)
{
  MATRIX ls;
  MATRIX lw;
  int new_var;
  s32 i;
  GsDOBJ2 *o;
  if (D_801034E8 == 0)
  {
    for (i = 0; i < 4; i++)
    {
      D_80102EB8[i + 12].coord = D_80102EB8[i + 8].coord;
      D_80102EB8[i + 8].coord = D_80102EB8[i + 4].coord;
      ((D_80102EB8 + i) + 4)->coord = D_80102EB8[i].coord;
    }

    for (i = 0; i < 4; i++)
    {
      D_80102EB8[i].coord.t[0] = D_801046D0[i].x >> 12;
      D_80102EB8[i].coord.t[1] = D_801046D0[i].y >> 12;
      D_80102EB8[i].coord.t[2] = D_801046D0[i].z >> 12;
    }

  }
  func_8008B43C(&D_80102E90, &D_80102E40);
  for (i = 0; i < 16; i++)
  {
    func_8008B43C(&D_80103458[i], &D_80102EB8[i]);
  }

  for (i = 16; i < 18; i++)
  {
    func_8008B43C(&D_80103458[i], &D_80102EB8[i]);
  }

  func_800ACA88(&D_80102E98);
  o = D_80102CB8;
  for (i = 0; i < 16; i++)
  {
    func_800AD848(o->coord2, &lw, &ls);
    func_800AC028(&lw);
    func_800ABFF8(&ls);
    func_800AE4D8(o, &D_800ECDD0[D_800E9628], 11, 0x1F800000);
    o++;
  }

  o = &D_80102CB8[16];
  for (i = 0; i < 2; i++)
  {
    func_800AD848(o->coord2, &lw, &ls);
    func_800AC028(&lw);
    new_var = 0x1F800000;
    func_800ABFF8(&ls);
    func_800AE4D8(o, &D_800ECDD0[D_800E9628], 11, new_var);
    o++;
  }

}
