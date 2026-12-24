/* run_to_ball_arrival_spot - Sends a player to the spot where the moving ball will arrive, at the speed needed to get there in time (jog, run or sprint), or stops him if he is already there; tells the caller which of these happened. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 unk06;
    u8 pad08[0x2C - 0x08];
    s32 unk2C; s32 speed; s32 accel; s32 unk38; s32 unk3C; s32 unk40;
    u8 pad44[0x54 - 0x44];
    s32 unk54;
    u8 pad58[0x6C - 0x58];
    u16 unk6C; u16 unk6E;
    u8 pad70[0x8C - 0x70];
    s32 unk8C; s32 unk90;
    u8 pad94[0x100 - 0x94];
} Obj;
extern Obj D_800F7D28[];
extern s16 D_800F9560[];
int angle_from_point();
int obj_dist_to_point();
int ball_straight_at_player_check_unused();
int player_in_run_anim();
int player_run_anim_set_accel();
int run_anim_matching_start_frame();
int player_anim_start_turned();
int angle_diff();
int fixed_mul();
int player_stop_stand();

s32 run_to_ball_arrival_spot(Obj *arg0, u8 arg1, u16 arg2) {
    s32 bx;
    s32 by;
    s32 dist;
    s32 spd;
    s32 lim;
    s16 d;
    s32 cap;
    s32 ang;
    s16 r;
    s32 pose;
    s32 ret;

    bx = D_800F7D28[23].unk8C;
    by = D_800F7D28[23].unk90;
    ang = angle_from_point(arg0, bx, by);
    arg0->heading = ang;
    arg0->unk06 = ang;
    dist = obj_dist_to_point(arg0, bx, by);
    if (ball_straight_at_player_check_unused(arg0, arg1) == 0) {
        if (player_in_run_anim(arg0) == -1) {
            player_run_anim_set_accel(arg0, arg1, arg0->unk38, arg0->unk3C, arg0->unk40, 0xC);
            ret = 1;
        } else {
        if ((arg0->unk6E & 0xFFFE) != 0x34) {
            player_anim_start_turned(arg0, arg1, 0x34, 0x180, 0xE3, run_anim_matching_start_frame(arg0, 0));
        }
        arg0->accel = arg0->unk3C;
        arg0->unk2C = arg0->unk40;
        ret = 1;
        }
        return ret;
    }
    r = angle_diff((s16)(D_800F9560[arg1] + 0x800), D_800F7D28[23].heading);
    lim = 0x22222;
    if (r < 0xB) {
        lim = 0xA3D70;
    }
    if (lim < dist) {
        d = D_800F7D28[23].unk6C - arg2;
        if (d <= 0) {
            d = 1;
        }
        spd = dist / d;
        cap = fixed_mul(arg0->unk54, 0x1666);
        if (cap < spd) {
            spd = cap;
        }
        arg0->speed = spd;
        arg0->unk2C = spd;
        arg0->accel = 0;
        if (spd < 0x17000) {
            pose = 0x30;
            spd = 0x159;
        } else {
            pose = 0x38;
            if (spd < 0x1ACCC) {
                pose = 0x34;
                spd = 0x180;
            } else {
                spd = 0x1C5;
            }
        }
        player_anim_start_turned(arg0, arg1, pose, (u16)spd, 0xE3, run_anim_matching_start_frame(arg0, 0));
        return 2;
    }
    arg0->unk06 = D_800F9560[arg1];
    player_stop_stand(arg0, arg1);
    return 0;
}
