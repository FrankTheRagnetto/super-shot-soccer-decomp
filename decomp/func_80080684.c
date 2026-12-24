/* keeper_goal_kick_behaviour - The goalkeeper's behaviour at a goal kick: he stands behind the ball, turns his aim with the camera following, then runs up and plays a pass, a short kick or a charged long kick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 dist; s16 ofs; u8 n; u8 pad7; u16 frame; u16 padA; } Kick;
typedef struct {
    u16 flags; u16 unk2;
    s16 unk4; s16 unk6; s16 unk8; s16 unkA;
    u8 padC[0xC];
    s32 x, y, z;
    u8 pad24[8];
    s32 unk2C, unk30, unk34;
    u8 pad38[0x33];
    u8 side;
    u8 pad6C[0x14];
    s16 unk80; u16 unk82;
    u8 pad84[8];
    s32 unk8C, unk90;
    u8 pad94[0x2C];
    u8 unkC0;
    u8 padC1[0x3F];
} Obj;
extern Obj D_800F7D28[];
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u8 D_800F0F42;
extern Kick D_800D28D8[];
extern Kick D_800D29F8[];
void task_sleep();
void player_anim_start_turned();
int anim_length();
int obj_dist2_to_point();
void player_pass_at_restart();
void player_kick_ball();
void player_kick_charged();
int angle_midpoint();
int angle_diff();
void move_to_point_in_frames();
void anim_wait_end();
int fixed_mul();
s32 rcos_v3(s32);
s32 rsin(s32);

extern s8 D_800ECDC8;
extern u8 D_800E9658;
extern u8 D_800FBE5C;
int player_action_changed();
int pad_steer_aim();
void heading_turn_limited();
u8 pad_read_set_piece_command(void *, u8, u8, u16 *, s16);
void player_place_around_ball(void *, u8, s16, s32);
void angle_from_point();
void player_stop_stand();
void ball_stop_if_owner();
int players_settled_check();
void player_run_anim_keep_stride();
void rand_byte();
int rand_below();
void camera_cutscene_end();
void controls_turn_set();
void camera_yaw_set(s16);
int ball_dir_to_lead_point();
void kick_power_hold_frame();

void keeper_goal_kick_behaviour(Obj *o, u8 id)
{
    VECTOR pos;
    u16 target;
    u16 len;
    s16 ang;
    s16 dir2;
    s32 side;
    u8 r;
    u16 i;
    u32 far;
    s32 dir;
    s32 n;
    Kick *d;
    s32 ofs;
    u16 frame;
    s32 dist;
    s32 a;
    s16 b;
    u16 c;
    u8 q;

    ang = -0x400;
    if (D_800F7D28[23].x > 0) {
        ang = 0x400;
    }
    camera_yaw_set(ang);
    o->unk80 = 0;
    controls_turn_set(0);
    o->unk8C = o->x = D_800F7D28[23].x + fixed_mul(rsin(ang), 0x204188);
    o->unk90 = o->y = D_800F7D28[23].y + fixed_mul(rcos_v3(ang), 0x204188);
    o->unk4 = o->unk6 = o->unkA = ang;
    player_stop_stand(o, id);
    ball_stop_if_owner(id);
    while (D_800ECDC8 == 0) {
        task_sleep(1);
    }
    dir2 = D_800F9560[id];
    if (o->flags & 4) {
        o->unkC0 = 0;
        i = 0;
        while (1) {
            if (pad_steer_aim(o, 0x200) == 1 && i > 0xF0) {
                i = 0xF0;
            }
            camera_yaw_set(ang + o->unk80);
            player_place_around_ball(o, id, ang + o->unk80, 0x204188);
            r = pad_read_set_piece_command(o, id, 4, &target, ang + o->unk80);
            if (r != 0) {
                break;
            }
            task_sleep(1);
            i++;
            if (i >= 300) {
                r = 3;
                break;
            }
        }
    } else {
        len = rand_below(0x28) + 0x14;
        angle_from_point(o, 0, 0);
        rand_byte();
        while (players_settled_check(o, id, &len) != 0) {
            heading_turn_limited(o, 0x200, 0x80);
            camera_yaw_set(ang + o->unk80);
            player_place_around_ball(o, id, ang + o->unk80, 0x204188);
            task_sleep(1);
        }
        o->unk6 = o->unk4;
        o->unkC0 = rand_below(10) + 10;
        r = 3;
    }
    dir2 = D_800F9560[id];
    side = o->side;
    if (side == 2) {
        side = D_800E9658 & 1;
    }
    camera_cutscene_end();
    D_800FBE5C = 10;
    switch (r) {
    case 1:
    case 2:
        if (side == 0) {
            dir2 -= 0x38;
        } else {
            dir2 += 0x38;
        }
        o->unk4 = o->unk6 = dir2;
        player_run_anim_keep_stride(o, id, 0x128, 0, 0x400, 0x14000, side);
        while (D_800E9780[id] >= 0x67CA) {
            kick_power_hold_frame(o, r);
        }
        if (target > 0x16 || far > 0x718E4) {
            n = 12;
        } else {
            n = 0;
        }
        o->unk34 = -o->unk30 / 15;
        if (r == 1) {
            obj_dist2_to_point(o, D_800F7D28[target].x, D_800F7D28[target].y);
            d = &D_800D28D8[n];
            dir = ball_dir_to_lead_point((u8)target, fixed_mul(D_800F7D28[target].unk30, 0x800));
        } else {
            d = &D_800D29F8[n];
            dir = (s16)(ang + o->unk80);
        }
        ofs = d->ofs;
        len = d->n;
        frame = d->frame;
        dist = d->dist;
        if (side) {
            ofs = (s16)-ofs;
        }
        a = (s16)angle_midpoint(dir, o->unkA);
        dir2 = (s16)angle_diff(a, o->unkA);
        b = dir2 / len;
        a += ofs;
        pos.vx = D_800F7D28[23].x + fixed_mul(rsin(a), dist);
        pos.vy = D_800F7D28[23].y + fixed_mul(rcos_v3(a), dist);
        c = (d->n << 8) / len;
        o->unk34 = -(o->unk30 / 4);
        o->unk6 = dir;
        player_anim_start_turned(o, id, frame, c, b, side);
        move_to_point_in_frames(o, &pos, (u8)len);
        task_sleep(len);
        q = ((anim_length(frame) - len) >> 1) + 1;
        o->unk34 = -o->unk30 / q;
        D_800F0F42 = id;
        if (r == 1) {
            o->unk6 = ball_dir_to_lead_point((u8)target, fixed_mul(D_800F7D28[target].unk30, 0x800));
            player_pass_at_restart(o, id, (u8)target, 0, 1);
        } else {
            D_800F0F42 = id;
            player_kick_ball(o, id, o->unk6 & 0xFFF, 0);
        }
        break;
    case 3:
    case 4:
        if (side == 0) {
            dir2 -= 0x4F;
        } else {
            dir2 += 0x4F;
        }
        o->unk4 = o->unk6 = dir2;
        player_run_anim_keep_stride(o, id, 0x100, 0, 0x2000, 0x1E000, side);
        for (i = 0; i < 22; i++) {
            kick_power_hold_frame(o, r);
        }
        o->unk34 = -o->unk30 / 15;
        D_800F0F42 = id;
        player_kick_charged(o, id, o->unk6 & 0xFFF, 1);
        break;
    }
    anim_wait_end(o);
    player_stop_stand(o, id);
    while (player_action_changed(o) != 1) {
        task_sleep(1);
    }
}
