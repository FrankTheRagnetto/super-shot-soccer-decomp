/* player_deep_on_wing_unused - Would tell whether a player is far back in his own half (beyond a given distance toward his own goal) and out wide near a touchline; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;       /* 0x00 proven: pass_receiver_lock.c (+63).  meaning: names.tsv -- 0x8000 task alive
                        (match_resume_object_tasks), 0x2000 not selectable (player_nearest_ball_selectable),
                        low bits = pad|4 when a human drives him (controlled_set_team0) */
    u8  unk02;       /* 0x02 proven: match_objects_reset.c (+12); shot_power_charge.c sets 0x16 when charging a shot */
    u8  action;      /* 0x03 proven: pass_receiver_lock.c (+13).  meaning: names.tsv player_set_formation_target */
    s16 heading;     /* 0x04 proven: ball_move_step.c (+30).  meaning: names.tsv ball_bounce_sideways (0..0xFFF) */
    s16 spin;        /* 0x06 proven: ball_move_step.c (+8).   meaning: names.tsv object_flight_step "angle+=spin" */
    s16 unk08;       /* 0x08 proven: match_objects_reset.c */
    s16 unk0A;       /* 0x0A proven: match_objects_reset.c (+3) */
    s16 unk0C;       /* 0x0C proven: match_objects_reset.c */
    u8  pad0E[0x18 - 0x0E];
    s32 x;           /* 0x18 proven: ball_place_goal_kick.c (+45).  pitch length, goals at x = +-0x1C00000 (names.tsv
                        dist2_to_attacked_goal).  20.12 fixed point */
    s32 y;           /* 0x1C proven: ball_place_goal_kick.c (+34).  pitch width (names.tsv and many pieces call it "z") */
    s32 z;           /* 0x20 proven: ball_place_goal_kick.c (+18).  guess: height (vz/gravity below act on it) */
    s32 vz;          /* 0x24 proven: ball_place_free_kick.c (+17).  meaning: names.tsv ball_bounce_vertical */
    s32 gravity;     /* 0x28 proven: ball_place_goal_kick.c (+28).  meaning: names.tsv ball_drop_reset (0x666) */
    s32 unk2C;       /* 0x2C proven: ball_place_goal_kick.c (+7); guess: m2c dribble_catch_up_ball copies +0x4C here */
    s32 speed;       /* 0x30 proven: ball_place_goal_kick.c (+38).  meaning: names.tsv ball_slow_down */
    s32 accel;       /* 0x34 proven: ball_place_goal_kick.c (+14).  meaning: names.tsv ball_launch; guess: m2c copies +0x48 */
    u8  pad38[0x40 - 0x38];
    s32 unk40[8];    /* 0x40..0x5C proven: team_stats_boost.c (+1) */
    s16 unk60;       /* 0x60 proven: players_body_scale_set.c */
    s16 pad62;
    s16 unk64;       /* 0x64 proven: players_body_scale_set.c */
    u8  pad66[0x6C - 0x66];
    u16 unk6C;       /* 0x6C proven: ball_move_step.c (+11); u16 in 7 pieces, s16 in 4 */
    u16 unk6E;       /* 0x6E guess: m2c dribble_catch_up_ball (compared &0xFFFE) */
    u8  pad70[0x73 - 0x70];
    u8  unk73;       /* 0x73 guess: m2c dribble_catch_up_ball (index into D_800D15B4) */
    u16 unk74;       /* 0x74 guess: m2c dribble_catch_up_ball */
    u8  pad76[0x80 - 0x76];
    s16 unk80;       /* 0x80 proven: opponent_kicker_to_block_find.c (+1); guess: m2c open pieces store a heading here */
    s16 unk82;       /* 0x82 proven: player_knocked_by_ball.c */
    s32 unk84;       /* 0x84 proven: shadow_setup_default.c */
    u8  pad88[0x8C - 0x88];
    s32 unk8C;       /* 0x8C proven: player_place_around_ball.c (+5) (x/y pair with 0x90) */
    s32 unk90;       /* 0x90 proven: player_place_around_ball.c (+3) */
    s32 unk94;       /* 0x94 proven: special_shot_f07_drive.c (+4) */
    s32 target_x;    /* 0x98 proven: player_set_formation_spot.c (+2).  meaning: names.tsv player_set_formation_target;
                        ball: kick origin (names.tsv ball_kick_reset) */
    s32 target_y;    /* 0x9C proven: player_set_formation_spot.c (+1) */
    u8  padA0[0xB8 - 0xA0];
    s32 unkB8;       /* 0xB8 proven: ball_set_lift_for_target.c */
    u8  padBC;
    u8  unkBD;       /* 0xBD proven: player_knocked_by_ball.c */
    u8  padBE;
    u8  unkBF;       /* 0xBF proven: shot_power_charge.c (via Obj* arg), zeroed with shot_power */
    u8  shot_power;  /* 0xC0 proven: shot_power_charge.c (via Obj* arg).  meaning: names.tsv shot_power_charge (+=3) */
    u8  unkC1;
    u8  unkC2;       /* 0xC2 proven: player_knocked_by_ball.c */
    u8  unkC3[5];    /* 0xC3..0xC7 proven: match_objects_reset.c, control_mark_cpu.c (s8 in one, u8 in other) */
    u8  padC8;
    s8  unkC9;       /* 0xC9 proven: match_objects_reset.c */
    u8  formation;   /* 0xCA proven: player_set_formation_spot.c.  guess (names.tsv): formation slot set with target_x/y */
    u8  padCB;
    s32 unkCC;       /* 0xCC proven: ball_start_still.c, ball_kick_reset.c */
    u8  unkD0;       /* 0xD0 proven: ball_kick_reset.c (+1).  meaning (ball): names.tsv ball_kick_reset sets 0x1F */
    u8  kick;        /* 0xD1 proven: ball_kick_reset.c (+2).  meaning (ball): names.tsv ball_kick_reset, 0x6A = none */
    u8  unkD2;       /* 0xD2 proven: special_shot_catchable_phase.c (+2) */
    u8  padD3[0xD8 - 0xD3];
    s32 prev_x;      /* 0xD8 proven: ball_move_step.c (+1).  guess: previous position (px/py/pz in that piece) */
    s32 prev_y;      /* 0xDC proven: ball_move_step.c */
    s32 prev_z;      /* 0xE0 proven: ball_move_step.c */
    u8  padE4[0x100 - 0xE4];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F7C71;
