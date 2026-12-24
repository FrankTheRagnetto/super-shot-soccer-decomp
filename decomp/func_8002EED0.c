/* player_pass_kick_move - Plays the whole passing move: picks the kicking animation for the direction, steps the player onto the ball, kicks it to the chosen team-mate or into space, then lets the follow-through finish. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;
    u8 pad02[2];
    s16 f4;
    s16 f6;
    u8 pad08[2];
    s16 fA;
    u8 pad0C[0x18 - 0xC];
    s32 x;
    s32 y;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    s32 f34;
    u8 pad38[0xBF - 0x38];
    u8 unkBF;
    u8 padC0;
    u8 fC1;
    u8 padC2[0x100 - 0xC2];
} Obj;

typedef struct { s32 f0; s16 f4; u8 f6; u8 f7; u16 f8; u16 fA; } Anim;

extern Obj D_800F7D28[];
extern Anim D_800D28D8[];
extern s16 D_800F9560[];

u8 kick_anim_class();
u32 obj_dist2_to_point();
int angle_diff();
void player_anim_start_turned();
void kick_line_up_with_ball();
void task_sleep();
u8 anim_length();
void player_pass_if_owner();
void player_kick_ball();
void anim_wait_end();
void player_anim_start_add_turn();

void player_pass_kick_move(Obj *arg0, u8 arg1, u16 arg2, s16 arg3) {
    s32 mode;
    s32 val;
    u8 fl;
    u8 dir;
    u8 f7;
    u8 k;
    u32 dist;
    Anim *e;
    s16 dx;
    u16 pose;
    u16 pose2;
    u8 n;
    s16 ang;
    u16 i;
    u8 v;

    fl = arg0->unkBF;
    k = kick_anim_class(arg0, arg1, arg3);
    dir = k & 0x80;
    k &= 0xF;
    dist = obj_dist2_to_point(arg0, D_800F7D28[arg2].x, D_800F7D28[arg2].y);
    if (arg2 >= 0x17 || dist > 0x1C6E39) {
        k += 12;
    }
    e = &D_800D28D8[k];
    f7 = e->f7;
    dx = e->f4;
    pose = e->f8;
    n = e->f6 - f7;
    val = e->f0;
    pose2 = pose;
    if (dir) {
        s32 a;
        pose2 = pose + 1;
        dx = -dx;
        a = e->fA;
        ang = (arg3 + a) & 0xFFF;
    } else {
        ang = (arg3 - e->fA) & 0xFFF;
    }
    if (pose == 0xF2 || pose == 0x134) {
        ang = arg0->fA;
    }
    player_anim_start_turned(arg0, arg1, pose2, 0x100, (s16)angle_diff(ang, arg0->fA) / n, (u8)(f7 << 1));
    kick_line_up_with_ball(arg0, arg1, n, arg3, (s16)(ang + dx), val, 0);
    mode = 1;
    arg0->f6 = ang;
    arg0->f24 = 0;
    arg0->f28 = 0x1000;
    arg0->fC1 = n;
    if (arg0->flags & 4) {
        for (i = 0; i < n; i++) {
            task_sleep(1);
            arg0->fC1--;
        }
    } else {
        if (fl & 4) {
            mode = 2;
        }
        for (i = 0; i < n; i++) {
            task_sleep(1);
            arg0->fC1--;
        }
    }
    v = anim_length(pose2);
    if (pose != 0xF2 && pose != 0x134 && arg0->f30 > 0xA000) {
        v = (v >> 2) + 1;
        arg0->f30 = 0xA000;
    }
    arg0->f34 = -arg0->f30 / v;
    if (arg2 < 0x17) {
        player_pass_if_owner(arg0, arg1, mode, (u8)arg2);
    } else {
        player_kick_ball(arg0, arg1, arg3, 0);
    }
    if (pose == 0xF2 || pose == 0x134) {
        arg0->f4 = arg0->fA;
    }
    if (mode != 2) {
        anim_wait_end(arg0);
        arg0->f6 = D_800F9560[arg1];
        player_anim_start_add_turn(arg0, arg1, 0, 0x100, 0xE3, 0);
        task_sleep(1);
    }
}
