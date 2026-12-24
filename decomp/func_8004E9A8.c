/* teammate_in_box - Tells whether another team-mate stands inside a box around a point. */
typedef int s32; typedef unsigned char u8;
void team_player_in_box(s32, s32, s32, s32, s32, s32);
void teammate_in_box(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    team_player_in_box(arg0 < 11 ? 1 : 12, arg0, arg1, arg2, arg3, arg4);
}
