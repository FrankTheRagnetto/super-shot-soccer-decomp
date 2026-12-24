/* cam_angle_step - Turns one camera angle by its turning speed and acceleration, stopping exactly on a target angle if asked to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_801028BC;
s32 angle_sub_signed();
s32 angle_diff();

void cam_angle_step(u16 *arg0, u16 *arg1, u16 *arg2, s16 *arg3, u8 arg4) {
    s32 temp_s0;
    s32 var_s3;
    s32 temp_a0;
    s16 r;

    var_s3 = 0;
    temp_s0 = *arg1 & 0xFFF;
    temp_a0 = temp_s0 + *arg0;
    *arg0 = temp_a0;
    if (D_801028BC & arg4) {
        if (temp_s0 < 0x800) {
            if (angle_sub_signed((s16)temp_a0, *arg3) <= 0) {
                r = angle_diff((s16)*arg0, *arg3);
                var_s3 = temp_s0 >= r;
            }
        } else if (angle_sub_signed((s16)temp_a0, *arg3) >= 0) {
            r = angle_diff((s16)*arg0, *arg3);
            if (r <= 0x1000 - temp_s0) {
                var_s3 = 1;
            }
        }
        if (var_s3 == 1) {
            D_801028BC ^= arg4;
            *arg0 = *arg3;
            *arg2 = 0;
            *arg1 = 0;
        }
    }
    *arg1 += *arg2;
}
