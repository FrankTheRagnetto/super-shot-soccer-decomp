/* pad_steer_aim - While the player holds the direction pad, slowly turns his aim toward it (within a limit). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u16 D_800F77BC[];
s16 pad_direction_world(s32);
s32 angle_diff(s16, s16);
s32 angle_sub_signed(s16, s16);

s32 pad_steer_aim(s16 *arg0, s16 arg1) {
    s16 var_s0;
    s32 temp_a2;
    s32 var_a3;

    var_a3 = 0;
    temp_a2 = *arg0 & 3;
    if (D_800F77BC[temp_a2] & 0xF000) {
        var_s0 = pad_direction_world(temp_a2);
        if (arg1 < (s16)angle_diff(0, var_s0)) {
            if (angle_sub_signed(arg0[0x40], var_s0) < 0) {
                var_s0 = arg1;
            } else {
                var_s0 = -arg1;
            }
        }
        if ((s16)angle_diff(arg0[0x40], var_s0) < 0xD) {
            arg0[0x40] = var_s0;
        } else {
            if (angle_sub_signed(arg0[0x40], var_s0) < 0) {
                arg0[0x40] += 0xD;
            } else {
                arg0[0x40] -= 0xD;
            }
        }
        var_a3 = 1;
    }
    return var_a3;
}
