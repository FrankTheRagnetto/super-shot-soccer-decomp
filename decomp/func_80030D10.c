/* opponent_can_be_held_off - Tells whether the ball carrier may shoulder a nearby opponent away: not if that opponent is in a sliding tackle or his team has one particular special move running. (name and description are a best reading, not yet confirmed) */

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  char pad[0x6E];
  u16 s6E;
  char pad2[0x100 - 0x70];
} Pl;
typedef struct 
{
  u8 a;
  u8 b;
  u8 c;
} T3;
extern Pl D_800F7D28[];
extern T3 D_800FC374[];
s32 opponent_can_be_held_off(u16 a)
{
  Pl *p;
  s32 t;
  int new_var;
  ;
  if (((u32) ((0xFFFE & (&D_800F7D28[a])->s6E) - 0xDE)) >= 3)
  {
    t = (a < 11) ^ (new_var = 1);
    return D_800FC374[t].a != 0x16;
  }
  return 0;
}
