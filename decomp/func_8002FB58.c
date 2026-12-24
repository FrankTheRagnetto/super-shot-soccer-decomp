/* kick_anim_class - Picks which kicking animation fits a pass or shot: how much the player must turn to the target, which side, and which foot he is on while running. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
s32 angle_diff(s16, s16);
s32 angle_sub_signed(s16, s16);
u8 run_cycle_phase(u8 *);

u8 kick_anim_class(u8 *arg0, s32 arg1, s16 arg2) {
    s16 d;
    s32 hi;
    u8 n;
    u8 v;

    hi = 0;
    d = angle_diff(*(s16 *)(arg0 + 0xA), arg2);
    n = 0;
    if (d > 0x200) {
        n = 3;
    }
    if (d > 0x400) {
        n += 3;
    }
    if (d > 0x600) {
        n += 3;
    }
    if (n < 3) {
        if (arg0[0x6B] == 1) {
            hi = -0x80;
        }
    } else if (angle_sub_signed(*(s16 *)(arg0 + 0xA), arg2) < 0) {
        hi = -0x80;
    }
    if ((u16)(*(u16 *)(arg0 + 0x6E) - 0x24) < 0x4C) {
        n++;
        v = run_cycle_phase(arg0);
        if (hi > 0) {
            if (v >= 0xC) {
                v -= 0xC;
            } else {
                v += 0xC;
            }
        }
        if ((u8)(v - 2) < 0xD) {
            n++;
        }
    }
    return n | hi;
}
