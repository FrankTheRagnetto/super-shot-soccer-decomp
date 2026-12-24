/* keeper_position_behaviour - The goalkeeper's normal behaviour while he guards the goal: he keeps moving to his best spot by standing, turning, stepping, side-stepping, jogging or running, always ready to react to the ball. */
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
    u8  pad71[0xD3 - 0x71];
    u8  unkD3;
    u8  unkD4;
    u8  unkD5;
    u8  padD6[0x100 - 0xD6];
} Obj;

extern s16 D_800F9560[];

u8 rand_byte();
int player_action_changed();
int player_aim_waypoint();
int angle_from_anchor();
int keeper_watch_and_react();
u16 keeper_position_move_pick();
int obj_anim_change();
void player_anim_start_turned();
u16 angle_diff();
int angle_sub_signed();
int fixed_mul();
u8 run_anim_matching_start_frame(Obj *, s8);
int keeper_continue_move();
int keeper_wait_move_start();
int keeper_run_with_lean();
int keeper_turn_around_jog();
int keeper_turn_around_run();
int player_turn_anim_start();
int SquareRoot0_v3();

void keeper_position_behaviour(Obj *obj, u8 id) {
    VECTOR unused;
    s32 pos;
    s32 a;
    s32 h;
    u16 r;
    u8 k;
    s16 d;
    s32 t;
    s32 m;

    obj->unkD3 = rand_byte();
    obj->unkD4 = rand_byte();
    obj->unkD5 = rand_byte();
    while (player_action_changed(obj) == 0) {
        pos = player_aim_waypoint(obj, id, 0);
        h = angle_from_anchor(obj);
        if (keeper_watch_and_react(obj, id, 1) == 1) {
            return;
        }
        r = keeper_position_move_pick(obj, id, pos, h);
        switch (r) {
        case 0:
            obj->spin = D_800F9560[id];
            obj->speed = obj->accel = 0;
            obj_anim_change(obj, id, 0x1B4, 0x100, 0xE3, 0);
            if (keeper_watch_and_react(obj, id, 4) == 1) {
                return;
            }
            break;
        case 1:
            obj->spin = D_800F9560[id];
            obj->speed = obj->accel = 0;
            obj_anim_change(obj, id, 0, 0x100, 0xE3, 0);
            if (keeper_watch_and_react(obj, id, 8) == 1) {
                return;
            }
            break;
        case 2:
            h = D_800F9560[id];
            d = angle_diff(obj->unk0A, h);
            if (angle_sub_signed(obj->unk0A, D_800F9560[id]) < 0) {
                a = 0;
                if (d >= 0x38F) {
                    h = (s16)(obj->unk0A + 0x200);
                }
            } else {
                a = 1;
                if (d >= 0x38F) {
                    h = (s16)(obj->unk0A - 0x200);
                }
            }
            obj->spin = h;
            d = angle_diff(obj->unk0A, D_800F9560[id]);
            obj->speed = obj->accel = 0;
            d = d / 14;
            player_anim_start_turned(obj, id, 0x1DE, 0x100, d, a);
            while (!(obj->unk70 & 0x80)) {
                if (keeper_watch_and_react(obj, id, 3) == 1) {
                    return;
                }
            }
            break;
        case 0x10:
            obj->spin = h;
            obj->heading = h;
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x4CC);
            obj_anim_change(obj, id, 0x22, 0x200, 0xE3, run_anim_matching_start_frame(obj, 0));
            keeper_continue_move(obj, id, r);
            break;
        case 0x20:
            obj->spin = h;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x800);
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x1B4 || m == 0) {
                obj->heading = h;
                player_anim_start_turned(obj, id, 0x1FA, 0x100, 0xE3, 0);
                if (keeper_wait_move_start(obj, id, 4, r, h) == -1) {
                    break;
                }
            }
            obj_anim_change(obj, id, 0x30, 0x159, 0xE3, run_anim_matching_start_frame(obj, 0));
            keeper_run_with_lean(obj, id, 8, r, h, 0xE3);
            break;
        case 0x28:
            obj->heading = h;
            obj->spin = D_800F9560[id];
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = fixed_mul(obj->unk40[0], 0x800);
            obj_anim_change(obj, id, 0x52, 0x133, 0xE3, 0);
            keeper_continue_move(obj, id, r);
            break;
        case 0x30:
            obj->unk2C = obj->unk40[0];
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x1B4 || m == 0) {
                obj->heading = h;
                obj->spin = h;
                player_anim_start_turned(obj, id, 0x1FC, 0x100, 0xE3, 0);
                if (keeper_wait_move_start(obj, id, 4, r, h) == -1) {
                    break;
                }
            } else if (angle_diff(obj->unk0A, h) > 0x600) {
                keeper_turn_around_jog(obj, id, h);
            }
            a = run_anim_matching_start_frame(obj, 0);
            obj->spin = h;
            obj_anim_change(obj, id, 0x34, 0x180, 0xE3, a);
            keeper_run_with_lean(obj, id, 8, r, h, 0x155);
            break;
        case 0x11:
        case 0x21:
        case 0x31:
            if (angle_sub_signed(h, D_800F9560[id]) < 0) {
                k = 0x5C;
            } else {
                k = 0x5D;
            }
            t = SquareRoot0_v3(pos) << 12;
            t /= 8;
            obj->unk2C = (t < obj->unk40[0]) ? t : obj->unk40[0];
            obj->accel = obj->unk3C;
            obj->spin = D_800F9560[id];
            obj->heading = h;
            run_anim_matching_start_frame(obj, k);
            obj_anim_change(obj, id, k, 0x180, 0xE3, 0);
            if (keeper_watch_and_react(obj, id, 8) == 1) {
                return;
            }
            break;
        case 0x40:
            obj->unk2C = obj->unk54;
            obj->accel = obj->unk50;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x1B4 || m == 0) {
                player_turn_anim_start(obj, id, h);
                if (keeper_wait_move_start(obj, id, 4, r, h) == -1) {
                    break;
                }
                if (!(k & 1)) {
                    a = 0x12;
                } else {
                    a = 0x2A;
                }
            } else {
                if (angle_diff(obj->unk0A, h) > 0x600) {
                    keeper_turn_around_run(obj, id, h);
                }
                a = run_anim_matching_start_frame(obj, 0);
            }
            obj->spin = h;
            obj_anim_change(obj, id, 0x38, 0x1C5, 0xE3, a);
            keeper_run_with_lean(obj, id, 8, r, h, 0x1C7);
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
            if (m == 0x1B4 || m == 0) {
                player_turn_anim_start(obj, id, h);
                if (keeper_wait_move_start(obj, id, 4, r, h) == -1) {
                    break;
                }
                if (!(k & 1)) {
                    a = 0x12;
                } else {
                    a = 0x2A;
                }
            } else {
                if (angle_diff(obj->unk0A, h) > 0x600) {
                    keeper_turn_around_run(obj, id, h);
                }
                a = run_anim_matching_start_frame(obj, 0);
            }
            obj->spin = h;
            obj_anim_change(obj, id, k, 0x1C5, 0xE3, a);
            keeper_run_with_lean(obj, id, 8, r, h, 0x1C7);
            break;
        }
    }
}
