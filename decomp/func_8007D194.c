/* pass_lead_scale_by_dist_angle - Scales how far ahead of a running team-mate a pass is aimed: the further away he is and the more his run crosses the ball's line, the smaller the lead (from about 3.8 times down to 0.4), with a second table for the special/second kind of pass. */
typedef short s16; typedef int s32;
extern s32 D_800DC918[][8];
extern s32 D_800DCA38[][8];
s32 func_8004CB38(s32, s32);
s32 func_80075D48(s32, s32);

s32 func_8007D194(s32 arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 a;
    s32 i;

    i = arg0 / 0x200000;
    if (i >= 8) {
        i = 7;
    }
    a = func_8004CB38(arg1, arg2);
    if (a >= 0x800) {
        a = 0x7F4;
    }
    a >>= 8;
    if (arg3 == 0) {
        arg0 = func_80075D48(arg0, D_800DC918[i][a]);
    } else {
        arg0 = func_80075D48(arg0, D_800DCA38[i][a]);
    }
    return arg0;
}
