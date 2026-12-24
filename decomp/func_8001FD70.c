/* player_screen_pos_update - For a player who is not being drawn, only works out where he is on the screen, and where the marker over him goes if he is a controlled or marked player. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  s32 vx;
  s32 vy;
  s32 vz;
  s32 pad;
} VECTOR;
typedef struct Obj
{
  u16 flags;
  u8 unk02;
  u8 action;
  s16 heading;
  s16 spin;
  s16 rot[4];
  s16 rot2[4];
  s32 x;
  s32 y;
  s32 z;
} Obj;
extern u16 D_800D0CB8;
extern u16 D_800D0CF8[][16];
extern u16 D_800D1068;
extern u16 D_800ECD38[][3];
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800F0E9C;
extern u8 D_800F0EE4;
extern s32 D_800F0FA8;
extern u16 D_800FA660[][60];
extern VECTOR D_800FB128[];
extern s32 D_800FB4C0;
extern VECTOR D_800FB4D0;
extern u16 D_800FB4E0;
extern u16 D_800FB4E8;
extern u16 D_800FB4FC;
extern u16 D_800FB504;
extern u16 D_800FBE18;
int matrix_set_translation();
int matrix_compose_gte();
int matrix_position_get();
void point_project_to_screen();
int RotMatrixYXZ_gte();
int RotMatrixZYX_gte();
int RotMatrix_gte();
void player_screen_pos_update(Obj *arg0, u8 arg1)
{
  VECTOR v;
  if (1)
  {
    v.vx = arg0->x >> 12;
    v.vy = (-arg0->z) >> 12;
  }
  v.vz = arg0->y >> 12;
  matrix_set_translation((void *) 0x1F800000, &v);
  D_800FB4D0 = D_800FB128[arg1];
  matrix_set_translation((void *) 0x1F800020, &D_800FB4D0);
  RotMatrixYXZ_gte(arg0->rot, (void *) 0x1F800000);
  RotMatrixZYX_gte(D_800FA660[arg1], (void *) 0x1F800020);
  RotMatrix_gte(arg0->rot2, &D_800D0CB8);
  matrix_compose_gte(&D_800FBE18, (void *) 0x1F800000, (void *) 0x1F800000);
  matrix_compose_gte((void *) 0x1F800000, D_800D0CF8[arg1], (void *) 0x1F800000);
  matrix_compose_gte((void *) 0x1F800000, (void *) 0x1F800020, (void *) 0x1F800220);
  matrix_position_get((void *) 0x1F800220, &D_800FB4C0);
  point_project_to_screen(&D_800FB4C0, D_800ECD38[arg1], D_800F0FA8);
  if (arg1 == D_800E974C)
  {
    matrix_compose_gte((void *) 0x1F800000, &D_800D1068, (void *) 0x1F800040);
    matrix_position_get((void *) 0x1F800040, &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB4FC, D_800F0FA8);
  }
  if (arg1 == D_800F0E9C)
  {
    matrix_compose_gte((void *) 0x1F800000, &D_800D1068, (void *) 0x1F800040);
    matrix_position_get((void *) 0x1F800040, &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB4E0, D_800F0FA8);
  }
  if (arg1 == D_800E974D)
  {
    matrix_compose_gte((void *) 0x1F800000, &D_800D1068, (void *) 0x1F800040);
    matrix_position_get((void *) 0x1F800040, &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB504, D_800F0FA8);
  }
  if (arg1 == D_800F0EE4)
  {
    matrix_compose_gte((void *) 0x1F800000, &D_800D1068, (void *) 0x1F800040);
    matrix_position_get((void *) 0x1F800040, &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &D_800FB4E8, D_800F0FA8);
  }
}
