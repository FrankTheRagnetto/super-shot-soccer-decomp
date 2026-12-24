/* goal_net_scale_2_3 - Helper for bending the goal net when the ball hits the top row: the net point below sits at two thirds of the hit height. */
typedef short s16; typedef int s32;
s16 goal_net_scale_2_3(s16 arg0) {
    return (s16) ((arg0 / 3) * 2);
}
