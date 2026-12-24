/* ball_dir_to_lead_point_b - Gives the direction from the ball to the spot ahead of a team-mate using the second (set-piece / goalkeeper) pass style, so the kicker can face that way first. */
typedef unsigned char u8; typedef int s32;
int func_8007D448();
void func_8007C5A4(u8 arg0, s32 arg1) {
    func_8007D448(arg0, arg1, 1);
}
