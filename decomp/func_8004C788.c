/* player_first_time_kick - When the ball arrives loose, the player hits it first time: a pass to a team-mate or a kick into space. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;

void ball_touch_record(s32, u8, s32, s32);
void match_event_push(s32, u8, u8);
void ball_pass_to_player(u8, s32);
void ball_pass_to_player_b(u8, s32, s32, s32);
void ball_kick_ground_a(s16, s32, s32);
void ball_kick_dir_fixed(s16, u8);

void player_first_time_kick(s32 arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4) {
    u8 temp;

    temp = D_800F0F42;
    if (temp == 0x17) {
        D_800F7C71 = arg1;
        ball_touch_record(arg0, arg1, 3, 0);
        D_800F0EE5 = D_800F0F42 = temp;
        if (arg2 < 0x17) {
            match_event_push(1, arg1, arg2);
            if (arg4 == 0) {
                ball_pass_to_player(arg2, 0);
            } else {
                ball_pass_to_player_b(arg2, 0, 0, 1);
            }
        } else {
            match_event_push(3, arg1, 0);
            if (arg4 == 0) {
                ball_kick_ground_a(arg3, 8, 1);
            } else {
                ball_kick_dir_fixed(arg3, arg4);
            }
        }
    }
}
