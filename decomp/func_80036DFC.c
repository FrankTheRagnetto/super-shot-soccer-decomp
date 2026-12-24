/* player_free_play_move - Behaviour 2 and 3 of a computer-controlled player: keeps moving him toward his current target spot, choosing to stand, turn on the spot, walk, jog, run or sprint (always sprinting in behaviour 3) with the right animations and turns, so the team keeps its shape and makes its runs. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;     /* 0x04 */
    s16 spin;        /* 0x06 */
    s16 unk08;
    s16 unk0A;       /* 0x0A */
    s16 unk0C;
    u8  pad0E[0x2C - 0x0E];
    s32 unk2C;       /* 0x2C */
    s32 speed;       /* 0x30 */
    s32 accel;       /* 0x34 */
    s32 unk38;
    s32 unk3C;       /* 0x3C */
    s32 unk40[4];    /* 0x40 */
    s32 unk50;       /* 0x50 */
    s32 unk54;       /* 0x54 */
    u8  pad58[0x6E - 0x58];
    u16 unk6E;       /* 0x6E */
    u8  unk70;       /* 0x70 */
    u8  pad71[0x8C - 0x71];
    s32 unk8C;       /* 0x8C */
    u8  pad90[0x100 - 0x90];
} Obj;

extern s16 D_800F9560[];
extern u16 D_800FB536;

u8 rand_byte();
int player_action_changed();
int player_aim_waypoint();
int obj_dist2_to_target();
int angle_from_anchor();
void task_sleep();
u16 move_situation_class();
int obj_anim_change();
void player_anim_start_turned();
u16 angle_diff();
int angle_sub_signed();
int fixed_mul();
u8 run_anim_matching_start_frame(Obj *, s8);
int onside_target_x();
int player_wait_action_frames();
int player_idle_until_situation_changes();
int move_anim_until_class_changes();
int run_to_target_until_class_changes();
int run_turnaround_short();
int run_turnaround_long();
int player_turn_anim_start();

