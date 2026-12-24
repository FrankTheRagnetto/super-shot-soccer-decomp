/* line_from_points_unused - Works out the straight line passing through two points; only used by a helper the game never calls. */
typedef int s32;

void line_from_points_unused(s32 *arg0, s32 *arg1, s32 *arg2);

void line_from_points_unused(s32 *arg0, s32 *arg1, s32 *arg2) {
    arg0[0] = arg2[1] - arg1[1];
    arg0[1] = arg1[0] - arg2[0];
    arg0[2] = arg2[0] - arg1[0];
}

