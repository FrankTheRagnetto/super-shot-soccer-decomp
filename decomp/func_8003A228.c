/* freekick_take - Behaviour 12 and 13: the player taking a free kick lines up behind the ball facing the goal, aims, and then passes, plays a long ball, shoots or uses the team's special free kick; the computer picks by distance to the goal and by chance. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;      /* 0x00 */
    u16 pad02;
    u16 u4;         /* 0x04 */
    u16 u6;         /* 0x06 */
    u16 pad08;
    u16 uA;         /* 0x0A */
    u8 pad0C[0x30 - 0x0C];
    s32 speed;      /* 0x30 */
    u8 pad34[0x6B - 0x34];
    u8 side;        /* 0x6B */
    u8 pad6C[0x14];
    s16 u80;        /* 0x80 */
    s16 u82;        /* 0x82 */
    u8 pad84[0x3C];
    u8 uC0;         /* 0xC0 */
    u8 padC1[0x100 - 0xC1];
} Obj;

extern Obj D_800F7D28[];
extern Obj D_800F9428;
extern u8 D_800F0F42;
extern s8 D_800ECDC8;
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u8 D_800FBE5C;

void task_sleep(s32);
u8 player_attack_dir(s16);
s32 player_action_changed(Obj *);
void set_piece_run_up_and_kick();
void special_freekick_run_up_and_shoot();
s32 pad_steer_aim(Obj *, s16);
s32 heading_turn_limited(Obj *, s16, s32);
u8 pad_read_set_piece_command(Obj *, u8, u8, u16 *, s16);
void player_place_around_ball(Obj *, u8, s16, s32);
u8 ai_shot_power_by_goal_distance(Obj *, u8);
u8 ai_kick_power_by_distance(Obj *, u8, u32);
void special_onball_start(Obj *, u8, u8);
s16 angle_from_point(Obj *, s32, s32);
s16 angle_between_objects(Obj *, u8);
s16 angle_from_attacked_goal(Obj *, u8);
u32 dist2_to_attacked_goal(Obj *, u8);
void player_stop_stand(Obj *, u8);
u16 angle_diff(s16, s16);
s8 player_side_of_x(Obj *, u8, s32);
s32 players_settled_check(Obj *, u8, u16 *);
u16 pass_target_find(Obj *, u8, s16);
u8 rand_byte(void);
u8 rand_below(u8);
s32 fixed_mul(s32, s32);
void camera_cutscene_end(void);
void controls_turn_set();
void camera_yaw_set(s16);
s16 shot_direction_get(Obj *, u8, s32);
s16 pass_heading_or_cross(Obj *, u8);
int ball_dir_to_lead_point(u8, s32);
void kick_charge_start(u8);
void shot_power_charge_78f0(u8);

