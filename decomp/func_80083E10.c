/* keeper_save_run - Carries out the goalkeeper's chosen save: he steps or dives to meet the ball, catches it, parries it or misses, then lands and gets up, holding the ball if he caught it. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: 13 of the 14 `p->vy = 0;` in a row (one is real), the `do { p->f79 = 0; } while (0);`, and `last = anim & 1` tested again as `last & 1`; `anim & 1` and `kind < 2` are also worked out again at each use where one variable would do.
   Why: Without the repeats 781 of the 811 words come out identical. As in the other long pieces, the stack places follow the size of an internal table of gcc, and the original needs 13 to 16 more instructions before that pass (gcse) than the natural C gives. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x, y, z, pad; } Vec;
typedef struct {
    u16 flags; u8 f2; u8 f3; u16 dir2; s16 dir; u16 f8; s16 fA;
    u8 padC[0xC];
    s32 x; s32 y; s32 z;
    u8 par4[8];
    s32 f2C; s32 speed; s32 vy;
    u8 pad38[0x2C];
    s32 f64;
    u8 pad68[8];
    u8 f70; u8 f71; u8 f72; u8 f73;
    u16 f74; u8 f76; u8 f77; u8 f78; u8 f79;
    u8 pad7A[0x44];
    u8 fBE;
    u8 padBF[0x41];
} Obj;
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; s32 f4; s32 f8; s16 fC; u16 fE; s16 f10; s16 f12; } Ent;
typedef struct { s16 a; s16 pad; s32 b; s32 c; } Ent2;

extern Obj D_800F7D28[];
extern Ent D_800D2C38[];
extern Ent D_800D2D64[];
extern Ent2 D_800D3188[];
extern Vec D_800F7918[];
extern u16 D_800F9560[];
extern u16 D_800FB596;
extern u8 D_800F0F42;
extern u8 D_800E9624;

s32 angle_from_point(Obj *, s32, s32);
s32 angle_sub_signed(s32, s32);
s32 angle_diff(s32, s32);
void player_anim_start_turned(Obj *, s32, s32, s32, s32, s32);
s32 fixed_mul(s32, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
void move_to_point_in_frames(Obj *, Vec *, u8);
void obj_jump_to_point_in_frames(Obj *, Vec *, u8);
void task_sleep(s32);
void ball_hand_holder_set(s32, s32);
void ball_foot_holder_set(s32, s32);
s32 keeper_try_catch(Obj *, s32);
s32 keeper_try_parry(Obj *, s32);
s32 player_attack_dir(s32);
u32 anim_frames_left(Obj *);
void obj_brake_to_anim_end(Obj *, s32);
s32 ball_near_hand(s32, s32);
s32 ball_near_foot(s32, s32);
void ball_step_back_one_frame(void);
s32 special_shot_on_touch(s32);
void keeper_knocked_back(Obj *, s32);
void ball_deflect_off_player(Obj *, s32, s32, s32);
void match_event_push(s32, s32, s32);
void player_anim_start(Obj *, s32, s32, s32, s32, s32);
void player_anim_start_add_turn(Obj *, s32, s32, s32, s32, s32);
void anim_wait_frame(Obj *, s32);
void anim_wait_end(Obj *);
void ball_hand_holder_clear_if(s32);
void tackle_foot_mark_clear_if(s32);

void keeper_save_run(Obj *p, u8 pl, u8 idx, u8 kind, s32 n, Vec *tgt, s8 flag)
{
    Vec off;
    Vec pos;
    Ent *e;
    u16 anim;
    s32 saved;
    u16 cur;
    s32 ang;
    s32 rad;
    s32 bn;
    u16 side;
    u16 last;
    s32 cnt;
    s16 q;
    s16 a;
    s32 r;
    s32 k;
    s32 dx, dy, dz;
    s32 hit;
    u32 t;
    u8 dv;
    s32 h;
    s32 m;

    saved = (u8)D_800FB596;
    if (kind < 2) {
        p->flags |= 0x800;
    }
    if (kind == 0) {
        e = &D_800D2C38[idx];
    } else {
        e = &D_800D2D64[idx];
    }
    anim = e->fE;
    ang = e->fC;
    rad = e->f8;
    p->dir = (D_800F7D28[23].dir2 + 0x800) & 0xFFF;
    if (angle_sub_signed(p->dir, angle_from_point(p, tgt->x, tgt->y)) > 0) {
        anim ^= 1;
        ang = (s16)-ang;
    }
    if (kind < 2) {
        k = n + 1;
        n = (u16)((e->b0 << 8) / k);
        cnt = k;
    } else {
        n = 0x100;
        cnt = e->b0;
    }
    q = angle_diff(p->dir, p->fA);
    if (cnt < 2) {
        cnt = 2;
    }
    q = q / (cnt >> 1);
    player_anim_start_turned(p, pl, anim, n, q, 0);
    if (e->f10 == 1) {
        u16 sd = anim & 1;
        if (sd == 0) {
            a = p->dir + D_800D3188[idx].a;
        } else {
            a = p->dir - D_800D3188[idx].a;
        }
        r = fixed_mul(D_800D3188[idx].b, 0x999);
        pos.x = p->x - fixed_mul(rsin(a), r);
        pos.y = p->y - fixed_mul(rcos_v3(a), r);
        move_to_point_in_frames(p, &pos, cnt);
    } else {
        p->vy = 0;
        p->speed = 0;
    }
    while (e->b2 > p->f73) {
        task_sleep(1);
        cnt--;
    }
    cur = saved;
    if (cur != D_800FB596 || D_800F0F42 != 0x17) {
        kind = 2;
        p->flags &= ~0x800;
    }
    side = anim & 1;
    q = 3;
    if (side == 0) {
        q = 1;
    }
    ball_hand_holder_set(pl, q);
    ball_foot_holder_set(pl, q);
    if (cnt < 2) {
        cnt = 2;
    }
    if (kind < 2) {
        n = cnt - 1;
        off.x = fixed_mul(rsin(p->dir + ang), rad);
        off.y = fixed_mul(rcos_v3(p->dir + ang), rad);
        off.z = fixed_mul(e->f4, p->f64);
        dx = (D_800F7918[n].x - tgt->x) >> 12;
        dy = (D_800F7918[n].y - tgt->y) >> 12;
        r = dx * dx + dy * dy;
        dz = (D_800F7918[n].z - tgt->z) >> 12;
        h = dz * dz;
        if (flag == 1 && r < 0x1210 && h <= 0x44443) {
            pos.z = D_800F7918[n].z - off.z;
            pos.x = D_800F7918[n].x + off.x;
            pos.y = D_800F7918[n].y + off.y;
        } else {
            pos.x = tgt->x + off.x;
            pos.y = tgt->y + off.y;
            pos.z = tgt->z - off.z;
        }
        if (pos.z < 0) {
            pos.z = 0;
        }
    } else {
        if (side == 0) {
            a = p->dir + D_800D3188[idx].a;
        } else {
            a = p->dir - D_800D3188[idx].a;
        }
        r = D_800D3188[idx].b;
        off.z = 0;
        off.y = 0;
        off.x = 0;
        pos.x = p->x - fixed_mul(rsin(a), r);
        pos.y = p->y - fixed_mul(rcos_v3(a), r);
        pos.z = fixed_mul(p->f64, D_800D3188[idx].c);
    }
    if (e->b2 != 0) {
        obj_jump_to_point_in_frames(p, &pos, cnt);
    } else {
        move_to_point_in_frames(p, &pos, cnt);
    }
    hit = 0;
    if (kind < 2) {
        task_sleep(cnt);
        dx = (D_800F7D28[23].x + off.x - p->x) >> 12;
        dy = (D_800F7D28[23].y + off.y - p->y) >> 12;
        h = D_800F7D28[23].z - off.z - p->z;
        r = dx * dx + dy * dy;
        if (r < 0x1210 && h <= 0x44443) {
            hit = 1;
            bn = D_800F7D28[23].speed;
            if (kind == 0 || (anim & 0xFFFE) == 0x148) {
                if (keeper_try_catch(p, pl) == -1) {
                    return;
                }
            } else {
                if (keeper_try_parry(p, pl) == -1) {
                    return;
                }
            }
        }
        cnt = 0xFF;
        if (p->speed > 0x28000) {
            p->speed = 0x28000;
        }
        if (kind == 0) {
            if (player_attack_dir(pl) == 0) {
                t = p->dir2 - 0xA01;
            } else {
                t = p->dir2 - 0x201;
            }
            if (t < 0x3FF) {
                p->speed >>= 1;
            }
        }
        if (p->z < 0x1B4E8) {
            p->f74 = 0x100;
        }
        p->speed = fixed_mul(p->speed, 0xC00);
        dv = anim_frames_left(p) >> 1;
        if (dv == 0) {
            dv = 1;
        }
        p->vy = -(p->speed / dv);
    }
    p->flags &= ~0x800;
    m = anim & 0xFFFE;
    while (!(p->f70 & 0x80)) {
        if (--cnt == 0) {
            if (p->speed > 0x28000) {
                p->speed = 0x28000;
            }
            p->speed = fixed_mul(p->speed, 0xC00);
            obj_brake_to_anim_end(p, pl);
        }
        if (!hit && D_800F0F42 == 0x17 &&
            (p->fBE == 1 || ball_near_hand(pl, 0xB64) == 1 || ball_near_foot(pl, 0xB64) == 1)) {
            q = D_800F9560[pl] & 0xFFF;
            ball_step_back_one_frame();
            if (player_attack_dir(pl) == 0) {
                if (q >= 0x800) {
                    q = (q < 0xC00) << 11;
                }
            } else {
                if (q <= 0x800) {
                    q = (q > 0x400) << 11;
                }
            }
            if (special_shot_on_touch(pl) == 1) {
                keeper_knocked_back(p, pl);
            } else {
                ball_deflect_off_player(p, pl, q, 1);
                D_800E9624 = 4;
                match_event_push(10, pl, 0);
                hit = 1;
            }
        }
        task_sleep(1);
    }
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->vy = 0;
    p->speed = 0;
    p->flags |= 0x2000;
    last = anim & 1;
    switch ((u16)m) {
    case 0x13A:
        if (bn < 0x46000) {
            player_anim_start(p, pl, 0x1F2, 0x100, 0xE3, last);
        } else {
            p->speed = 0x14000;
            p->vy = -0x14CC;
            p->dir2 = p->fA;
            player_anim_start(p, pl, 0x1F4, 0x100, 0xE3, last);
        }
        anim_wait_end(p);
        p->vy = 0;
        p->speed = 0;
        break;
    case 0x144:
    case 0x146:
    case 0x148:
    case 0x14A:
    case 0x1F0:
        if (D_800F0F42 == pl) {
            q = 0x400;
            if (p->x < 0) {
                q = -0x400;
            }
            p->vy = 0x547;
            p->speed = 0x3000;
            p->dir = q;
            p->dir2 = q;
            p->f2C = 0x6000;
            player_anim_start(p, pl, 0x1F6, 0x100, 0xE3, last);
            anim_wait_frame(p, 0x14);
            p->vy = -0x800;
        } else {
            player_anim_start(p, pl, 0x1E, 0x100, 0xE3, last);
        }
        do { p->f79 = 0; } while (0);
        anim_wait_end(p);
        p->f2C = 0;
        p->vy = 0;
        p->speed = 0;
        break;
    case 0x150:
    case 0x15A:
    case 0x15C:
    case 0x15E:
    case 0x160:
        player_anim_start_add_turn(p, pl, 0x1FE, 0x100, 0xE3, last);
        if (last & 1) {
            p->dir = p->dir - 0x400;
        } else {
            p->dir = p->dir + 0x400;
        }
        p->fA = p->dir;
        anim_wait_end(p);
        break;
    case 0x156:
        player_anim_start(p, pl, 0x110, 0x100, 0xE3, last + 0x10);
        p->f79 = 0;
        anim_wait_end(p);
        break;
    }
    p->flags &= ~0x2000;
    if (D_800F0F42 == pl) {
        player_anim_start(p, pl, 0x10, 0x100, 0xE3, last);
        while (p->f2 == p->f3) {
            task_sleep(1);
        }
    } else {
        ball_hand_holder_clear_if(pl);
        tackle_foot_mark_clear_if(pl);
    }
}
