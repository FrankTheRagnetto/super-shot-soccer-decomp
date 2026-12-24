/* shot_anim_class - Picks which shooting animation fits: whether the goal is in front of the player or behind him, and which foot or side he strikes from. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
s32 angle_diff(s16, s16);
s32 angle_sub_signed(s16, s16);
u8 run_cycle_phase(u8 *);

u8 shot_anim_class(u8 *arg0, s32 arg1, s16 arg2) {
    s16 d;
    s32 hi;
    u8 n;

    hi = 0;
    d = angle_diff(*(s16 *)(arg0 + 0xA), arg2);
    if (d < 0x555) {
        n = 0;
        if (d < 0xE3) {
            if ((u16)(*(u16 *)(arg0 + 0x6E) - 0x24) < 0x4C) {
                if (run_cycle_phase(arg0) >= 0xD) {
                    hi = -0x80;
                }
            }
        } else if (angle_sub_signed(*(s16 *)(arg0 + 0xA), arg2) < 0) {
            hi = -0x80;
        }
    } else {
        n = 4;
        if (angle_sub_signed(*(s16 *)(arg0 + 0xA), arg2) < 0) {
            hi = -0x80;
        }
    }
    return n | hi;
}
