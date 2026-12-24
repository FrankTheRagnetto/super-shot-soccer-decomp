/* ball_trap_touch_and_follow - The controlling touch of a trap: the ball drops off the player's body toward a spot just ahead of him, he runs with it and takes it at his feet when it is low and close enough; a powerful special shot knocks him over instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Vec2 { s32 x; s32 y; } Vec2;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 f6; s16 f8; s16 fA; u8 padC[0x18 - 0xC];
    s32 x; s32 y; s32 z; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34;
    u8 pad38[0x44 - 0x38]; s32 f44; s32 f48; s32 f4C; u8 pad50[0x6E - 0x50];
    u16 f6E; u8 f70; u8 pad71[3]; s16 f74; u8 pad76[0x100 - 0x76];
} Obj;
extern Obj D_800F7D28[24];
extern s32 D_800FC3E0;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
s32 special_shot_on_touch(u8);
void player_knocked_by_ball(u8);
void ball_touch_record(Obj *, u8, u8, u8);
void match_event_push(u8, u8, u8);
s16 player_wanted_heading();
s16 angle_turn_toward(s16, s16, s16);
s32 fixed_mul(s32, s32);
s32 fixed_div(s32, s32);
s32 SquareRoot0_v3(s32);
Vec2 obj_predict_position(Obj *, u16);
Vec2 predict_position_from(Obj *, u16, s32, s32, s32, Vec2);
s32 rsin(s32);
s32 rcos_v3(s32);
s16 angle_from_point(Obj *, s32, s32);
s32 obj_dist_to_point(Obj *, s32, s32);
s32 start_speed_for_distance(s32, s32, u16);
void task_sleep(s32);
u8 run_anim_matching_start_frame(Obj *, s8);
void player_sprint_anim_set_speed(Obj *, u8, s32, s32, s32, u16);
void player_gain_ball(Obj *, u8, u8);
void dribble_push_ball_ahead(Obj *, u8, s16, u16, s32, s32);
void ball_push_down_if_owner(u8, s32, s32);
u16 angle_diff(s16, s16);

void ball_trap_touch_and_follow(Obj *arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4, s16 arg5, s16 arg6)
{
    Vec2 p;
    s32 n;
    s16 angle;
    s32 kind;
    s32 v;
    s32 w;
    s32 m;
    s32 d;

    if (special_shot_on_touch(arg1) == 1) {
        player_knocked_by_ball(arg1);
        return;
    }
    D_800FC3E0 = 0x10;
    D_800F0EE5 = arg1;
    D_800F7C71 = arg1;
    ball_touch_record(arg0, arg1, 6, 3);
    if (arg1 != 0 && arg1 != 0xB) {
        match_event_push(6, arg1, 0);
    }
    kind = arg0->f6E & 0xFE;
    angle = angle_turn_toward(arg0->fA, angle_turn_toward(arg5, player_wanted_heading(arg0, arg1), 0x100), arg6);
    if (arg3 == 1) {
        arg0->f30 = fixed_mul(arg0->f30, 0xB33);
        arg0->f34 = -(arg0->f30 / arg2);
    } else {
        v = fixed_mul(arg0->f2C, 0xCCC);
        if (v < arg0->f30) {
            arg0->f30 = v;
        }
    }
    arg0->heading = arg0->f6 = angle;
    D_800F7D28[23].f28 = 0x2000;
    D_800F7D28[23].f24 = 0;
    n = SquareRoot0_v3(fixed_div(D_800F7D28[23].z, 0x2000) >> 11);
    if (n == 0) {
        n = 1;
    }
    if (kind == 0xB4) {
        arg0->f74 = 0x800 / n;
    }
    if (kind == 0xB6) {
        arg0->f74 = 0xB00 / n;
    }
    p = obj_predict_position(arg0, arg2);
    m = n - arg2;
    if (m <= 0) {
        m = 1;
    }
    p = predict_position_from(arg0, m, arg0->f30, arg0->f48, arg0->f4C, p);
    p.x -= fixed_mul(rsin(angle), arg4);
    p.y -= fixed_mul(rcos_v3(angle), arg4);
    D_800F7D28[23].heading = angle_from_point(&D_800F7D28[23], p.x, p.y);
    d = obj_dist_to_point(&D_800F7D28[23], p.x, p.y);
    D_800F7D28[23].f34 = -0x999;
    w = start_speed_for_distance(d, 0x999, n);
    if (w > 0x32000) {
        w = 0x32000;
    }
    D_800F7D28[23].f30 = w;
    task_sleep(arg2);
    v = arg0->f30;
    if (v < arg0->f44) {
        v = arg0->f44;
    }
    if (kind == 0xCC || kind == 0xCE) {
        player_sprint_anim_set_speed(arg0, arg1, v, arg0->f48, arg0->f4C, run_anim_matching_start_frame(arg0, 0));
        task_sleep(1);
    } else if (kind != 0xB4) {
        player_sprint_anim_set_speed(arg0, arg1, v, arg0->f48, arg0->f4C, 0);
        task_sleep(1);
    }
    while (1) {
        task_sleep(1);
        if (D_800F0EE5 != arg1) {
            break;
        }
        if (kind == 0xB4 && !(arg0->f70 & 0x80)) {
            player_sprint_anim_set_speed(arg0, arg1, arg0->f44, arg0->f48, arg0->f4C, 0);
        }
        if (D_800F7D28[23].z <= 0x1B4E7 && D_800E9780[arg1] < 0x2E69) {
            if (arg1 != 0 && arg1 != 0xB) {
                player_gain_ball(arg0, 5, arg1);
            }
            dribble_push_ball_ahead(arg0, arg1, arg0->heading, 8, 0x1CCC, 0x369D0);
            ball_push_down_if_owner(arg1, -0xA000, 0);
            return;
        }
        if (D_800E9780[arg1] < 0xB64) {
            p = obj_predict_position(arg0, 8);
            p.x -= fixed_mul(rsin(arg0->heading), 0x44444);
            p.y -= fixed_mul(rcos_v3(arg0->heading), 0x44444);
            D_800F7D28[23].heading = angle_from_point(&D_800F7D28[23], p.x, p.y);
            d = obj_dist_to_point(&D_800F7D28[23], p.x, p.y);
            D_800F7D28[23].f34 = -0x999;
            D_800F7D28[23].f30 = start_speed_for_distance(d, 0x999, 8);
        } else {
            if ((s16)angle_diff(arg0->heading, D_800F9560[arg1]) >= 0xE3) {
                break;
            }
            arg0->heading = D_800F9560[arg1];
        }
    }
}
