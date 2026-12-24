/* lead_distance_by_speed - Scales how far ahead of a team-mate a pass is aimed by how fast that team-mate is running (faster runner, longer lead). */
typedef int s32;
extern s32 D_800DCA18[];
extern s32 D_800DCB38[];
s32 fixed_mul(s32, s32);
s32 lead_distance_by_speed(s32 arg0, s32 arg1, s32 arg2) {
    arg1 -= 0x10000;
    if (arg1 < 0) {
        arg1 = 0;
    }
    arg1 /= 0x4000;
    if (arg1 >= 8) {
        arg1 = 7;
    }
    if (arg2 == 0) {
        arg0 = fixed_mul(arg0, D_800DCA18[arg1]);
    } else {
        arg0 = fixed_mul(arg0, D_800DCB38[arg1]);
    }
    return arg0;
}
