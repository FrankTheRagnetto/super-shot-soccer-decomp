/* line_cross_segment_unused - Checks whether two points lie on opposite sides of a line and if so finds the crossing point; leftover code the shipped game never calls. */
typedef int s32;

s32 fixed_mul(s32, s32);
void line_intersect_unused(s32 *, s32 *, s32);
void line_from_points_unused(s32 *arg0, s32 *arg1, s32 *arg2);

void line_from_points_unused(s32 *arg0, s32 *arg1, s32 *arg2);

s32 line_cross_segment_unused(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    s32 tmp[3];
    s32 a;
    s32 b;

    a = fixed_mul(arg0[0], arg1[0]);
    a += fixed_mul(arg0[1], arg1[1]);
    b = fixed_mul(arg0[0], arg2[0]);
    if (fixed_mul(a, b + fixed_mul(arg0[1], arg2[1])) >= 0) {
        return 0;
    }
    line_from_points_unused(tmp, arg1, arg2);
    line_intersect_unused(arg0, tmp, arg3);
    return 1;
}
