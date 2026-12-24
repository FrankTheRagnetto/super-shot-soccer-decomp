/* special_fx_24_setup - Gets ready the on-screen pieces of the effect for special-shot kind 24 (a 3D shape at the shot's target spot, a cloud of up to 30 particles and a rising 3D shape) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
void shotfx_target_model_init(void *, u16, u8, u8);
void shotfx_particles_init(void *, u16, u8, u8);
void shotfx_rising_model_init(void *, u16, u8, u8);
void special_fx_24_setup(s32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    *(u16 *)((char *)arg0 + 0x220) = arg2;
    arg0[4] = 0x1F800000;
    arg0[5] = 0x1F800020;
    arg0[6] = 0x1F800040;
    arg0[0xD] = 0x1F800050;
    arg0[0xB] = 0x1F800060;
    arg0[0xC] = 0x1F800080;
    arg0[0xE] = 0x1F8000A0;
    arg0[0] = 0x1F8000C4;
    arg0[1] = 0x1F8000E4;
    arg0[2] = 0x1F800104;
    shotfx_target_model_init(arg0 + 4, *(u16 *)((char *)arg0 + 0x220), arg1[2], arg3);
    shotfx_particles_init(arg0 + 0xB, *(u16 *)((char *)arg0 + 0x220), arg1[3], arg3);
    shotfx_rising_model_init(arg0, *(u16 *)((char *)arg0 + 0x220), arg1[4], arg3);
}
