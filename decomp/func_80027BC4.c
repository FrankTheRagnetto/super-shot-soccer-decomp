/* formation_script_run - Runs a team's tactics script: a list of small orders from the formation data that sends players to spots or runs, tests the situation (score, time, ball place, chance) and sets the team's behaviour. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct {
  u16 flags; u8 unk02; u8 action;
  u8 pad04[0x18 - 4];
  s32 x; s32 y;
  u8 pad20[0xA0 - 0x20];
  s32 offset_x; s32 offset_y;
  u8 padA8[0xCA - 0xA8];
  u8 formation; u8 unkCB;
  u8 padCC[0x100 - 0xCC];
} Obj;
typedef struct { u8 timer; u8 depth; u8 *pc; u8 *stack[10]; } Script;
typedef struct {
  u16 f0; u8 f2; u8 f3; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fA; u8 fB; u8 fC; u8 fD; u8 fE; u8 fF;
  u8 f10; u8 f11; u8 f12; u8 f13;
  s32 f14; s32 f18; s32 f1C;
} Out;
extern u8 D_800E9660[];
extern u8 D_800F0E96;
extern u8 D_800F0EE5;
extern u16 D_800F0FAE;
extern u8 D_800F77AC;
extern u8 D_800F77B0;
extern u8 D_800F77B1;
extern u8 D_800F7C5E;
extern u8 D_800F7C5F;
extern s32 D_800F7C68[];
extern Obj D_800F7D28[];
extern s32 D_800F9440;
extern s32 D_800F9444;
extern s8 D_800F955C;
extern s8 D_800F955D;
void fatal_error();
s32 team_level_scale(s32, u8);
u8 *read_be32_add(u8 *, u8 *);
s32 formation_coord_decode(u8 *);
void player_set_run_route(u8, u8, s8, u8, s32 *, s32 *);
void player_set_formation_spot(u8, u8, s8, u8, s32, s32);
void player_set_target_offset(u8, u8, s8, u8, s32, s32);
s8 ai_score_situation(u16, u8);
s32 zone_has_player(Obj *, s32 *, s32 *);
s32 attack_dir_of_side_in_play(void);
void pitch_zone_bounds(u16, u16, s32 *, s32 *);
u8 rand_byte(void);
u8 rand_below(u8);
s32 fixed_mul(s32, s32);
u8 player_tactical_role(u8);
s32 ratan2_v4(s32, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
s32 SquareRoot0_v3(s32);

void formation_script_run(Script *ctx, s8 side, u16 base, u8 *script, Out *out)
{
  u8 b[8];
  s32 xs[4];
  s32 ys[4];
  u8 *t[8];
  u8 op;
  u8 *tgt;
  u8 *pc;
  u8 n;
  u8 m;
  u8 k;
  s16 ang;
  s32 px;
  s32 py;
  s32 r;
  s32 q;
  s32 r2;
  s8 pad;
  u16 clk;

  if (ctx->timer == 0)
    return;
  if (--ctx->timer != 0)
    return;
  pc = ctx->pc;
  while (1)
  {
    op = *pc++;
    switch (op)
    {
    case 0:
    case 1:
      n = *pc++;
      xs[0] = formation_coord_decode(pc); pc += 2;
      ys[0] = formation_coord_decode(pc); pc += 2;
      n += base;
      if (op == 1)
      player_set_target_offset(3, 1, side, n, xs[0], ys[0]);
      else
      player_set_target_offset(2, op, side, n, xs[0], ys[0]);
      break;
    case 2:
    case 3:
      n = *pc++;
      xs[0] = formation_coord_decode(pc); pc += 2;
      ys[0] = formation_coord_decode(pc); pc += 2;
      n += base;
      if (op == 3)
      player_set_formation_spot(3, 3, side, n, xs[0], ys[0]);
      else
      player_set_formation_spot(2, op, side, n, xs[0], ys[0]);
      break;
    case 4:
    case 5:
      n = *pc++;
      xs[0] = formation_coord_decode(pc); pc += 2;
      ys[0] = formation_coord_decode(pc); pc += 2;
      xs[1] = formation_coord_decode(pc); pc += 2;
      ys[1] = formation_coord_decode(pc); pc += 2;
      xs[2] = formation_coord_decode(pc); pc += 2;
      ys[2] = formation_coord_decode(pc); pc += 2;
      xs[3] = formation_coord_decode(pc); pc += 2;
      ys[3] = formation_coord_decode(pc); pc += 2;
      n += base;
      if (op == 4)
      player_set_run_route(0x10, 4, side, n, xs, ys);
      else
      player_set_run_route(0x11, op, side, n, xs, ys);
      break;
    case 6:
      n = *pc++;
      n += base;
      xs[0] = formation_coord_decode(pc); pc += 2;
      ys[0] = formation_coord_decode(pc); pc += 2;
      r = formation_coord_decode(pc); pc += 2;
      q = formation_coord_decode(pc); pc += 2;
      if (side == 1)
      {
      xs[0] = -xs[0];
      ys[0] = -ys[0];
      }
      ang = ratan2_v4(D_800F7D28[23].x - xs[0], D_800F7D28[23].y - ys[0]);
      xs[1] = D_800F7D28[23].x - fixed_mul(rsin(ang), r);
      ys[1] = D_800F7D28[23].y - fixed_mul(rcos_v3(ang), r);
      ang += 0x400;
      D_800F7D28[n].offset_x = xs[1] - fixed_mul(rsin(ang), q);
      D_800F7D28[n].offset_y = ys[1] - fixed_mul(rcos_v3(ang), q);
      D_800F7D28[n].action = 0x12;
      break;
    case 7:
      n = *pc++;
      n += base;
      D_800F7D28[n].formation = 0x3E;
      break;
    case 8:
      n = *pc++;
      m = *pc++;
      n += base;
      D_800F7D28[n].formation = m + 0x3F;
      break;
    case 9:
      n = *pc++;
      m = *pc++;
      op = *pc++;
      m += base;
      D_800F7D28[m].formation = n + 0x55;
      D_800F7D28[m].unkCB = op;
      break;
    case 10:
      t[0] = read_be32_add(pc, script); pc += 4;
      t[1] = read_be32_add(pc, script); pc += 4;
      t[2] = read_be32_add(pc, script); pc += 4;
      t[3] = read_be32_add(pc, script); pc += 4;
      t[4] = read_be32_add(pc, script); pc += 4;
      if (base < 11)
      tgt = t[D_800F77B0];
      else
      tgt = t[D_800F77B1];
      if (tgt != 0)
      pc = tgt;
      break;
    case 11:
      t[0] = read_be32_add(pc, script); pc += 4;
      t[1] = read_be32_add(pc, script); pc += 4;
      t[2] = read_be32_add(pc, script); pc += 4;
      if (base < 11)
      tgt = t[D_800F7C5E];
      else
      tgt = t[D_800F7C5F];
      if (tgt != 0)
      pc = tgt;
      break;
    case 12:
      n = *pc++;
      n += base;
      tgt = read_be32_add(pc, script); pc += 4;
      if (D_800F0EE5 == n)
      pc = tgt;
      break;
    case 13:
    case 14:
      n = *pc++;
      n += base;
      tgt = read_be32_add(pc, script); pc += 4;
      if (D_800F7D28[n].action == 8)
      pc = tgt;
      break;
    case 16:
      pc += 3;
      tgt = read_be32_add(pc, script); pc += 4;
      break;
    case 17:
      n = *pc++;
      n += base;
      tgt = read_be32_add(pc, script); pc += 4;
      if (!(D_800F7D28[n].flags & 0x8000))
      pc = tgt;
      break;
    case 18:
      n = *pc++;
      n += base;
      b[0] = *pc++;
      b[1] = *pc++;
      b[2] = *pc++;
      b[3] = *pc++;
      b[4] = *pc++;
      b[5] = *pc++;
      b[6] = *pc++;
      b[7] = *pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      ang = player_tactical_role(n);
      if (ang > 0)
      {
      if (rand_byte() < b[ang - 1])
      pc = tgt;
      }
      break;
    case 20:
      t[0] = read_be32_add(pc, script); pc += 4;
      t[1] = read_be32_add(pc, script); pc += 4;
      t[2] = read_be32_add(pc, script); pc += 4;
      t[3] = read_be32_add(pc, script); pc += 4;
      t[4] = read_be32_add(pc, script); pc += 4;
      t[5] = read_be32_add(pc, script); pc += 4;
      t[6] = read_be32_add(pc, script); pc += 4;
      t[7] = read_be32_add(pc, script); pc += 4;
      if (attack_dir_of_side_in_play() == 0)
      r = D_800F7D28[23].x + 0x1C00000;
      else
      r = D_800F7D28[23].x - 0x1C00000;
      ang = ((u32)-ratan2_v4(r, D_800F7D28[23].y) >> 8) & 0xF;
      if (ang >= 8)
      ang -= 8;
      tgt = t[ang];
      if (tgt != 0)
      pc = tgt;
      break;
    case 19:
      k = *pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      if (attack_dir_of_side_in_play() == 0)
      r = D_800F7D28[23].x + 0x1C00000;
      else
      r = D_800F7D28[23].x - 0x1C00000;
      ang = ((u32)ratan2_v4(r, D_800F7D28[23].y) >> 8) & 0xF;
      if (ang > 8)
      ang -= 8;
      if (ang == k)
      pc = tgt;
      break;
    case 21:
      r = formation_coord_decode(pc); pc += 2;
      tgt = read_be32_add(pc, script); pc += 4;
      if (attack_dir_of_side_in_play() == 0)
      px = (D_800F7D28[23].x + 0x1C00000) >> 12;
      else
      px = (D_800F7D28[23].x - 0x1C00000) >> 12;
      py = D_800F7D28[23].y >> 12;
      q = SquareRoot0_v3(px * px + py * py) << 12;
      if (q < r)
      pc = tgt;
      break;
    case 22:
      k = *pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      pitch_zone_bounds(base, k, xs, ys);
      n = 0xC;
      if (base < 11)
      n = 1;
      if (zone_has_player(&D_800F7D28[n], xs, ys) == 0)
      pc = tgt;
      break;
    case 23:
      k = *pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      pitch_zone_bounds(base, k, xs, ys);
      n = 1;
      if (base < 11)
      n = 0xC;
      if (zone_has_player(&D_800F7D28[n], xs, ys) == 0)
      pc = tgt;
      break;
    case 24:
      if (base < 11)
      pad = D_800F955C;
      else
      pad = D_800F955D;
      if (pad == -1)
      break;
    case 15:
      pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      break;
    case 25:
      k = *pc++;
      op = *pc++;
      n = *pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      if (k == D_800F0E96)
      {
      clk = D_800F0FAE >> 8;
      if (clk >= op && n >= clk)
      pc = tgt;
      }
      break;
    case 26:
      k = *pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      if (ai_score_situation(base, k) == 0)
      pc = tgt;
      break;
    case 27:
      q = formation_coord_decode(pc); pc += 2;
      r2 = formation_coord_decode(pc); pc += 2;
      tgt = read_be32_add(pc, script); pc += 4;
      py = D_800F9444;
      if (side == 1)
      py = -py;
      if (py >= q && r2 >= py)
      pc = tgt;
      break;
    case 28:
      q = formation_coord_decode(pc); pc += 2;
      r2 = formation_coord_decode(pc); pc += 2;
      tgt = read_be32_add(pc, script); pc += 4;
      px = D_800F9440;
      if (side == 1)
      px = -px;
      if (px >= q && r2 >= px)
      pc = tgt;
      break;
    case 29:
      op = *pc++;
      tgt = read_be32_add(pc, script); pc += 4;
      if (rand_byte() < op)
      pc = tgt;
      break;
    case 30:
      D_800F77AC = *pc++;
      D_800E9660[0] = D_800F77AC + base;
      D_800F77AC = *pc++;
      D_800E9660[1] = D_800F77AC + base;
      D_800F77AC = *pc++;
      D_800E9660[2] = D_800F77AC + base;
      D_800F77AC = *pc++;
      D_800E9660[3] = D_800F77AC + base;
      break;
    case 31:
      r = formation_coord_decode(pc); pc += 2;
      if (out->f12 != 0 || out->f13 == 0)
      out->f13 = rand_below(0x1E) + 0x3C;
      out->f12 = 0;
      out->f14 = team_level_scale(r, base);
      out->f18 = D_800F7D28[23].x;
      out->f1C = D_800F7D28[23].y;
      break;
    case 32:
      r = formation_coord_decode(pc); pc += 2;
      if (out->f12 != 1 || out->f13 == 0)
      out->f13 = rand_below(0x1E) + 0x3C;
      out->f12 = 1;
      out->f14 = team_level_scale(r, base);
      out->f18 = D_800F7D28[23].x;
      out->f1C = D_800F7D28[23].y;
      break;
    case 33:
      r = formation_coord_decode(pc); pc += 2;
      if (out->f12 != 2 || out->f13 == 0)
      out->f13 = rand_below(0x1E) + 0x3C;
      out->f12 = 2;
      out->f14 = team_level_scale(r, base);
      out->f18 = D_800F7D28[23].x;
      out->f1C = D_800F7D28[23].y;
      break;
    case 34:
    case 35:
      pc += 5;
      break;
    case 36:
      op = *pc++;
      ctx->pc = pc;
      ctx->timer = op;
      return;
    case 37:
      op = *pc++;
      n = *pc++;
      ctx->timer = op + rand_below(n);
      ctx->pc = pc;
      return;
    case 38:
      ctx->pc = pc;
      break;
    case 39:
      px = formation_coord_decode(pc); pc += 2;
      py = formation_coord_decode(pc); pc += 2;
      if (side == 1)
      {
      px = -px;
      py = -py;
      }
      D_800F7C68[0] = px;
      D_800F7C68[1] = py;
      break;
    case 40:
      k = *pc++;
      out->f0 = k << 4;
      break;
    case 41:
      out->f2 = *pc++;
      break;
    case 42:
      out->f3 = *pc++;
      break;
    case 43:
      out->f4 = *pc++;
      break;
    case 44:
      out->f5 = *pc++;
      break;
    case 45:
      out->f6 = *pc++;
      break;
    case 46:
      out->f7 = *pc++;
      break;
    case 47:
      out->f8 = *pc++;
      break;
    case 48:
      out->f9 = *pc++;
      break;
    case 49:
      out->fA = *pc++;
      break;
    case 50:
      out->fB = *pc++;
      break;
    case 51:
      out->fC = *pc++;
      break;
    case 52:
      out->fD = *pc++;
      break;
    case 53:
      out->fE = *pc++;
      break;
    case 54:
      out->fF = *pc++;
      break;
    case 55:
      out->f10 = *pc++;
      break;
    case 56:
      out->f11 = *pc++;
      break;
    case 57:
      b[0] = *pc++;
      b[1] = *pc++;
      b[2] = *pc++;
      b[3] = *pc++;
      b[4] = *pc++;
      if (base < 11)
      out->f3 = b[D_800F77B0];
      else
      out->f3 = b[D_800F77B1];
      break;
    case 58:
      b[0] = *pc++;
      b[1] = *pc++;
      b[2] = *pc++;
      b[3] = *pc++;
      b[4] = *pc++;
      if (base < 11)
      out->f4 = b[D_800F77B0];
      else
      out->f4 = b[D_800F77B1];
      break;
    case 59:
      pc = read_be32_add(pc, script);
      break;
    case 60:
      tgt = read_be32_add(pc, script); pc += 4;
      if (ctx->depth < 10)
      {
      ctx->stack[ctx->depth] = pc;
      pc = tgt;
      ctx->depth++;
      }
      else
      fatal_error(0x53, 1);
      break;
    case 61:
      if (ctx->depth != 0)
      {
      ctx->depth--;
      pc = ctx->stack[ctx->depth];
      }
      else
      fatal_error(0x53, 2);
      break;
    default:
      return;
    }
  }
}
