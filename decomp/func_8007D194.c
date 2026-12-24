/* pass_lead_scale_by_dist_angle - Scales how far ahead of a running team-mate a pass is aimed: the further away he is and the more his run crosses the ball's line, the smaller the lead (from about 3.8 times down to 0.4), with a second table for the special/second kind of pass. */
typedef short s16; typedef int s32;
extern s32 D_800DC918[][8];
extern s32 D_800DCA38[][8];
s32 angle_diff(s32, s32);
s32 fixed_mul(s32, s32);

s32 pass_lead_scale_by_dist_angle(s32 arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 a;
    s32 i;

    i = arg0 / 0x200000;
    if (i >= 8) {
        i = 7;
    }
    a = angle_diff(arg1, arg2);
    if (a >= 0x800) {
        a = 0x7F4;
    }
    a >>= 8;
    if (arg3 == 0) {
        arg0 = fixed_mul(arg0, D_800DC918[i][a]);
    } else {
        arg0 = fixed_mul(arg0, D_800DCA38[i][a]);
    }
    return arg0;
}
