/* ai_loose_ball_choose_kick - Decides what a computer player does with a loose ball near him: a special move, a first-time shot, a first-time kick toward the front of the goal, a clearance away from his own goal or a kick straight at the goal, by chances from his team's behaviour record. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F7C5A;
extern u8 D_800F7C5C;
extern u8 D_800F0EE5;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
u8 player_attack_dir(short);
int first_time_kick_move_find(void *, u8, u8 *, s16);
int first_time_shot_move_find(void *, u8, u8 *);
u32 ai_offball_special_try(void *, u8, s32);
s32 opponent_keeper_is_down(void *, u8);
u8 percent_scale_u8(u8, u16);
s16 angle_from_point(void *, s32, s32);
s16 angle_from_attacked_goal(void *, u8);
s16 angle_from_own_goal(void *, u8);
s16 angle_sub_signed(s16, s16);
u8 rand_byte(void);
s32 player_past_attack_line(void *, u8);
int ai_first_time_shot_aim();

typedef struct { u8 pad[9]; u8 a; u8 b; u8 c; u8 d; u8 e; u8 pad2[0x12]; } Chances;
typedef struct { u8 x; u8 y; s16 ang; } Target;

u8 ai_loose_ball_choose_kick(u8 *obj, u8 id, Chances *ch)
{
    Chances c;
    Target t;
    u32 r;
    u8 v;
    s16 ang;

    r = ai_offball_special_try(obj, id, 1);
    if (r != 0x6A) {
        return r | 0x80;
    }
    if (D_800E9780[id] > 0x37B951) {
        return 0;
    }
    c.a = ch->a;
    c.b = ch->b;
    c.c = ch->c;
    c.d = ch->d;
    c.e = ch->e;
    if (id < 11) {
        v = D_800F7C5C;
    } else {
        v = D_800F7C5A;
    }
    if (v < 0x17 && D_800E9780[id] > D_800E9780[v]) {
        return 0;
    }
    if (D_800F0EE5 == id) {
        c.a = percent_scale_u8(c.a, 0x1E);
        c.b = percent_scale_u8(c.b, 0x1E);
        c.c = percent_scale_u8(c.c, 0x1E);
        c.d = percent_scale_u8(c.d, 0x1E);
        c.e = percent_scale_u8(c.e, 0x1E);
    }
    if (c.a != 0) {
        if (opponent_keeper_is_down(obj, id) == 0) {
            c.a = percent_scale_u8(c.a, 0xC8);
        }
        if (first_time_shot_move_find(obj, id, &t.x) == 0) {
            ch->a = 0;
            if (rand_byte() < c.a) {
                obj[0xC0] = t.x;
                obj[0xC1] = t.y;
                ai_first_time_shot_aim(obj, id, 0);
                return 1;
            }
        }
    }
    if (c.e != 0) {
        if (player_past_attack_line(obj, id) == 0) {
            ang = *(s16 *)(obj + 6);
        } else {
            if (player_attack_dir(id) == 0) {
                ang = angle_from_point(obj, 0xFEA6D3A6, 0);
            } else {
                ang = angle_from_point(obj, 0x01592C5A, 0);
            }
        }
        if (first_time_kick_move_find(obj, id, &t.x, ang) == 0) {
            ch->e = 0;
            if (rand_byte() < c.e) {
                obj[0xC0] = t.x;
                obj[0xC1] = t.y;
                *(s16 *)(obj + 0x80) = t.ang;
                return 2;
            }
        }
    }
    if (c.d != 0) {
        ang = angle_from_own_goal(obj, id) + 0x800;
        if (first_time_kick_move_find(obj, id, &t.x, ang) != 0) {
            if (angle_sub_signed(ang, D_800F9560[id]) > 0) {
                ang = ang + 0x2AA;
            } else {
                ang = ang - 0x2AA;
            }
            if (first_time_kick_move_find(obj, id, &t.x, ang) != 0) {
                goto next;
            }
        }
        ch->d = 0;
        if (rand_byte() < c.d) {
            *(s16 *)(obj + 0x80) = ang;
            obj[0xC0] = t.x;
            obj[0xC1] = t.y;
            return 3;
        }
    }
next:
    if (c.c != 0) {
        if (first_time_kick_move_find(obj, id, &t.x, angle_from_attacked_goal(obj, id)) == 0) {
            ch->c = 0;
            if (rand_byte() < c.c) {
                obj[0xC0] = t.x;
                obj[0xC1] = t.y;
                *(s16 *)(obj + 0x80) = t.ang;
                return 4;
            }
        }
    }
    return 0;
}