extern u8 D_800F0F42;
extern u8 D_800F0FA7;
extern u8 D_800FC1E0;
extern u16 D_800F9560[];
int run_to_ball_arrival_spot();
int obj_dist2_to_point();
int first_time_pass_move_find();
int first_time_pass_move_run();
int player_task_start();
int task_sleep();
int player_return_to_routine();
int player_action_changed();

void one_two_return_pass_wait(Obj *obj, u8 id) {
    struct { u8 a, b; u16 c; } buf;
    struct { s32 x, y; } pos;
    s32 r;
    u16 i;
    u16 n;
    u8 save;
    u8 k;

    save = D_800F7C71;
loop:
    r = run_to_ball_arrival_spot(obj, id, 8);
    if (r == 0) {
        pos.x = obj->x;
        pos.y = obj->y;
    }
    i = 0;
    n = D_800F7D28[23].unk6C + 12;
    if (n != 0) {
        do {
            if (r == 0 && obj_dist2_to_point(obj, pos.x, pos.y) >= 0xB65U) {
                goto loop;
            }
            if (r == 1) {
                obj->heading = obj->spin = D_800F9560[id];
            }
            if (first_time_pass_move_find(obj, id, D_800FC1E0, &buf, 0x1000) == 0) {
                obj->shot_power = buf.a;
                obj->unkC1 = buf.b;
                k = D_800FC1E0;
                obj->action = 2;
                obj->unk80 = buf.c;
                obj->unk02 = 0x15;
                obj->unkC2 = k;
                player_task_start(first_time_pass_move_run, obj, id, k);
            }
            task_sleep(1);
            if (D_800F0F42 != 23 || save != D_800F7C71) {
                player_return_to_routine(obj, id);
                break;
            }
            i++;
        } while (i < n);
    }
    obj->heading = obj->spin = D_800F9560[id];
    while (player_action_changed(obj) != 1) {
        task_sleep(1);
    }
}

s32 player_deep_on_wing_unused(Obj *obj, u8 id, s32 d) {
    s32 r = 0;

    if (id < 11) {
        if (D_800F0FA7 == 0) {
            if (d < obj->x) {
                r = 1;
            }
        } else {
            if (obj->x < -d) {
                r = 1;
            }
        }
    } else {
        if (D_800F0FA7 == 0) {
            if (obj->x < -d) {
                r = 1;
            }
        } else {
            if (d < obj->x) {
                r = 1;
            }
        }
    }
    if (r == 1 && (obj->y < -0xB83C30 || obj->y > 0xB83C30)) {
        return 1;
    }
    return 0;
}
