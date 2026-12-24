/* special05_run_and_volley - Special move kind 5 (off-ball, teams 3, 7, 13): the player stops, then runs to meet the loose ball where it will arrive and strikes it first time at goal. */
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
    u8  padC1;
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
typedef struct { s32 x, y, z, w; } TrailPoint;
extern Obj D_800F7D28[24];
extern s32 D_800FC380, D_800FC384;
extern u8 D_800F0F42;
extern u32 D_800E9780[];
int ball_forecast_get();
int angle_from_point();
int player_anim_start_turned();
int ball_stop_if_owner();
int anim_wait_frame();
int obj_dist_to_point();
int task_sleep();
int player_strike_loose_ball_at_goal();
int anim_frames_left();
int anim_wait_end();
int player_task_restart();

void special05_run_and_volley(Obj *obj, u8 id) {
    TrailPoint p;
    s32 n;
    s32 dx, dy, dz;
    s32 h;
    s32 d;
    s32 m;

    if (id < 11) {
        n = D_800FC380;
    } else {
        n = D_800FC384;
    }
    ball_forecast_get((u16)n, &p);
    h = angle_from_point(obj, p.x, p.y);
    n -= 12;
    obj->heading = h;
    obj->spin = h;
    player_anim_start_turned(obj, id, 0x66, 0x100, 0x71, 0);
    obj->accel = 0;
    obj->speed = 0;
    ball_stop_if_owner(id);
    anim_wait_frame(obj, 12);
    if (n <= 0) {
        n = 1;
    }
    h = angle_from_point(obj, p.x, p.y);
    obj->heading = h;
    obj->spin = h;
    obj->speed = (obj_dist_to_point(obj, p.x, p.y) - 0x6D3A0) / n;
    if (n > 0) {
        do {
            task_sleep(1);
            n--;
        } while (n != 0);
    }
    dx = (D_800F7D28[23].x - p.x) >> 12;
    dy = (D_800F7D28[23].y - p.y) >> 12;
    dz = (D_800F7D28[23].z - p.z) >> 12;
    d = dx * dx + dy * dy + dz * dz;
    if (D_800F0F42 == 23 && d < 0xA9 && D_800E9780[id] < 0x4840) {
        player_strike_loose_ball_at_goal(obj, id, 0x81);
    }
    m = anim_frames_left(obj) - 20;
    if (m <= 0) {
        m = 1;
    }
    obj->accel = (0x14000 - obj->speed) / m;
    anim_wait_frame(obj, 50);
    obj->accel = -(obj->speed / 8);
    anim_wait_end(obj);
    obj->kick = 0x6A;
    player_task_restart(id);
}
