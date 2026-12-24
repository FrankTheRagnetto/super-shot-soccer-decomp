/* ball_dir_to_lead_point_b - Gives the direction from the ball to the spot ahead of a team-mate using the second (set-piece / goalkeeper) pass style, so the kicker can face that way first. */
typedef unsigned char u8; typedef int s32;
int ball_aim_to_lead_point();
void ball_dir_to_lead_point_b(u8 arg0, s32 arg1) {
    ball_aim_to_lead_point(arg0, arg1, 1);
}