void freekick_take(Obj *o, u8 id) {
    u16 sp18;
    u16 sp1A;
    s32 off;
    s16 ang;
    s16 ang2;
    s32 d;
    u16 st;
    s8 t;
    u16 i;
    u8 r;
    u8 v;
    u8 a;
    u8 b;
    u8 c;
    u8 k;
    s32 y;
    u32 dist;
    u32 best;
    u32 diff;

    D_800F0F42 = 0x17;
    ang = angle_from_attacked_goal(&D_800F9428, id);
    off = -0x155;
    o->u6 = o->uA = ang;
    o->u80 = 0;
    if (o->side == 0) {
        off = 0x155;
    }
    player_place_around_ball(o, id, ang + off, 0x204188);
    player_stop_stand(o, id);
    task_sleep(1);
    controls_turn_set(0);
    if (o->flags & 4) {
        for (i = 0; i < 300; i++) {
            if (pad_steer_aim(o, 0x31C) == 1 && i > 0xF0) {
                i = 0xF0;
            }
            camera_yaw_set(ang + o->u80);
            player_place_around_ball(o, id, off + (ang + o->u80), 0x204188);
            r = pad_read_set_piece_command(o, id, 2, &sp18, ang + o->u80);
            if (r != 0) {
                goto done;
            }
            task_sleep(1);
        }
        r = 3;
    } else {
        camera_yaw_set(ang + o->u80);
        player_place_around_ball(o, id, off + (ang + o->u80), 0x204188);
        while (D_800ECDC8 != 1) {
            task_sleep(1);
        }
        task_sleep(rand_below(0x14) + 10);
        if (player_side_of_x(o, id, 0) == 0) {
            a = 0x7F;
            b = 0;
        } else {
            dist = dist2_to_attacked_goal(o, id);
            if (dist > 0x18773D1) {
                a = 0xB3;
                b = 0x33;
            } else if (dist > 0xDBC1E9) {
                a = 0x7F;
                b = 0x7F;
            } else {
                a = 0x33;
                b = 0xCC;
            }
        }
        v = rand_byte();
        if (v < b) {
            r = 4;
        } else if (v < a + b) {
            r = 3;
        } else {
            sp18 = pass_target_find(o, id, ang + o->u80);
            r = 3;
            if (sp18 < 0x17) {
                r = 1;
            }
        }
        switch (r) {
        case 1:
            d = (s16)(angle_between_objects(o, sp18) - ang);
            sp1A = rand_below(2) + 2;
            break;
        case 3:
            ang2 = angle_from_attacked_goal(o, id);
            st = 0xC;
            if (id < 0xB) {
                st = 1;
            }
            v = rand_byte();
            dist = 0x71B8E4;
            if (v < 0x54) {
                dist = 0xFFE001;
            }
            if (v < 0xA8) {
                dist = 0x1C70E39;
            }
            best = -1;
            k = 0x1F;
            for (i = st; i < st + 10; i++) {
                if (angle_diff(ang2, D_800F9560[i]) > 0x600) {
                    diff = (dist < D_800E9780[i]) ? D_800E9780[i] - dist : dist - D_800E9780[i];
                    if (diff < best) {
                        best = diff;
                        k = i;
                    }
                }
            }
            if (k < 0x17) {
                d = (s16)(D_800F9560[k] + 0x800);
                d = (s16)(d - ang);
                o->uC0 = ai_kick_power_by_distance(o, id, D_800E9780[k]);
            } else {
                t = rand_byte();
                t -= 0x80;
                d = t;
                o->uC0 = (rand_byte() & 7) + 9;
            }
            sp1A = rand_below(0xA) + 0xF;
            break;
        case 4:
            v = rand_byte();
            y = 0;
            if (v < 0x54) {
                y = 0xFFE17360;
            }
            if (v < 0xA8) {
                y = 0x1E8CA0;
            }
            d = (s16)(angle_from_point(o, player_attack_dir(id) == 0 ? 0xFE400000 : 0x1C00000, y) - ang);
            o->uC0 = ai_shot_power_by_goal_distance(o, id);
            sp1A = rand_below(0xF) + 0xF;
            break;
        }
        while (players_settled_check(o, id, &sp1A) != 0) {
            c = heading_turn_limited(o, 0x31C, d);
            camera_yaw_set(ang + o->u80);
            player_place_around_ball(o, id, off + (ang + o->u80), 0x204188);
            task_sleep(1);
            if (c == 0) {
                break;
            }
        }
        if (r == 4) {
            kick_charge_start(id);
            shot_power_charge_78f0(id);
        }
        o->u6 = o->u4;
    }
done:
    if (r < 4) {
        camera_cutscene_end();
    }
    D_800FBE5C = 0xA;
    d = (u16)(ang + o->u80) & 0xFFF;
    switch (r) {
    case 1:
        set_piece_run_up_and_kick(o, id, ball_dir_to_lead_point(sp18, fixed_mul(D_800F7D28[sp18].speed, 0x800)), 0x11, (u8)sp18);
        break;
    case 2:
        set_piece_run_up_and_kick(o, id, d, 0x21, 0x1F);
        break;
    case 3:
        controls_turn_set(d);
        pass_heading_or_cross(o, id);
        set_piece_run_up_and_kick(o, id, d, 0x31, 0x1F);
        break;
    case 4:
        controls_turn_set(d);
        shot_direction_get(o, id, 1);
        set_piece_run_up_and_kick(o, id, d, 0x42, 0x1F);
        break;
    case 0x95:
    case 0x96:
    case 0x97:
        special_onball_start(o, id, r + 0x80);
        controls_turn_set(d);
        shot_direction_get(o, id, 1);
        special_freekick_run_up_and_shoot(o, id, d);
        break;
    }
    o->u4 = o->u6 = D_800F9560[id];
    while (player_action_changed(o) != 1) {
        task_sleep(3);
    }
}
