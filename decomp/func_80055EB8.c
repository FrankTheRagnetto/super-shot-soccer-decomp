/* special_fx_19_setup - Prepares the effect of special-shot kind 19, the special pass (shots 0x39-0x3B, owned by teams 0, 26 and 29), and clears that team's 'special pass just kicked' trigger. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800FC3E8;
extern s8 D_800FC3E9;

void special_fx_19_setup(void *arg0, void *arg1, u16 arg2, s32 arg3) {
    s32 temp_s1;

    temp_s1 = arg3 & 0xFF;
    M2C_FIELD(arg0, u16 *, 0xB4C) = arg2;
    if (temp_s1 == 1) {
        D_800FC3E8 = 0;
    } else if (temp_s1 == 2) {
        D_800FC3E9 = 0;
    }
    M2C_FIELD(arg0, s32 *, 0) = 0x1F800000;
    M2C_FIELD(arg0, s32 *, 4) = 0x1F800020;
    M2C_FIELD(arg0, s32 *, 0xB3C) = 0x1F800040;
    M2C_FIELD(arg0, s32 *, 0xB40) = 0x1F800060;
    M2C_FIELD(arg0, s32 *, 0xB44) = 0x1F800080;
    shotfx_ball_ribbon_init(arg0, M2C_FIELD(arg0, u16 *, 0xB4C), M2C_FIELD(arg1, u8 *, 2), temp_s1);
    fx_shooter_piece_off(arg0 + 0xB3C, M2C_FIELD(arg0, u16 *, 0xB4C), M2C_FIELD(arg1, u8 *, 3), temp_s1);
}
