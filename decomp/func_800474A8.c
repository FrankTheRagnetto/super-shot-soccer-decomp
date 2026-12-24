/* special04_pop_up_and_strike - Special kind 4: the player flicks the ball straight up in the air and, if it comes down at the right height and close to him, strikes it at goal before it lands. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u32 D_800E9780[];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern u8 D_800F7D28[];
extern s32 D_800F9448;
int player_reach_ball_for_kick();
int player_task_restart();
void special_shot_start();
int angle_from_attacked_goal();
int angle_diff();
void player_anim_start_turned();
void kick_line_up_with_ball();
void anim_wait_frame();
void crowd_react_strike();
void ball_launch_start();
void ball_touch_record();
void player_strike_loose_ball_at_goal();
void anim_wait_end();

void special04_pop_up_and_strike(u8 *arg0, u8 i) {
    s32 t;
    s32 r;

    s32 v;
    s32 pad[2];


    t = arg0[0xD1];
    if (player_reach_ball_for_kick(arg0, i, 0x2341) == -1) {
        arg0[0xD1] = 0x6A;
        player_task_restart(i);
        return;
    }
    special_shot_start(i, t);
    r = angle_from_attacked_goal(arg0, i);
    *(s16 *)(arg0 + 6) = r;
    v = (s16)angle_diff(r, *(s16 *)(arg0 + 0xA));
    player_anim_start_turned(arg0, i, 0xA8, 0x80, v / 16, 0);
    kick_line_up_with_ball(arg0, i, 0x10, r, (s16)(r + 0x105), 0x508DF, 1);
    anim_wait_frame(arg0, 8);
    *(s16 *)(arg0 + 4) = r;
    if (i == D_800F0EE5) {
        crowd_react_strike();
        *(s32 *)(arg0 + 0x30) = 0;
        *(s32 *)(arg0 + 0x34) = 0;
        ball_launch_start(r, 0, 0, 0x28000, 0x1000, 1);
        D_800F7D28[0x17D1] = 4;
        D_800F7D28[0x17D0] = i;
        D_800F0F42 = 0x17;
        D_800F7C71 = i;
        ball_touch_record(arg0, i, 6, 3);
    }
    anim_wait_frame(arg0, 0x28);
    *(s16 *)(arg0 + 0x74) = 0x100;
    anim_wait_frame(arg0, 0x2C);
    if (i == D_800F0EE5) {
        if (D_800E9780[i] < 0x4840) {
            if (D_800F9448 > 0x155554) {
                if (D_800F9448 <= 0x1DDDDC) {
                    player_strike_loose_ball_at_goal(arg0, i, 0x82);
                }
            }
        }
    }
    anim_wait_end(arg0);
    arg0[0xD1] = 0x6A;
    player_task_restart(i);
}
