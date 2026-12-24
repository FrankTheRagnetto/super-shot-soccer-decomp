/* special_fx_31_setup - Gets ready the on-screen pieces of the goalkeeper's special kind 31 (a rising 3D shape, a burst in front of the goal and one more piece) and clears the team's 'keeper caught it' signal. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80102840;
extern s8 D_80102841;

void special_fx_31_setup(void *arg0, void *arg1, u16 arg2, s32 arg3) {
    s32 temp_s5;

    temp_s5 = arg3 & 0xFF;
    M2C_FIELD(arg0, u16 *, 0x7C0) = arg2;
    if (temp_s5 == 1) {
        D_80102840 = 0;
    } else if (temp_s5 == 2) {
        D_80102841 = 0;
    }
    M2C_FIELD(arg0, s32 *, 0) = 0x1F800000;
    M2C_FIELD(arg0, s32 *, 4) = 0x1F800020;
    M2C_FIELD(arg0, s32 *, 8) = 0x1F800040;
    M2C_FIELD(arg0, s32 *, 0x10) = 0x1F800060;
    M2C_FIELD(arg0, s32 *, 0x14) = 0x1F800080;
    M2C_FIELD(arg0, s32 *, 0x18) = 0x1F8000A0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0x1F8000C0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0x1F8000E0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0x1F8000F0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0x1F800100;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x1F80010C;
    M2C_FIELD(arg0, s32 *, 0x5B0) = 0x1F800114;
    M2C_FIELD(arg0, s32 *, 0x5B4) = 0x1F800134;
    M2C_FIELD(arg0, s32 *, 0x5B8) = 0x1F800154;
    M2C_FIELD(arg0, s32 *, 0x5BC) = 0x1F800164;
    M2C_FIELD(arg0, s32 *, 0x5AC) = 0x1F800170;
    shotfx_rising_model_init(arg0, M2C_FIELD(arg0, u16 *, 0x7C0), M2C_FIELD(arg1, u8 *, 2), temp_s5);
    shotfx_ring_aura_init(arg0 + 0x10, M2C_FIELD(arg0, u16 *, 0x7C0), M2C_FIELD(arg1, u8 *, 3), temp_s5);
    shotfx_goal_fx_init(arg0 + 0x5AC, M2C_FIELD(arg0, u16 *, 0x7C0), M2C_FIELD(arg1, u8 *, 4), temp_s5);
}
