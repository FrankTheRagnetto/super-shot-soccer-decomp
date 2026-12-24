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
void value_step_wrap(s32 *, s32 *, s32 *, s32 *);
void value_step_to_target(s32 *, s32 *, s32 *, u8);
int script_channel_run();
int sprite_draw_image();
int sprite_draw_line();
int sprite_draw_gline();
int sprite_draw_box();
int sprite_draw_text();
int sprite_draw_player_name();
int sprite_set_clear_color();
int script_frame_update(s32 arg0)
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
          script_channel_run(s);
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
        value_step_wrap(&e->a[0][0][0], &e->a[1][0][0], &e->a[2][0][0], &e->a[0][1][0]);
        value_step_wrap(&e->a[0][0][1], &e->a[1][0][1], &e->a[2][0][1], &e->a[0][1][1]);
      }
      else
      {
        flg[0] = e->flags & 1;
        flg[1] = (new_var = e)->flags & 2;
        for (j = 0; j < 2; j++)
        {
          value_step_to_target(&e->a[0][j][0], &e->a[1][j][0], &e->a[2][j][0], flg[j]);
          value_step_to_target(&e->a[0][j][1], &e->a[1][j][1], &e->a[2][j][1], flg[j]);
        }

      }
      flg[0] = e->flags & 0x10;
      flg[1] = e->flags & 0x20;
      for (j = 0; j < 2; j++)
      {
        value_step_to_target(&e->b[0][j][0], &e->b[1][j][0], &e->b[2][j][0], flg[j]);
        value_step_to_target(&e->b[0][j][1], &e->b[1][j][1], &e->b[2][j][1], flg[j]);
        value_step_to_target(&e->b[0][j][2], &e->b[1][j][2], &e->b[2][j][2], flg[j]);
      }

      value_step_to_target(&e->c[0][0], &e->c[1][0], &e->c[2][0], e->flags & 0x40);
      value_step_to_target(&e->c[0][1], &e->c[1][1], &e->c[2][1], e->flags & 0x40);
      e->bc += e->be;
    }
  }

  e = D_8010C7B8;
  for (i = 0; i < 200; i++, e++)
  {
    switch (e->type)
    {
      case 4:
        sprite_draw_image(e, 0, arg0);
        break;

      case 5:
        sprite_draw_image(e, 1, arg0);
        break;

      case 7:
        sprite_draw_line(e, arg0);
        break;

      case 8:
        sprite_draw_gline(e, arg0);
        break;

      case 9:
        sprite_draw_box(e, arg0);
        break;

      case 0x31:
        sprite_draw_text(e, arg0, 0);
        break;

      case 0x32:
        sprite_draw_text(e, arg0, 1);
        break;

      case 0x33:
        sprite_draw_text(e, arg0, 2);
        break;

      case 0x34:
        sprite_draw_player_name(e, arg0, 0);
        break;

      case 0x35:
        sprite_draw_player_name(e, arg0, 1);
        break;

      case 0x28:
        sprite_set_clear_color(e);
        break;

    }

  }

  return count;
}
