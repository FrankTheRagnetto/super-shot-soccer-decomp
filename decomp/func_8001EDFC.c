/* player_model_draw - Draws one player in 3D: works out where each of his 15 body parts is from his current pose, draws them with his head and shadow, and notes where he is on screen. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 pad0; s32 pad4; s32 *base; s32 *list; s32 pad10; s32 pad14; } Model;
typedef struct {
  u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
  SVECTOR rot;
  SVECTOR rot2;
  s32 x; s32 y; s32 z;
  u8 pad24[0x84 - 0x24];
  s16 *unk84;
  u8 pad88[0x100 - 0x88];
} Obj;
extern VECTOR D_800D0C00;
extern SVECTOR D_800D0C10;
extern MATRIX D_800D0C18;
extern MATRIX D_800D0C38;
extern MATRIX D_800D0C58;
extern MATRIX D_800D0C78;
extern MATRIX D_800D0C98;
extern MATRIX D_800D0CB8;
extern MATRIX D_800D0CF8[];
extern MATRIX D_800D1048;
extern MATRIX D_800D1068;
extern VECTOR D_800DB2E4[];
extern s32 D_800E9628;
extern u8 D_800E974C;
extern u8 D_800E974D;
extern Model D_800E9870;
extern Model D_800E9888;
extern Model D_800E9990[];
extern u16 D_800ECD38[][3];
extern u8 D_800ECE78[][0x2000];
extern u8 D_800F0E9C;
extern u8 D_800F0EE4;
extern u8 D_800F0F40;
extern u8 D_800F0F41;
extern s32 D_800F0FA8;
extern u8 D_800F0FAC;
extern u8 D_800F0FAD;
extern s8 D_800F7851;
extern Obj D_800F7D28[];
extern s8 D_800FA5F8;
extern SVECTOR D_800FA660[][15];
extern VECTOR D_800FB128[];
extern VECTOR D_800FB298[];
extern s32 D_800FB4C0;
extern VECTOR D_800FB4D0;
extern u16 D_800FB4E0;
extern u16 D_800FB4E8;
extern u16 D_800FB4FC;
extern u16 D_800FB504;
extern u16 D_800FB50A;
extern s16 D_800FB50C;
extern VECTOR D_800FB510;
extern VECTOR D_800FB520;
extern MATRIX D_800FBE18;
int matrix_set_translation();
int matrix_compose_gte();
int matrix_position_get();
void point_project_to_screen();
int gte_set_matrix();
int RotMatrixYXZ_gte();
int RotMatrixZYX_gte();
void model_draw_all();
void model_draw_prims();
s32 *body_part_draw();
#define SP(n) ((void *)(0x1F800000 + (n)))

void player_model_draw(Obj *arg0, u8 arg1, Model *arg2, Model *arg3)
{
  VECTOR v;
  u8 *pkt;
  SVECTOR *r;
  s32 *list;
  s32 *base;
  s16 *p;
  VECTOR *q;

  v.vx = arg0->x >> 12;
  v.vy = 0;
  v.vz = arg0->y >> 12;
  pkt = D_800ECE78[D_800E9628];
  matrix_set_translation(&D_800D0C18, &v);
  v.vx = arg0->x >> 12;
  v.vz = arg0->y >> 12;
  v.vy = -arg0->z >> 12;
  matrix_set_translation(SP(0), &v);
  D_800FB4D0 = D_800FB128[arg1];
  matrix_set_translation(SP(0x20), &D_800DB2E4[0]);
  matrix_set_translation(SP(0x40), &D_800DB2E4[2]);
  matrix_set_translation(SP(0x60), &D_800DB2E4[3]);
  matrix_set_translation(SP(0xC0), &D_800DB2E4[6]);
  matrix_set_translation(SP(0x120), &D_800FB128[arg1]);
  matrix_set_translation(SP(0x140), &D_800DB2E4[10]);
  matrix_set_translation(SP(0x160), &D_800DB2E4[11]);
  matrix_set_translation(SP(0x180), &D_800DB2E4[12]);
  matrix_set_translation(SP(0x1A0), &D_800DB2E4[13]);
  matrix_set_translation(SP(0x1C0), &D_800DB2E4[14]);
  matrix_set_translation(SP(0x1E0), &D_800DB2E4[15]);
  matrix_set_translation(SP(0x80), &D_800DB2E4[4]);
  matrix_set_translation(SP(0xA0), &D_800DB2E4[5]);
  matrix_set_translation(SP(0xE0), &D_800DB2E4[7]);
  matrix_set_translation(SP(0x100), &D_800DB2E4[8]);
  RotMatrixYXZ_gte(&arg0->rot, SP(0));
  r = D_800FA660[arg1];
  RotMatrixZYX_gte(r++, SP(0x20));
  RotMatrixZYX_gte(r++, SP(0x40));
  RotMatrixZYX_gte(r++, SP(0x60));
  RotMatrixZYX_gte(r++, SP(0x80));
  RotMatrixZYX_gte(r++, SP(0xA0));
  RotMatrixZYX_gte(r++, SP(0xC0));
  RotMatrixZYX_gte(r++, SP(0xE0));
  RotMatrixZYX_gte(r++, SP(0x100));
  RotMatrixZYX_gte(r++, SP(0x120));
  RotMatrixZYX_gte(r++, SP(0x140));
  RotMatrixZYX_gte(r++, SP(0x160));
  RotMatrixZYX_gte(r++, SP(0x180));
  RotMatrixZYX_gte(r++, SP(0x1A0));
  RotMatrixZYX_gte(r++, SP(0x1C0));
  RotMatrixZYX_gte(r, SP(0x1E0));
  RotMatrixYXZ_gte(&arg0->rot2, &D_800D0CB8);
  matrix_compose_gte(&D_800FBE18, &D_800D0C18, SP(0x200));
  matrix_compose_gte(&D_800FBE18, SP(0x0), SP(0x0));
  matrix_compose_gte(SP(0x0), &D_800D0CF8[arg1], SP(0x0));
  matrix_compose_gte(SP(0x0), SP(0x120), SP(0x320));
  matrix_compose_gte(SP(0x320), SP(0x20), SP(0x220));
  matrix_compose_gte(SP(0x220), SP(0x40), SP(0x240));
  matrix_compose_gte(SP(0x240), &D_800D0CB8, SP(0x240));
  matrix_compose_gte(SP(0x220), SP(0x60), SP(0x260));
  matrix_compose_gte(SP(0x260), SP(0x80), SP(0x280));
  matrix_compose_gte(SP(0x280), SP(0xA0), SP(0x2A0));
  matrix_compose_gte(SP(0x220), SP(0xC0), SP(0x2C0));
  matrix_compose_gte(SP(0x2C0), SP(0xE0), SP(0x2E0));
  matrix_compose_gte(SP(0x2E0), SP(0x100), SP(0x300));
  matrix_compose_gte(SP(0x320), SP(0x140), SP(0x340));
  matrix_compose_gte(SP(0x340), SP(0x160), SP(0x360));
  matrix_compose_gte(SP(0x360), SP(0x180), SP(0x380));
  matrix_compose_gte(SP(0x320), SP(0x1A0), SP(0x3A0));
  matrix_compose_gte(SP(0x3A0), SP(0x1C0), SP(0x3C0));
  matrix_compose_gte(SP(0x3C0), SP(0x1E0), SP(0x3E0));
  matrix_position_get(SP(0x220), &D_800FB4C0);
  point_project_to_screen(&D_800FB4C0, D_800ECD38[arg1], D_800F0FA8);
  if (D_800F7851 == 0)
  {
    q = &D_800FB298[arg1];
    p = arg0->unk84;
    *p = ((D_800FB128[arg1].vy * D_800FB50C) >> 8) - D_800FB50A;
    p += 4;
    *p = q->vx >> 12;
    p += 2;
    *p = q->vy >> 12;
    p += 2;
    *p = q->vz >> 12;
    p += 2;
    *p = q->pad >> 12;
  }
  gte_set_matrix(SP(0x200));
  model_draw_all(pkt, D_800E9628, arg3->base, 0xB);
  if (!(arg0->flags & 0x400))
  {
    arg2++;
    list = arg2->list;
    base = arg2->base;
    gte_set_matrix(SP(0x220));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x260));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x280));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x2A0));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x2C0));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x2E0));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x300));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x320));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x340));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x360));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x380));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x3A0));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x3C0));
    list = body_part_draw(arg2++, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x3E0));
    body_part_draw(arg2, pkt, D_800E9628, list, base);
    gte_set_matrix(SP(0x240));
    arg2 = &D_800E9990[arg1];
    body_part_draw(arg2, pkt, D_800E9628, arg2->list, arg2->base);
  }
  if (arg1 == D_800E974C)
  {
    matrix_compose_gte(SP(0), &D_800D1068, SP(0x40));
    matrix_position_get(SP(0x40), &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB4FC, D_800F0FA8);
  }
  if (arg1 == D_800F0E9C)
  {
    matrix_compose_gte(SP(0), &D_800D1068, SP(0x40));
    matrix_position_get(SP(0x40), &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB4E0, D_800F0FA8);
  }
  if (arg1 == D_800E974D)
  {
    matrix_compose_gte(SP(0), &D_800D1068, SP(0x40));
    matrix_position_get(SP(0x40), &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB504, D_800F0FA8);
  }
  if (arg1 == D_800F0EE4)
  {
    matrix_compose_gte(SP(0), &D_800D1068, SP(0x40));
    matrix_position_get(SP(0x40), &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB4E8, D_800F0FA8);
  }
  if (arg1 == 0x16)
  {
    if (D_800FA5F8 > 0)
    {
      matrix_set_translation(SP(0x240), &D_800D0C00);
      RotMatrixZYX_gte(&D_800D0C10, SP(0x240));
      matrix_compose_gte(SP(0x2A0), SP(0x240), SP(0x2A0));
      gte_set_matrix(SP(0x2A0));
      if (D_800FA5F8 == 1)
        model_draw_prims(&D_800E9870, pkt, D_800E9628, 0xB);
      else
        model_draw_prims(&D_800E9888, pkt, D_800E9628, 0xB);
    }
  }
  if (arg1 == D_800F0F41)
  {
    matrix_set_translation(SP(0), &v);
    RotMatrixYXZ_gte(&arg0->rot, SP(0));
    matrix_compose_gte(SP(0x0), &D_800D0CF8[arg1], SP(0x0));
    matrix_compose_gte(SP(0x0), SP(0x120), SP(0x320));
    matrix_compose_gte(SP(0x320), SP(0x20), SP(0x220));
    if (D_800F0F40 < 2)
    {
      matrix_compose_gte(SP(0x220), SP(0x60), SP(0x260));
      matrix_compose_gte(SP(0x260), SP(0x80), SP(0x280));
      matrix_compose_gte(SP(0x280), SP(0xA0), SP(0x2A0));
      matrix_compose_gte(SP(0x2A0), &D_800D0C58, SP(0x120));
    }
    else
    {
      matrix_compose_gte(SP(0x220), SP(0xC0), SP(0x2C0));
      matrix_compose_gte(SP(0x2C0), SP(0xE0), SP(0x2E0));
      matrix_compose_gte(SP(0x2E0), SP(0x100), SP(0x300));
      matrix_compose_gte(SP(0x300), &D_800D0C38, SP(0x120));
    }
    matrix_position_get(SP(0x120), &D_800FB510);
    if (!(D_800F0F40 & 1))
    {
      D_800F7D28[23].x = D_800FB510.vx;
      D_800F7D28[23].y = D_800FB510.vz;
      D_800F7D28[23].z = -D_800FB510.vy;
    }
  }
  if (arg1 == D_800F0FAD)
  {
    matrix_set_translation(SP(0), &v);
    RotMatrixYXZ_gte(&arg0->rot, SP(0));
    matrix_compose_gte(SP(0x0), &D_800D0CF8[arg1], SP(0x0));
    matrix_compose_gte(&D_800D1048, SP(0x0), SP(0x20));
    matrix_compose_gte(SP(0x20), SP(0x120), SP(0x320));
    if (D_800F0FAC < 2)
    {
      matrix_compose_gte(SP(0x320), SP(0x140), SP(0x340));
      matrix_compose_gte(SP(0x340), SP(0x160), SP(0x360));
      matrix_compose_gte(SP(0x360), SP(0x180), SP(0x380));
      matrix_compose_gte(SP(0x380), &D_800D0C98, SP(0x0));
    }
    else
    {
      matrix_compose_gte(SP(0x320), SP(0x1A0), SP(0x3A0));
      matrix_compose_gte(SP(0x3A0), SP(0x1C0), SP(0x3C0));
      matrix_compose_gte(SP(0x3C0), SP(0x1E0), SP(0x3E0));
      matrix_compose_gte(SP(0x3E0), &D_800D0C78, SP(0x0));
    }
    matrix_position_get(SP(0x0), &D_800FB520);
    if (!(D_800F0FAC & 1))
    {
      D_800F7D28[23].x = D_800FB520.vx;
      D_800F7D28[23].y = D_800FB520.vz;
      D_800F7D28[23].z = D_800FB520.vy;
    }
  }
}
