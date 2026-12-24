/* dribble_cut_turn - When the player in control running with the ball asks for a sharp change of direction, he makes a cutting move to that side with the ball and carries on dribbling the new way. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 a; s32 b; } V2;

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
    u8  pad38[0x40 - 0x38];
    s32 unk40[8];
    u8  pad60[0x6E - 0x60];
    u16 unk6E;
    u8  pad70[0x7E - 0x70];
    s16 unk7E;
    s16 unk80;
} Obj;

extern u8 D_800D2AE8[];
extern u8 D_800D2B18[];
int angle_sub_signed();
void anim_start_by_run_phase();
void dribble_push_ball_ahead_dir();
void move_to_point_in_frames();
void task_sleep();
void player_run_to_ball_point();
void anim_wait_frame();
int fixed_mul();
void dribble_push_ball_ahead();
void anim_wait_end();
void player_anim_start_turned();
int angle_midpoint();
int dribble_follow_through();

void dribble_cut_turn(Obj *arg0, u8 arg1) {
    V2 a;
    V2 b;
    s16 h;
    s16 y;
    s32 s5;
    s32 s4;
    s32 s6;
    s32 a1;

    h = arg0->unk80;
    y = arg0->unk0A;
    if (angle_sub_signed(arg0->spin, h) <= 0) {
        anim_start_by_run_phase(arg0, arg1, D_800D2AE8, 0x38);
        s5 = -0x200;
        s4 = -0xE3;
    } else {
        anim_start_by_run_phase(arg0, arg1, D_800D2B18, 0x38);
        s5 = 0x200;
        s4 = 0xE3;
    }
    if ((arg0->unk6E & 0xFFFE) == 0x5E) {
        dribble_push_ball_ahead_dir(&b, arg0, arg1, y, 6, 0x1CCC, 0x1B4E8);
        a = b;
        move_to_point_in_frames(arg0, &a, 6);
        s4 = 0;
        s6 = 0xC;
        task_sleep(2);
        arg0->spin = h;
        player_run_to_ball_point(arg0, 4, 0, 0x1B4E8);
        anim_wait_frame(arg0, 6);
        arg0->unk7E = 0x71;
    } else {
        dribble_push_ball_ahead_dir(&b, arg0, arg1, y, 9, 0x1CCC, 0x1B4E8);
        a = b;
        move_to_point_in_frames(arg0, &a, 9);
        s6 = 0xC;
        task_sleep(2);
        arg0->spin = h;
        player_run_to_ball_point(arg0, 6, s5, 0x5F92C);
        anim_wait_frame(arg0, 7);
        arg0->unk7E = 0x71;
    }
    arg0->heading = h;
    arg0->speed = fixed_mul(arg0->speed, 0xB33);
    arg0->accel = 0x999;
    arg0->unk2C = arg0->unk40[3];
    dribble_push_ball_ahead(arg0, arg1, (s16)(h + s4), 0xC, 0x1CCC, 0x44444);
    anim_wait_end(arg0);
    if (!(arg0->unk6E & 1)) {
        s6 = 0x24;
    }
    player_anim_start_turned(arg0, arg1, 0x24, 0x180, 0xE3, s6);
    arg0->spin = h;
    arg0->heading = h;
    dribble_follow_through(arg0, arg1, 1, h, (s16)angle_midpoint(h, y), 8, 8);
}