void player_free_play_move(Obj *obj, u8 id) {
    s32 pos;
    s32 a;
    s32 h;
    u16 r;
    s32 k;
    s32 w;
    s32 f;
    s16 d;
    s32 m;

    f = 0;
    while (player_action_changed(obj) == 0) {
        if (f == 1 && D_800FB536 != 4) {
            obj->unk8C = pos;
            a = obj_dist2_to_target(obj);
        } else {
            a = player_aim_waypoint(obj, id, 0);
            f = 0;
        }
        h = angle_from_anchor(obj);
        task_sleep(1);
        r = move_situation_class(obj, id, a, h);
        if (obj->unk02 == 3 && ((r & 0xF8) == 0x20 || (r & 0xF8) == 0x30)) {
            r = (r & 0xF) | 0x40;
        }
        switch (r) {
        case 0:
            obj->spin = D_800F9560[id];
            obj->speed = obj->accel = 0;
            obj_anim_change(obj, id, 0x14, 0x100, 0xE3, 0);
            if (onside_target_x(obj, id, &pos) != 1) {
                f = 0;
            } else {
                f ^= 1;
            }
            player_wait_action_frames(obj, id, (rand_byte() & 3) | 4);
            break;
        case 1:
            obj->spin = D_800F9560[id];
            obj->speed = obj->accel = 0;
            obj_anim_change(obj, id, 0, 0x100, 0xE3, 0);
            if (onside_target_x(obj, id, &pos) != 1) {
                f = 0;
            } else {
                f ^= 1;
            }
            player_wait_action_frames(obj, id, (rand_byte() & 7) + 4);
            break;
        case 2:
            h = D_800F9560[id];
            d = angle_diff(obj->unk0A, h);
            if (angle_sub_signed(obj->unk0A, D_800F9560[id]) < 0) {
                w = 0;
                if (d >= 0x38F) {
                    h = (s16)(obj->unk0A + 0x200);
                }
            } else {
                w = 1;
                if (d >= 0x38F) {
                    h = (s16)(obj->unk0A - 0x200);
                }
            }
            obj->spin = h;
            d = angle_diff(obj->unk0A, D_800F9560[id]);
            obj->speed = obj->accel = 0;
            d = d / 14;
            player_anim_start_turned(obj, id, 0x1DE, 0x100, d, w);
            do {
                if (obj->unk70 & 0x80) {
                    break;
                }
                task_sleep(1);
            } while (obj->unk02 == obj->action);
            break;
        case 0x10:
            obj->spin = h;
            obj->heading = h;
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x4CC);
            obj_anim_change(obj, id, 0x22, 0x200, 0xE3, run_anim_matching_start_frame(obj, 0));
            player_idle_until_situation_changes(obj, id, 8, r);
            break;
        case 0x11:
            if (angle_sub_signed(h, D_800F9560[id]) < 0) {
                k = 0x1CC;
            } else {
                k = 0x1CD;
            }
            obj->spin = h;
            obj->heading = h;
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x4CC);
            obj_anim_change(obj, id, k, 0x200, 0xE3, run_anim_matching_start_frame(obj, k));
            player_idle_until_situation_changes(obj, id, 8, r);
            break;
        case 0x20:
            obj->spin = h;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x800);
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                player_anim_start_turned(obj, id, 0x1FA, 0x159, 0xE3, 0);
                if (move_anim_until_class_changes(obj, id, 4, r, h, 0x30) == -1) {
                    break;
                }
            }
            obj_anim_change(obj, id, 0x30, 0x159, 0xE3, run_anim_matching_start_frame(obj, 0));
            run_to_target_until_class_changes(obj, id, 8, r, h, 0xE3);
            break;
        case 0x21:
            if (angle_sub_signed(h, D_800F9560[id]) < 0) {
                k = 0x32;
            } else {
                k = 0x33;
            }
            obj->spin = h;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x800);
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                player_anim_start_turned(obj, id, 0x1FA, 0x159, 0xE3, 0);
                if (move_anim_until_class_changes(obj, id, 4, r, h, k) == -1) {
                    break;
                }
            }
            obj_anim_change(obj, id, k, 0x159, 0xE3, run_anim_matching_start_frame(obj, k));
            run_to_target_until_class_changes(obj, id, 8, r, h, 0xE3);
            break;
        case 0x28:
            obj->heading = h;
            obj->spin = D_800F9560[id];
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x800);
            obj_anim_change(obj, id, 0x52, 0x133, 0xE3, 0);
            player_idle_until_situation_changes(obj, id, 8, r);
            break;
        case 0x30:
            obj->unk2C = obj->unk40[0];
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                obj->spin = h;
                player_anim_start_turned(obj, id, 0x1FC, 0x180, 0xE3, 0);
                if (move_anim_until_class_changes(obj, id, 4, r, h, 0x34) == -1) {
                    break;
                }
            } else if (angle_diff(obj->unk0A, h) > 0x600) {
                run_turnaround_short(obj, id, h);
            }
            w = run_anim_matching_start_frame(obj, 0);
            obj->spin = h;
            obj_anim_change(obj, id, 0x34, 0x180, 0xE3, w);
            run_to_target_until_class_changes(obj, id, 8, r, h, 0x155);
            break;
        case 0x31:
            if (angle_sub_signed(h, D_800F9560[id]) < 0) {
                k = 0x36;
            } else {
                k = 0x37;
            }
            obj->unk2C = obj->unk40[0];
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                obj->spin = h;
                player_anim_start_turned(obj, id, 0x1FC, 0x180, 0xE3, 0);
                if (move_anim_until_class_changes(obj, id, 4, r, h, k) == -1) {
                    break;
                }
            } else if (angle_diff(obj->unk0A, h) > 0x600) {
                run_turnaround_short(obj, id, h);
            }
            obj->spin = h;
            obj_anim_change(obj, id, k, 0x180, 0xE3, run_anim_matching_start_frame(obj, k));
            run_to_target_until_class_changes(obj, id, 8, r, h, 0x155);
            break;
        case 0x40:
            obj->unk2C = obj->unk54;
            obj->accel = obj->unk50;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                player_turn_anim_start(obj, id, h);
                if (move_anim_until_class_changes(obj, id, 4, r, h, 0x38) == -1) {
                    break;
                }
                if (!(k & 1)) {
                    w = 0x12;
                } else {
                    w = 0x2A;
                }
            } else {
                if (angle_diff(obj->unk0A, h) > 0x600) {
                    run_turnaround_long(obj, id, h);
                }
                w = run_anim_matching_start_frame(obj, 0);
            }
            obj->spin = h;
            obj_anim_change(obj, id, 0x38, 0x1C5, 0xE3, w);
            run_to_target_until_class_changes(obj, id, 8, r, h, 0x1C7);
            break;
        case 0x41:
            if (angle_sub_signed(h, D_800F9560[id]) < 0) {
                k = 0x3A;
            } else {
                k = 0x3B;
            }
            obj->unk2C = obj->unk54;
            obj->accel = obj->unk50;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                player_turn_anim_start(obj, id, h);
                if (move_anim_until_class_changes(obj, id, 4, r, h, k) == -1) {
                    break;
                }
                if (!(k & 1)) {
                    w = 0x12;
                } else {
                    w = 0x2A;
                }
            } else {
                if (angle_diff(obj->unk0A, h) > 0x600) {
                    run_turnaround_long(obj, id, h);
                }
                w = run_anim_matching_start_frame(obj, 0);
            }
            obj->spin = h;
            obj_anim_change(obj, id, k, 0x1C5, 0xE3, w);
            run_to_target_until_class_changes(obj, id, 8, r, h, 0x1C7);
            break;
        }
    }
}
