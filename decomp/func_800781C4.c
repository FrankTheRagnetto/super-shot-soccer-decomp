/* cam_axis_step - Moves one camera value by its speed and acceleration, stopping exactly on a target if asked to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_801028D3;

void func_800781C4(s32 *pos, s32 *vel, s32 *acc, s32 *target, u8 mask) {
    s32 old;
    s32 new;

    if (D_801028D3 & mask) {
        if (*vel != 0) {
            if (*target > *pos) {
                if (*vel > 0) {
                    *pos = *pos + *vel;
                } else {
                    *pos = *pos - *vel;
                }
                if (*target > *pos) {
                    goto end;
                }
            } else {
                if (*vel > 0) {
                    *pos = *pos - *vel;
                } else {
                    *pos = *pos + *vel;
                }
                if (*target < *pos) {
                    goto end;
                }
            }
            D_801028D3 ^= mask;
            *pos = *target;
            *acc = 0;
            *vel = 0;
        }
    } else {
        *pos += *vel;
    }
end:
    old = *vel;
    new = old + *acc;
    *vel = new;
    if (*acc < 0) {
        if (old < 0) {
            if (new >= 0) {
                *acc = 0;
                *vel = 0;
            }
        } else if (new < 0) {
            *acc = 0;
            *vel = 0;
        }
    }
}
