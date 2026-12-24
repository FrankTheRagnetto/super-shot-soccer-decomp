/* dribble_sprint_turn_back - When the player in control is sprinting or dashing with the ball and asks to go back the way he came, he stops, swivels round with a turning touch and runs off the new way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    s16 heading;
    s16 spin;
    s16 unk08;
    u16 unk0A;
    u8 pad0C[0x2C - 0x0C];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8 pad38[0x4C - 0x38];
    s32 unk4C;
    u8 pad50[0x5C - 0x50];
    s32 unk5C;
    u8 pad60[0x6E - 0x60];
    u16 unk6E;
    u8 pad70[0x7E - 0x70];
    s16 unk7E;
    s16 unk80;
    u8 pad82[0xC9 - 0x82];
    u8 unkC9;
    u8 padCA[0x100 - 0xCA];
} Obj;
u8 anim_frames_left(void *);
void dribble_push_ball_ahead(void *, u8, s16, u16, s32, s32);
u16 angle_diff(s16, s16);
s16 angle_sub_signed(s16, s16);
void player_run_to_ball_point();
void anim_wait_end(void *);
int dribble_catch_up_ball();
int player_anim_start_turned();
void task_sleep();
int dribble_follow_through();

void dribble_sprint_turn_back(Obj *o, u8 idx) {
    u8 kind;
    s16 h;
    s16 a;
    s32 flag;
    s32 turn;
    s32 div;
    s32 n;

    kind = o->unkC9;
    h = o->unk80;
    if (dribble_catch_up_ball(o, idx, 0x34, 0x180, 0x2E69) == -1) {
        return;
    }
    o->speed = 0;
    o->accel = 0;
    if (angle_sub_signed(o->spin, h) <= 0) {
        flag = 0;
        turn = 0xE3;
        a = o->unk0A + 0x71C;
    } else {
        flag = 1;
        turn = -0xE3;
        a = o->unk0A - 0x71C;
    }
    o->spin = a;
    player_anim_start_turned(o, idx, 0x6C, 0x180, 0x88, flag);
    player_run_to_ball_point(o, 8, turn, 0x51EB8);
    task_sleep(8);
    o->spin = h;
    div = anim_frames_left(o);
    if (div == 0) {
        div = 1;
    }
    o->unk7E = (s16)angle_diff(o->unk0A, o->spin) / div;
    o->heading = h;
    o->speed = 0;
    if (kind != 2) {
        o->accel = 0x2000;
        o->unk2C = o->unk4C;
        dribble_push_ball_ahead(o, idx, h, 0x12, 0x1CCC, 0x28F5C);
        anim_wait_end(o);
        n = 0x14;
        if (!(o->unk6E & 1)) {
            n = 8;
        }
        o->spin = h;
        o->heading = h;
        player_anim_start_turned(o, idx, 0x28, 0x180, 0xE3, n);
        dribble_follow_through(o, idx, 1, h, h, 8, 8);
        return;
    }
    o->accel = 0x3000;
    o->unk2C = o->unk5C;
    dribble_push_ball_ahead(o, idx, h, 6, 0x1CCC, 0);
    task_sleep(6);
    dribble_push_ball_ahead(o, idx, h, 0xC, 0x1CCC, 0x369D0);
    anim_wait_end(o);
    n = 0x10;
    if (!(o->unk6E & 1)) {
        n = 4;
    }
    o->spin = h;
    o->heading = h;
    player_anim_start_turned(o, idx, 0x2C, 0x1C0, 0xE3, n);
    dribble_follow_through(o, idx, 1, h, h, 8, 8);
}
