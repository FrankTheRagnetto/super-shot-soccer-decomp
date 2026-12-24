/* goal_net_one_third_to_top - Helper for bending the goal net when the ball hits the bottom row: puts the middle net point one third of the way up from the hit spot to the top of the net. */
typedef short s16;
s16 goal_net_one_third_to_top(s16 arg0) {
    s16 q = (s16)(arg0 + 0x12F) / 3;
    return arg0 - q;
}
