/* ball_kick_to_point_marked - Kicks the ball in a quiet arc to a spot on the pitch and marks it with a special kind, for special passes to a team-mate. (name and description are a best reading, not yet confirmed) */
typedef int s32; typedef unsigned char u8;
s32 ball_kick_to_point(s32, u8, s32, s32, s32, s32);
void ball_set_kicker(u8, u8, u8);
s32 ball_kick_to_point_marked(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 r = ball_kick_to_point(arg0, arg1, arg2, arg3, arg4, 1);
    ball_set_kicker(arg1, 0, arg5);
    return r;
}
