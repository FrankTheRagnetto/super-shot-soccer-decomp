/* special_fx_15_setup - Prepares the pieces of the on-screen effect of special-shot kind 15 (shots 0x2D-0x2F, owned by teams 17 and 30) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
void fx_ground_disc_init(void *, u16, u8, u8);
void fx_matrix_reset(void *, u16, u8, u8);
void shotfx_ground_ring_init(void *, u16, u8, u8);
void special_fx_15_setup(s32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    *(u16 *)((char *)arg0 + 0x71C) = arg2;
    arg0[0] = 0x1F800000;
    arg0[1] = 0x1F800020;
    arg0[2] = 0x1F800040;
    arg0[3] = 0x1F800050;
    arg0[0x60] = 0x1F80005C;
    arg0[0x61] = 0x1F80007C;
    arg0[0x62] = 0x1F80009C;
    arg0[0x63] = 0x1F8000AC;
    arg0[0x64] = 0x1F8000B8;
    arg0[0x7F] = 0x1F8000DC;
    arg0[0x80] = 0x1F8000FC;
    fx_ground_disc_init(arg0, *(u16 *)((char *)arg0 + 0x71C), arg1[2], arg3);
    fx_matrix_reset(arg0 + 0x60, *(u16 *)((char *)arg0 + 0x71C), arg1[3], arg3);
    shotfx_ground_ring_init(arg0 + 0x7F, *(u16 *)((char *)arg0 + 0x71C), arg1[4], arg3);
}
