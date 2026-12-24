/* special_fx_11_setup - Prepares the pieces of the on-screen effect of special-shot kind 11 (shots 0x21-0x23, owned by team 0 record 9 and team 21 record 8) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
void shotfx_ground_ring_init(void *, u16, u8, u8);
void shotfx_run_band_init(void *, u16, u8, u8);
void shotfx_ball_trail_init(void *, u16, u8, u8);

void special_fx_11_setup(s32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    *(u16 *)((char *)arg0 + 0xC18) = arg2;
    arg0[0] = 0x1F800000;
    arg0[1] = 0x1F800020;
    arg0[0x148] = 0x1F800030;
    arg0[0x149] = 0x1F800050;
    arg0[0x14A] = 0x1F800090;
    arg0[0x14B] = 0x1F8000A0;
    arg0[0x14C] = 0x1F8000A8;
    arg0[0x2D3] = 0x1F8000B4;
    arg0[0x2D2] = 0x1F8000D4;
    shotfx_ground_ring_init(arg0, *(u16 *)((char *)arg0 + 0xC18), arg1[2], arg3);
    shotfx_run_band_init(arg0 + 0x148, *(u16 *)((char *)arg0 + 0xC18), arg1[3], arg3);
    shotfx_ball_trail_init(arg0 + 0x2D2, *(u16 *)((char *)arg0 + 0xC18), arg1[4], arg3);
}
