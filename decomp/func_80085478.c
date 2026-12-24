/* keeper_run_to_spot_facing_ball - Moves the goalkeeper to the spot he has to reach: he turns on the spot if already there, otherwise runs there forwards, sideways or backwards depending on where the ball is, then faces the ball, stops and starts the given save or stance move. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x2C - 0x0C];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x50 - 0x38];
    s32 unk50;
    u8  pad54[0x70 - 0x54];
    u8  unk70;
    u8  pad71[0x82 - 0x71];
    s16 unk82;
    u8  pad84[0x100 - 0x84];
} Obj;

extern s16 D_800F9560[];

void obj_anim_change();
u32 obj_dist2_to_target(void *);
s16 angle_from_anchor(u16 *);
u16 angle_diff(s16, s16);
s16 angle_sub_signed(s16, s16);
u8 run_anim_matching_start_frame(void *, s8);
void player_anim_start_turned();

s32 keeper_run_to_spot_facing_ball(Obj *o, u8 arg1, u16 arg2, u8 *arg3, s32 arg4) {
    u32 d;
    s16 h;
    s32 sel;
    s32 t;
    s32 side;
    s32 ret;

    ret = -1;
    switch (*arg3) {
    case 0:
        d = obj_dist2_to_target(o);
        h = angle_from_anchor((u16 *)o);
        o->unk82 = h;
        if (d < 0x1210) {
            sel = ((s16)angle_diff(o->unk0A, D_800F9560[arg1]) > 0x100) << 1;
        } else {
            sel = 0x10;
            t = (s16)angle_diff(h, D_800F9560[arg1]);
            if (t > 0x555) {
                sel = 0x28;
            } else if (t > 0x200) {
                sel = 0x11;
            }
        }
        switch (sel) {
        case 0:
            o->spin = D_800F9560[arg1];
            o->accel = 0;
            o->speed = 0;
            obj_anim_change(o, arg1, arg2, 0x100, 0xE3, 0);
            ret = 0;
            break;
        case 2:
            h = D_800F9560[arg1];
            t = (s16)angle_diff(o->unk0A, h);
            if (angle_sub_signed(o->unk0A, D_800F9560[arg1]) < 0) {
                side = 0;
                if (t > 0x38E) {
                    h = o->unk0A + 0x200;
                }
            } else {
                side = 1;
                if (t > 0x38E) {
                    h = o->unk0A - 0x200;
                }
            }
            o->spin = h;
            t = (s16)angle_diff(o->unk0A, D_800F9560[arg1]);
            t = (s16)(t / 14);
            o->accel = 0;
            o->speed = 0;
            player_anim_start_turned(o, arg1, 0x1DE, 0x100, t, side);
            *arg3 = 1;
            break;
        case 0x28:
            o->heading = h;
            o->spin = D_800F9560[arg1];
            o->speed = arg4 >> 1;
            o->accel = 0x5000;
            o->unk2C = arg4;
            obj_anim_change(o, arg1, 0x52, 0x1CC, 0xE3, 0);
            *arg3 = 9;
            break;
        case 0x10:
        case 0x20:
        case 0x30:
        case 0x40:
            o->unk2C = arg4;
            o->spin = h;
            o->heading = h;
            o->accel = o->unk50;
            obj_anim_change(o, arg1, 0x38, 0x1C5, 0xE3, run_anim_matching_start_frame(o, 0));
            *arg3 = 9;
            break;
        case 0x11:
        case 0x21:
        case 0x31:
        case 0x41:
            o->unk2C = arg4;
            o->spin = h;
            o->heading = h;
            o->accel = o->unk50;
            t = (angle_sub_signed(h, D_800F9560[arg1]) < 0) ? 0x3B : 0x3A;
            obj_anim_change(o, arg1, t, 0x1C5, 0xE3, run_anim_matching_start_frame(o, 0));
            *arg3 = 9;
            break;
        }
        break;
    case 1:
        if (o->unk70 & 0x80) {
            o->spin = D_800F9560[arg1];
            o->accel = 0;
            o->speed = 0;
            player_anim_start_turned(o, arg1, arg2, 0x100, 0xE3, 0);
            ret = 0;
        }
        break;
    case 9:
        if (obj_dist2_to_target(o) < 0x1210) {
            o->spin = D_800F9560[arg1];
            o->accel = 0;
            o->speed = 0;
            player_anim_start_turned(o, arg1, arg2, 0x100, 0xE3, 0);
            ret = 0;
        }
        break;
    }
    return ret;
}
