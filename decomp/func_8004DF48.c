/* player_run_anim_keep_stride - Switches a player to another running animation starting on the same step of his stride, so the change of pace looks seamless. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800D2BA8[];
extern u8 D_800D2BC0[];
void player_anim_start_turned(void *, u8, u16, s32, s32, u8);

void player_run_anim_keep_stride(u8 *arg0, u8 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, u16 arg6) {
    u16 anim;
    u16 v;
    u8 idx;

    anim = M2C_FIELD(arg0, u16 *, 0x6E);
    v = arg6;
    if ((anim & 0xFFFE) != arg2) {
        if (anim >= 0x24 && anim < 0x70) {
            idx = arg0[0x73];
            if (!(anim & 1)) {
                v = D_800D2BA8[idx];
            } else {
                v = D_800D2BC0[idx];
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x30) = arg3;
        }
        player_anim_start_turned(arg0, arg1, arg2, 0x100, 0xE3, v);
    }
    M2C_FIELD(arg0, s32 *, 0x2C) = arg5;
    M2C_FIELD(arg0, s32 *, 0x34) = arg4;
}

u8 run_anim_opposite_foot_frame(u8 *arg0, u16 arg1) {
    u16 anim;
    s8 v;
    u8 idx;

    anim = M2C_FIELD(arg0, u16 *, 0x6E);
    v = 0;
    if ((anim & 0xFFFE) == arg1) {
        idx = arg0[0x73];
        if (!(anim & 1)) {
            v = ((s8 *)D_800D2BA8)[idx];
        } else {
            v = ((s8 *)D_800D2BC0)[idx];
        }
    }
    return v;
}
