/* dribble_sprint_touch - While the player in control sprints with the ball, he pushes it ahead with short touches at first and longer ones after a few frames. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[4];
    s16 x4;
    s16 x6;
    u8 pad8[2];
    s16 xA;
    u8 padC[0x2C - 0xC];
    s32 x2C;
    u8 pad30[4];
    s32 x34;
    u8 pad38[0x48 - 0x38];
    s32 x48;
    s32 x4C;
    u8 pad50[0x6E - 0x50];
    u16 x6E;
    u8 pad70[0x80 - 0x70];
    s16 x80;
} Obj;

int dribble_catch_up_ball();
int player_anim_start_turned();
int dribble_push_ball_ahead();
int dribble_follow_through();

void dribble_sprint_touch(Obj *arg0, u8 arg1, u16 arg2) {
    s16 s1;
    s16 s5;
    s32 s3;

    s1 = arg0->x80;
    s5 = arg0->xA;
    if (dribble_catch_up_ball(arg0, arg1, 0x28, 0x180, 0x1210) != -1) {
        arg0->x6 = s1;
        arg0->x4 = s1;
        arg0->x34 = arg0->x48;
        arg0->x2C = arg0->x4C;
        if ((arg0->x6E & 0xFFFE) != 0x28) {
            player_anim_start_turned(arg0, arg1, 0x28, 0x180, 0xE3, 0);
        }
        s3 = 7;
        if (arg2 >= 3) {
            s3 = 0xE;
        }
        dribble_push_ball_ahead(arg0, arg1, s1, s3, 0x1CCC, 0x369D0);
        dribble_follow_through(arg0, arg1, 1, s1, s5, s3, 1);
    }
}
