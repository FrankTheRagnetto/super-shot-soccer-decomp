/* player_hit_loose_ball - When the ball is loose (coming through the air), the player meets it and knocks it on in a direction or toward a spot, with a strength from his ball-control stat; nobody owns it afterwards. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern u8 D_800F0F42; extern u8 D_800F7C71; extern u8 D_800F0EE5;
void ball_touch_record(void *, u8, s32, s32); void match_event_push(s32, u8, s32); void ball_hit_loose(void *, u8, s16, u8);
void player_hit_loose_ball(void *arg0, u8 arg1, s16 arg2, u8 arg3) {
    if (D_800F0F42 == 0x17) {
        D_800F7C71 = arg1;
        ball_touch_record(arg0, arg1, 4, 0);
        D_800F0F42 = 0x17;
        D_800F0EE5 = 0x17;
        match_event_push(3, arg1, 0);
        ball_hit_loose(arg0, arg1, arg2, arg3);
    }
}
