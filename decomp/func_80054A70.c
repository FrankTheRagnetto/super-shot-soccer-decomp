/* special_fx_13_setup - Prepares the pieces of the on-screen effect of special-shot kind 13 (shots 0x27-0x29, owned by teams 18, 19 and 26) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
void shotfx_ground_ring_init(void *, u16, u8, u8);
void shotfx_ring_aura_init(void *, u16, u8, u8);

void special_fx_13_setup(s32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    *(u16 *)((char *)arg0 + 0xABC) = arg2;
    arg0[0] = 0x1F800000;
    arg0[1] = 0x1F800020;
    arg0[0x148] = 0x1F800030;
    arg0[0x149] = 0x1F800050;
    arg0[0x14A] = 0x1F800070;
    arg0[0x14B] = 0x1F800090;
    arg0[0x14C] = 0x1F8000B0;
    arg0[0x14D] = 0x1F8000C0;
    arg0[0x14F] = 0x1F8000D0;
    arg0[0x14E] = 0x1F8000DC;
    shotfx_ground_ring_init(arg0, *(u16 *)((char *)arg0 + 0xABC) , arg1[2], arg3);
    shotfx_ring_aura_init(arg0 + 0x148, *(u16 *)((char *)arg0 + 0xABC), arg1[3], arg3);
}
