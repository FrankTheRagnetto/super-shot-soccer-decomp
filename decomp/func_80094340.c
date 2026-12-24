/* script_frame_update - Runs one frame of the 2D screen animation system: advances its 9 script channels, moves, recolours and resizes the 200 screen objects, and draws them; it tells how many channels are still running. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  u8 type;
  u8 flags;
  u8 pad2[6];
  s32 a[3][2][2];
  u8 pad38[0x20];
  s32 b[3][2][3];
  s32 padA0;
  s32 c[3][2];
  s16 bc;
  s16 be;
  u8 padC0[8];
} Obj;
typedef struct 
{
  u8 flags;
  u8 timer;
  u8 pad[0x2E];
} Snd;
extern Obj D_8010C7B8[];
extern Snd D_80116400[];
extern u16 D_801165B2;
void func_800942CC(s32 *, s32 *, s32 *, s32 *);
void func_80095DB0(s32 *, s32 *, s32 *, u8);
int func_80094870();
int func_80095E48();
int func_80095FC8();
int func_80096074();
int func_80096150();
int func_800961FC();
int func_80096298();
int func_8009635C();
int func_80094340(s32 arg0)
{
  u8 flg[2];
  Obj *new_var;
  s32 i;
  s32 j;
  s32 count;
  Snd *s;
  Obj *e;
  D_801165B2 = (count = 0);
  s = D_80116400;
  for (i = 0; i < 9; i++, s++)
  {
    if (s->flags & 0x80)
    {
      if (s->timer != 0)
      {
        if ((--s->timer) == 0)
        {
          func_80094870(s);
        }
      }
      count++;
    }
  }

  e = D_8010C7B8;
  for (i = 0; i < 200; i++, e++)
  {
    if (e->type != 0)
    {
      if (e->flags & 4)
      {
        func_800942CC(&e->a[0][0][0], &e->a[1][0][0], &e->a[2][0][0], &e->a[0][1][0]);
        func_800942CC(&e->a[0][0][1], &e->a[1][0][1], &e->a[2][0][1], &e->a[0][1][1]);
      }
      else
      {
        flg[0] = e->flags & 1;
        flg[1] = (new_var = e)->flags & 2;
        for (j = 0; j < 2; j++)
        {
          func_80095DB0(&e->a[0][j][0], &e->a[1][j][0], &e->a[2][j][0], flg[j]);
          func_80095DB0(&e->a[0][j][1], &e->a[1][j][1], &e->a[2][j][1], flg[j]);
        }

      }
      flg[0] = e->flags & 0x10;
      flg[1] = e->flags & 0x20;
      for (j = 0; j < 2; j++)
      {
        func_80095DB0(&e->b[0][j][0], &e->b[1][j][0], &e->b[2][j][0], flg[j]);
        func_80095DB0(&e->b[0][j][1], &e->b[1][j][1], &e->b[2][j][1], flg[j]);
        func_80095DB0(&e->b[0][j][2], &e->b[1][j][2], &e->b[2][j][2], flg[j]);
      }

      func_80095DB0(&e->c[0][0], &e->c[1][0], &e->c[2][0], e->flags & 0x40);
      func_80095DB0(&e->c[0][1], &e->c[1][1], &e->c[2][1], e->flags & 0x40);
      e->bc += e->be;
    }
  }

  e = D_8010C7B8;
  for (i = 0; i < 200; i++, e++)
  {
    switch (e->type)
    {
      case 4:
        func_80095E48(e, 0, arg0);
        break;

      case 5:
        func_80095E48(e, 1, arg0);
        break;

      case 7:
        func_80095FC8(e, arg0);
        break;

      case 8:
        func_80096074(e, arg0);
        break;

      case 9:
        func_80096150(e, arg0);
        break;

      case 0x31:
        func_800961FC(e, arg0, 0);
        break;

      case 0x32:
        func_800961FC(e, arg0, 1);
        break;

      case 0x33:
        func_800961FC(e, arg0, 2);
        break;

      case 0x34:
        func_80096298(e, arg0, 0);
        break;

      case 0x35:
        func_80096298(e, arg0, 1);
        break;

      case 0x28:
        func_8009635C(e);
        break;

    }

  }

  return count;
}
