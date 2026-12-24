/* corner_take - Behaviour 10: the player taking a corner stands behind the ball, aims with the pad while the camera turns with him, and then passes, crosses or shoots; the computer aims a little at random and always crosses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x6B - 0x38];
    u8  unk6B;
    u8  pad6C[0x80 - 0x6C];
    s16 unk80;
    u8  pad82[0x100 - 0x82];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern s8 D_800ECDC8;
extern u8 D_800FBE5C;
extern s16 D_800F9560[];
s32 point_quadrant_bits(s32, s32, s32, s32);
s32 player_action_changed(void *);
s32 pad_steer_aim(void *, s16);
void player_place_around_ball(void *, u8, s16, s32);
void player_stop_stand(void *, u8);
u8 rand_byte(void);
u8 rand_below(u8);
void camera_cutscene_end(void);
void controls_turn_set(u16);
void camera_yaw_set(s16);
s16 shot_direction_get(s32, u8, s32);
s16 pass_heading_or_cross(s32, u8);
int ball_dir_to_lead_point();
int fixed_mul();
int set_piece_run_up_and_kick();
int pad_read_set_piece_command();
void task_sleep();

void corner_take(Obj *o, u8 idx) {
    s16 a;
    s32 s;
    s32 side;
    u16 i;
    s32 res;
    u8 r;
    u32 n;
    u16 dd;
    u16 tgt;

    D_800F0F42 = 0x17;
    switch (point_quadrant_bits(D_800F7D28[23].x, D_800F7D28[23].y, 0, 0)) {
    case 0:
        a = 0x600;
        s = 0x11C;
        break;
    case 1:
        a = 0xA00;
        s = -0x11C;
        break;
    case 2:
        a = 0x200;
        s = -0x11C;
        break;
    case 3:
        a = 0xE00;
        s = 0x11C;
        break;
    }
    if (o->unk6B == 0) {
        side = 0x155;
    } else {
        side = -0x155;
    }
    player_place_around_ball(o, idx, a + side, 0x204188);
    player_stop_stand(o, idx);
    o->unk80 = s;
    task_sleep(1);
    controls_turn_set(0);
    if (o->flags & 4) {
        for (i = 0; i < 300; i++) {
            if (pad_steer_aim(o, 0x1F4) == 1 && i > 0xF0) {
                i = 0xF0;
            }
            camera_yaw_set(a + o->unk80);
            player_place_around_ball(o, idx, side + (a + o->unk80), 0x204188);
            res = pad_read_set_piece_command(o, idx, 1, &tgt, (s16)(a + o->unk80));
            if (res != 0) {
                goto done;
            }
            task_sleep(1);
        }
        res = 3;
    } else {
        task_sleep(1);
        camera_yaw_set(a + o->unk80);
        player_place_around_ball(o, idx, side + (a + o->unk80), 0x204188);
        while (D_800ECDC8 != 1) {
            task_sleep(1);
        }
        res = 3;
        r = rand_byte();
        n = (r & 7) + 3;
        for (i = 0; i < n; i++) {
            if (r & 8) {
                o->unk80 += 0xD;
            } else {
                o->unk80 -= 0xD;
            }
            camera_yaw_set(a + o->unk80);
            player_place_around_ball(o, idx, side + (a + o->unk80), 0x204188);
            task_sleep(1);
        }
        player_place_around_ball(o, idx, o->spin, 0x204188);
        task_sleep(rand_below(0xF) + 3);
        o->spin = o->heading;
    }
done:
    if (res != 4) {
        camera_cutscene_end();
    }
    D_800FBE5C = 10;
    dd = (a + o->unk80) & 0xFFF;
    switch (res) {
    case 1:
        set_piece_run_up_and_kick(o, idx, ball_dir_to_lead_point((u8)tgt, fixed_mul(D_800F7D28[tgt].speed, 0x800)), 0x11, (u8)tgt);
        break;
    case 2:
        set_piece_run_up_and_kick(o, idx, dd, 0x21, 0x1F);
        break;
    case 3:
        controls_turn_set(dd);
        pass_heading_or_cross((s32)o, idx);
        set_piece_run_up_and_kick(o, idx, dd, 0x31, 0x1F);
        break;
    case 4:
        controls_turn_set(dd);
        shot_direction_get((s32)o, idx, 1);
        set_piece_run_up_and_kick(o, idx, dd, 0x42, 0x1F);
        break;
    }
    o->heading = o->spin = D_800F9560[idx];
    while (player_action_changed(o) != 1) {
        task_sleep(3);
    }
}
