/* tackle_from_behind - A defender challenging the ball carrier from behind follows right behind him for 11 frames, then, if still close, has a much smaller chance to win: if he wins the carrier is knocked down and the ball pops ahead, otherwise the tackler falls. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x; s32 y; } V2;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x30 - 0x08];
    s32 speed;
    s32 accel;
    u8  pad38[0x6E - 0x38];
    u16 unk6E;
    u8  pad70[0x100 - 0x70];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u32 D_800EC598[][22];

int angle_between_objects();
int angle_sub_signed();
int run_anim_matching_start_frame();
int player_anim_start_turned();
int point_at_angle_from_obj();
int angle_from_point();
int angle_diff();
int obj_dist2_to_point();
int task_sleep();
int tackle_duel_roll();
int player_knocked_down_by_tackle();
int special_shot_interrupt();
int fixed_mul();
int ball_launch_start();
int tackler_fall_after_miss();
int player_stop_stand();

void tackle_from_behind(Obj *o, u8 p) {
    V2 pt;
    u8 t;
    s32 side;
    u8 n;
    s16 h;
    s32 i;
    s32 g;
    s32 m;
    s16 a;
    u16 k;
    s32 sp;

    t = D_800F0EE5;
    side = angle_sub_signed(o->spin, angle_between_objects(o, D_800F0F42)) < 0;
    n = run_anim_matching_start_frame(o, side) + side;
    if ((D_800F7D28[D_800F0F42].unk6E & 0xFFFE) == 0x38 || (D_800F7D28[D_800F0F42].unk6E & 0xFFFE) == 0x2C) {
        player_anim_start_turned(o, p, 0x42, 0x1C0, 0xE3, n);
    } else {
        player_anim_start_turned(o, p, 0x40, 0x180, 0xE3, n);
    }
    o->spin = D_800F7D28[D_800F0F42].spin;
    k = D_800F7D28[D_800F0F42].heading;
    o->heading = k;
    i = 0;
    sp = D_800F7D28[D_800F0F42].speed;
    h = k;
    o->accel = 0;
    o->speed = sp;
    for (i = 0; i < 11 && D_800F0EE5 == t; i++) {
        point_at_angle_from_obj(&D_800F7D28[t], (s16)(D_800F7D28[t].spin + 0x800), 0x51EB8, &pt);
        g = angle_from_point(o, pt.x, pt.y);
        if ((u32)angle_diff(g, o->spin) < 0x400) {
            o->heading = g;
            if ((u32)obj_dist2_to_point(o, pt.x, pt.y) >= 0x2DA) {
                o->accel = m;
            } else {
                o->accel = 0;
            }
        } else {
            o->heading = h;
            o->accel = -m;
        }
        task_sleep(1);
    }
    if (i >= 11 && D_800EC598[p][t] < 0xA290) {
        if (tackle_duel_roll(p, t, 0x4CC) == 0) {
            if (side == 0) {
                g = (s16)(o->spin - 0x155);
            } else {
                g = (s16)(o->spin + 0x155);
            }
            player_knocked_down_by_tackle(p, t, g & 0xFFF, 1, 0);
            special_shot_interrupt(p);
            ball_launch_start(o->heading, fixed_mul(o->speed, 0x1333), 0, 0, 0x1333, 0);
        } else {
            if (side == 0) {
                g = (s16)(o->spin + 0xE3);
            } else {
                g = (s16)(o->spin - 0xE3);
            }
            tackler_fall_after_miss(o, p, g);
        }
    } else {
        player_stop_stand(o, p);
    }
}
