/* formation_zone_set - Chooses the formation shape both teams take for a situation (kick-off, free kick, zone of the pitch) and resets their tactics. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj
{
  u8 pad00[0x18];
  s32 x;
  s32 y;
  u8 pad20[0xCA - 0x20];
  u8 formation;
  u8 padCB[0x100 - 0xCB];
} Obj;
typedef struct 
{
  u8 a;
  u8 b;
  u8 pad[2];
  s32 c;
} Side;
typedef struct 
{
  s32 a;
  s32 b;
} Pair;
extern u16 D_800F0E94;
extern u16 D_800F1016;
extern u16 D_800F1072;
extern u8 D_800FB609;
extern Side D_800FB5A8;
extern Side D_800FB5D8;
extern u8 D_800FB608;
extern u8 D_800F7C70;
extern u8 D_800F0F42;
extern s32 D_800F7C68[2];
extern Obj D_800F7D28[24];
extern Pair *D_800FB60C;
extern Pair *D_800FB610;
extern u8 D_800F77AC;
extern s32 D_800FC230;
extern s32 D_800FC250;
void team_ai_plan_reset(void *, s32, s32, s32);
void formation_zone_set(s8 arg0, u8 arg1)
{
  s32 i;
  int new_var;
  D_800F0E94 = arg1;
  if (arg0 == 0)
  {
    D_800F1016 = arg1;
    D_800F1072 = arg1;
  }
  D_800FB609 = 0;
  D_800FB5A8.a = 1;
  D_800FB5D8.a = 1;
  D_800FB5A8.b = 0;
  D_800FB5D8.b = 0;
  D_800FB608 = D_800F7C70;
  D_800F7C68[1] = D_800F7D28[D_800F0F42].y;
  D_800F7C68[0] = D_800F7D28[D_800F0F42].x;
  if (D_800F7C70 == 0)
  {
    D_800FB5D8.c = D_800FB60C[D_800F1016].a;
    D_800FB5A8.c = D_800FB610[D_800F1072].b;
    D_800F77AC = 0;
  }
  else
  {
    D_800FB5D8.c = D_800FB610[D_800F1072].a;
    D_800FB5A8.c = D_800FB60C[D_800F1016].b;
    D_800F77AC = 0xB;
  }
  new_var = 0x3E;
  for (i = 21; i >= 0; i--)
  {
    D_800F7D28[i].formation = new_var;
  }

  team_ai_plan_reset(&D_800FC230, 1, 1, 1);
  team_ai_plan_reset(&D_800FC250, 0xC, 0, 1);
}
