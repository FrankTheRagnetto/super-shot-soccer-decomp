/* goal_net_mix_right_1_3 - Helper for bending the goal net when the ball hits near one side: puts a net point one third of the way from the right side net toward the hit spot. */
typedef short s16;
s16 func_8007F0F4(s16 arg0) {
    s16 t = 0x1E8 - arg0;
    t = t / 3;
    return 0x1E8 - t;
}
