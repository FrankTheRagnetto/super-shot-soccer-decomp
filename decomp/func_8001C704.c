/* player_anim_start - Starts a new body animation on a player (or other character) with a given speed, blend time and start frame, optionally mirrored, so every move and pose in the game can play. */

typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct 
{
  char pad[0x6E];
  u16 anim;
  u8 fl;
  u8 b71;
  union 
  {
    s16 s;
    u8 b[2];
  } u72;
  u16 a74;
  u16 prev;
  u8 b78;
  u8 b79;
  u8 b7A;
  char pad7B[3];
  s16 s7E;
  char pad80[8];
  u8 *p88;
} O;
extern u8 *D_800F9528;
void player_anim_start(O *arg0, u8 arg1, u16 arg2, u16 arg3, s16 arg4, u8 arg5)
{
  u8 *p;
  if (arg2 >= 0x200)
  {
    arg2 = 0xFA;
  }
  arg0->b79 = 0;
  arg2 = (arg5 & 1) ^ arg2;
  arg0->b78 = arg0->u72.b[1];
  arg0->u72.s = (arg5 & 0xFE) << 7;
  arg0->b7A = 0;
  arg0->prev = arg0->anim;
  arg0->anim = arg2;
  arg0->a74 = arg3;
  arg0->s7E = arg4;
  p = D_800F9528 + ((s32 *) D_800F9528)[arg2 >> 1];
  arg0->b71 = *(p++);
  arg0->fl = (*(p++)) | 0x10;
  if (arg2 & 1)
  {
    arg0->fl |= 0x20;
  }
  arg0->p88 = p;
}
