/* script_channel_run - Carries out the commands of one 2D screen animation channel until it has to wait or ends: creates, hides, moves, colours and scales pictures and texts, plays sounds and starts other channels. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct { s32 x, y; } V2;
typedef struct { s32 vx, vy, vz; } V3;
typedef struct {
  u8 type; u8 flags; u16 unk02;
  s32 attr;
  V2 pos[2];
  V2 vel[2];
  V2 dst[2];
  s32 w; s32 h;
  u8 pad40[0x50 - 0x40];
  u16 unk50; u8 unk52; u8 unk53; u16 unk54; u16 unk56;
  V3 col[2];
  V3 dcol[2];
  V3 tcol[2];
  s16 cx; s16 cy;
  s32 sx; s32 sy;
  s32 dsx; s32 dsy;
  s32 tsx; s32 tsy;
  u16 unkBC; u16 unkBE;
  u16 *unkC0;
  u8 saved; u8 padC5[3];
} Spr;
typedef struct {
  u8 state; u8 timer; u8 depth; u8 cnt[8];
  u16 *pc;
  u16 *stack[8];
} Script;
extern u16 D_800E971C;
extern u8 D_800E977E;
extern u16 D_800F0E8E;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
extern u8 D_800F790A[];
extern u8 D_800F9AD8[];
extern Spr D_8010C7B8[];
extern s32 D_801163F8[];
extern u32 D_801165D4;
extern u8 D_801165D9;
void fatal_error();
void sfx_play(s32);
void script_channel_start(u8, s32);
void script_channel_stop(s32);
void color_to_vector(V3 *, u16 *);
void script_pen_pos_take(u16 *, V2 *);
s32 score_digit_get(u16, s32);
void sprite_set_frame(u16, Spr *);
void script_cmd_unused_flag(Spr *, u8);
void sprite_obj_clear(Spr *, s32);
s32 fixed_mul(s32, s32);
s32 ratan2_v4(s32, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
#define S12() (*(s16 *)pc++ << 12)

void script_channel_run(Script *s)
{
  V3 c;
  Spr *o;
  u16 *pc;
  u8 op;
  u8 id;
  u8 n;
  u8 k;
  u8 dep;
  u16 w;
  u16 i;
  u16 d;
  s32 q;
  s32 p;
  s32 dx;
  s32 dy;
  s32 spd;
  s16 ang;
  u32 adr;
  s32 go;

  go = 1;
  pc = s->pc;
  while (go == 1)
  {
    w = *pc++;
    op = w;
    id = w >> 8;
    if (id == 0xFF)
      id = D_801165D9;
    if (id == 0xFE)
      id = D_801165D9++;
    o = &D_8010C7B8[id];
    switch (op)
    {
    case 0:
      if (o->type != 0)
      o->saved = o->type;
      o->type = op;
      break;
    case 1:
      n = *pc++;
      for (i = 0; i < n - id + 1; o++, i++)
      {
      if (o->type != 0)
      o->saved = o->type;
      o->type = 0;
      }
      break;
    case 2:
      o->type = o->saved;
      break;
    case 3:
      n = *pc++;
      for (i = 0; i < n - id + 1; i++, o++)
      {
      o->type = o->saved;
      }
      break;
    case 4:
      sprite_obj_clear(o, 0);
      o->type = op;
      dx = (*pc & 0xFF00) << 16; o->attr = dx | 0x8000040;
      o->unk02 = (u8)*pc++;
      script_pen_pos_take(pc, &o->pos[0]);
      pc += 2;
      o->w = S12();
      o->h = S12();
      o->unk50 = *pc++;
      o->unk52 = *pc;
      o->unk53 = *pc++ >> 8;
      o->unk54 = *pc++;
      o->unk56 = *pc++;
      break;
    case 6:
      if (D_801165D4 == 0)
      fatal_error(0x53, 0x14);
      sprite_obj_clear(o, 0);
      o->type = 4;
      o->unk02 = (u8)*pc++;
      script_pen_pos_take(pc, &o->pos[0]);
      pc += 2;
      sprite_set_frame(*pc++, o);
      break;
    case 7:
    case 8:
      sprite_obj_clear(o, 0);
      o->type = op;
      o->attr = 0;
      o->unk02 = (u8)*pc++;
      o->pos[0].x = S12();
      o->pos[0].y = S12();
      o->pos[1].x = S12();
      o->pos[1].y = S12();
      color_to_vector(&o->col[0], pc);
      pc += 2;
      if (op == 8)
      {
      color_to_vector(&o->col[1], pc);
      pc += 2;
      }
      break;
    case 9:
      sprite_obj_clear(o, 0);
      o->type = op;
      o->attr = 0;
      o->unk02 = *pc++;
      script_pen_pos_take(pc, &o->pos[0]);
      pc += 2;
      o->pos[1].x = S12();
      o->pos[1].y = S12();
      color_to_vector(&o->col[0], pc);
      pc += 2;
      break;
    case 10:
    case 14:
      k = op != 10;
      o->attr &= ~0x40;
      color_to_vector(&o->col[k], pc);
      pc += 2;
      o->flags &= 0xEF;
      o->dcol[k].vx = o->dcol[k].vy = o->dcol[k].vz = 0;
      break;
    case 11:
    case 15:
      k = op != 11;
      color_to_vector(&c, pc);
      pc++;
      n = *pc++ >> 8;
      for (i = 0; i < n - id + 1; i++, o++)
      {
      o->attr &= ~0x40;
      o->col[k].vx = c.vx;
      o->col[k].vy = c.vy;
      o->col[k].vz = c.vz;
      o->dcol[k].vx = o->dcol[k].vy = o->dcol[k].vz = 0;
      }
      break;
    case 12:
    case 16:
      k = op != 12;
      color_to_vector(&c, pc);
      pc++;
      d = *pc++ >> 8;
      o->attr &= ~0x40;
      o->flags |= 0x10;
      o->tcol[k].vx = c.vx;
      o->tcol[k].vy = c.vy;
      o->tcol[k].vz = c.vz;
      o->dcol[k].vx = (c.vx - o->col[k].vx) / d;
      o->dcol[k].vy = (c.vy - o->col[k].vy) / d;
      o->dcol[k].vz = (c.vz - o->col[k].vz) / d;
      break;
    case 13:
      k = op != 13;
      n = *pc++;
      color_to_vector(&c, pc);
      pc++;
      d = *pc++ >> 8;
      for (i = 0; i < n - id + 1; o++, i++)
      {
      o->attr &= ~0x40;
      o->flags |= 0x10;
      o->tcol[k].vx = c.vx;
      o->tcol[k].vy = c.vy;
      o->tcol[k].vz = c.vz;
      o->dcol[k].vx = (c.vx - o->col[k].vx) / d;
      o->dcol[k].vy = (c.vy - o->col[k].vy) / d;
      o->dcol[k].vz = (c.vz - o->col[k].vz) / d;
      }
      break;
    case 18:
      dx = o->attr & 0xFFFFFFF; dx |= *pc++ << 28; o->attr = dx;
      break;
    case 19:
    case 21:
      if (o->type == 4 || o->type == 5)
      {
      o->type = 5;
      o->attr &= 0xF7FFFFFF;
      o->cx = (o->w / 2) >> 12;
      o->cy = (o->h / 2) >> 12;
      if (op == 19)
      o->unkBC = *pc;
      else
      o->unkBE = *pc;
      }
      pc++;
      break;
    case 23:
      if (o->type == 4 || o->type == 5)
      {
      o->type = 5;
      o->attr &= 0xF7FFFFFF;
      o->cx = (o->w / 2) >> 12;
      o->cy = (o->h / 2) >> 12;
      o->dsx = o->dsy = 0;
      }
      o->sx = S12() / 100;
      o->sy = S12() / 100;
      break;
    case 24:
      n = *pc++;
      p = S12() / 100;
      q = S12() / 100;
      for (i = 0; i < n - id + 1; o++, i++)
      {
      if (o->type == 4 || o->type == 5)
      {
      o->type = 5;
      o->attr &= 0xF7FFFFFF;
      o->cx = (o->w / 2) >> 12;
      o->cy = (o->h / 2) >> 12;
      o->dsx = o->dsy = 0;
      }
      o->sx = p;
      o->sy = q;
      }
      break;
    case 25:
      if (o->type == 4 || o->type == 5)
      {
      o->type = 5;
      o->attr &= 0xF7FFFFFF;
      }
      d = (u8)*pc++;
      o->tsx = S12() / 100;
      o->tsy = S12() / 100;
      o->dsx = (o->tsx - o->sx) / d;
      o->dsy = (o->tsy - o->sy) / d;
      o->flags |= 0x40;
      break;
    case 26:
      n = *pc++;
      p = S12() / 100;
      q = S12() / 100;
      d = 10;
      for (i = 0; i < n - id + 1; i++, o++)
      {
      if (o->type == 4 || o->type == 5)
      {
      o->type = 5;
      o->attr &= 0xF7FFFFFF;
      }
      o->tsx = p;
      o->tsy = q;
      o->dsx = (p - o->sx) / d;
      o->dsy = (q - o->sy) / d;
      o->flags |= 0x40;
      }
      break;
    case 27:
      p = *pc++;
      q = *pc++;
      o->cx = p;
      o->cy = q;
      break;
    case 28:
      o->type = 5;
      {
      u32 t = (u8)*pc++ << 16;
      o->attr = (o->attr & 0xF73FFFFF) | t;
      }
      break;
    case 30:
      o->pos[1].x = S12();
      o->pos[1].y = S12();
      break;
    case 31:
      o->pos[0].x += S12();
      o->pos[0].y += S12();
      break;
    case 32:
      o->pos[1].x += S12();
      o->pos[1].y += S12();
      break;
    case 33:
      o->flags &= 0xFE;
      dx = S12();
      dy = S12();
      if (dx != 0x7FFF000)
      o->vel[0].x = dx / 100;
      if (dy != 0x7FFF000)
      o->vel[0].y = dy / 100;
      break;
    case 34:
      o->flags &= 0xFD;
      dx = S12();
      dy = S12();
      if (dx != 0x7FFF000)
      o->vel[1].x = dx / 100;
      if (dy != 0x7FFF000)
      o->vel[1].y = dy / 100;
      break;
    case 35:
    case 36:
      if (op == 35)
      o->flags |= 1;
      else
      o->flags |= 2;
      n = op - 35;
      p = S12();
      q = S12();
      d = *pc++;
      o->dst[n].x = p;
      o->dst[n].y = q;
      dx = (p - o->pos[n].x) / d;
      dy = (q - o->pos[n].y) / d;
      if (p == 0x7FFF000)
      dx = 0;
      if (q == 0x7FFF000)
      dy = 0;
      o->vel[n].x = dx;
      o->vel[n].y = dy;
      break;
    case 37:
    case 38:
      if (op == 37)
      o->flags |= 1;
      else
      o->flags |= 2;
      n = op - 37;
      p = S12();
      q = S12();
      spd = S12() / 100;
      o->dst[n].x = p;
      o->dst[n].y = q;
      dx = p - o->pos[n].x;
      dy = q - o->pos[n].y;
      if (p == 0x7FFF000)
      dx = 0;
      if (q == 0x7FFF000)
      dy = 0;
      ang = ratan2_v4(dx, dy);
      o->vel[n].x = fixed_mul(rsin(ang), spd);
      o->vel[n].y = fixed_mul(rcos_v3(ang), spd);
      break;
    case 39:
      o->flags |= 4;
      p = S12();
      q = S12();
      o->dst[0].x = p;
      o->dst[0].y = q;
      p = S12();
      q = S12();
      o->pos[1].x = p;
      o->pos[1].y = q;
      break;
    case 40:
      sprite_obj_clear(o, 0);
      o->type = op;
      color_to_vector(&o->col[0], pc);
      pc += 2;
      break;
    case 41:
      D_800F790A[0] = id;
      D_800F790A[1] = *pc;
      D_800F790A[2] = *pc++ >> 8;
      break;
    case 42:
      D_800E977E = 1;
      break;
    case 43:
      D_800E977E = 0;
      break;
    case 44:
      sfx_play(id);
      break;
    case 45:
      D_801163F8[0] = S12();
      D_801163F8[1] = S12();
      break;
    case 46:
      D_801163F8[0] += S12();
      D_801163F8[1] += S12();
      break;
    case 63:
      n = *pc;
      if (n == 0xF)
      break;
      script_cmd_unused_flag(o, n);
    case 64:
      pc++;
      break;
    case 65:
      adr = 0x80000000;
      adr = (id << 16) | adr;
      adr |= *pc++;
      D_801165D4 = adr;
      break;
    case 47:
      D_801165D9 = id;
      break;
    case 48:
      {
      s32 t = D_801165D9;
      t += id;
      D_801165D9 = t;
      }
      break;
    case 49:
    case 50:
    case 51:
      sprite_obj_clear(o, 0x80000);
      o->type = op;
      o->unk02 = (u8)*pc++;
      o->unkC0 = pc;
      pc += (*pc >> 9) + 1;
      o->pos[0].x = S12();
      o->pos[0].y = S12();
      break;
    case 52:
    case 53:
      sprite_obj_clear(o, 0x80000);
      o->type = op;
      o->unk02 = (u8)*pc;
      o->unk50 = *pc++ >> 8;
      o->unkC0 = pc;
      o->pos[0].x = S12();
      o->pos[0].y = S12();
      break;
    case 29:
      o->pos[0].x = S12();
      o->pos[0].y = S12();
      break;
    case 54:
      dep = s->depth;
      if (dep >= 8)
      fatal_error(0x53, 0x16);
      adr = 0x80000000;
      adr = (id << 16) | adr;
      adr |= *pc++;
      s->stack[dep] = pc;
      s->depth = dep + 1;
      pc = (u16 *)adr;
      break;
    case 55:
      dep = s->depth;
      if (dep == 0)
      fatal_error(0x53, 0x17);
      dep--;
      pc = s->stack[dep];
      s->depth = dep;
      break;
    case 56:
      adr = 0x80000000;
      adr = (id << 16) | adr;
      adr |= *pc;
      pc = (u16 *)adr;
      break;
    case 57:
      dep = s->depth;
      if (dep >= 8)
      fatal_error(0x53, 0x16);
      s->cnt[dep] = id;
      s->stack[dep] = pc;
      s->depth = dep + 1;
      break;
    case 58:
      dep = s->depth - 1;
      if (--s->cnt[dep] != 0)
      pc = s->stack[dep];
      else
      s->depth = dep;
      break;
    case 59:
      adr = *pc++;
      script_channel_start(id, adr | (*pc++ << 16));
      break;
    case 60:
      script_channel_stop(id);
      break;
    case 61:
      s->timer = id;
      go = 0;
      break;
    case 62:
      s->state = 0;
      go = 0;
      break;
    case 68:
    case 69:
    case 70:
    case 71:
      sprite_obj_clear(o, 0x80000);
      o->type = 4;
      o->unk02 = (u8)*pc++;
      script_pen_pos_take(pc, &o->pos[0]);
      pc += 2;
      sprite_set_frame(0x30, o);
      switch (op)
      {
      case 68:
      n = score_digit_get(D_800F0E90, 0);
      break;
      case 69:
      n = score_digit_get(D_800F0E90, 1);
      break;
      case 70:
      n = score_digit_get(D_800F0E92, 0);
      break;
      case 71:
      n = score_digit_get(D_800F0E92, 1);
      break;
      }
      o->w = 0x18000;
      o->unk52 += n * 24;
      break;
    case 66:
    case 67:
      sprite_obj_clear(o, 0x80000);
      o->type = 4;
      o->unk02 = (u8)*pc;
      n = *pc++ >> 8;
      script_pen_pos_take(pc, &o->pos[0]);
      pc += 2;
      if (n == 0)
      {
      if (op == 66)
      sprite_set_frame(0x54, o);
      else
      sprite_set_frame(0x55, o);
      }
      else if ((s8)n >= 0)
      {
      n &= 0x3F;
      if (D_800F0E8E == n)
      n = D_800E971C;
      if (n < 0x20)
      {
      if (op == 66)
      sprite_set_frame(n + 0x60, o);
      else
      sprite_set_frame(n + 0x80, o);
      }
      else
      {
      if (op == 66)
      sprite_set_frame(n + 0x8B, o);
      else
      sprite_set_frame(n + 0x88, o);
      }
      }
      else
      {
      n = D_800F9AD8[n & 0x3F];
      if (D_800F0E8E == n)
      n = D_800E971C;
      if (n < 0x20)
      {
      if (op == 66)
      sprite_set_frame(n + 0x60, o);
      else
      sprite_set_frame(n + 0x80, o);
      }
      else
      {
      if (op == 66)
      sprite_set_frame(n + 0x8B, o);
      else
      sprite_set_frame(n + 0x88, o);
      }
      }
      break;
    }
  }
  s->pc = pc;
}
