/* special_fx_21_setup - Gets ready the on-screen pieces of the effect for special-shot kind 21 (a rising 3D shape plus one more piece) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
void shotfx_spark_stream_init(void *, u16, u8, u8);
void shotfx_rising_model_init(void *, u16, u8, u8);
void special_fx_21_setup(s32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    *(u16 *)((char *)arg0 + 0x2B8) = arg2;
    arg0[0] = 0x1F800000;
    arg0[1] = 0x1F800024;
    arg0[2] = 0x1F800044;
    arg0[3] = 0x1F800064;
    arg0[4] = 0x1F800084;
    arg0[5] = 0x1F8000A4;
    arg0[6] = 0x1F8000C4;
    arg0[7] = 0x1F8000E4;
    arg0[8] = 0x1F8000F4;
    arg0[0xAA] = 0x1F800100;
    arg0[0xAB] = 0x1F800120;
    arg0[0xAC] = 0x1F800140;
    shotfx_spark_stream_init(arg0, *(u16 *)((char *)arg0 + 0x2B8), arg1[2], arg3);
    shotfx_rising_model_init(arg0 + 0xAA, *(u16 *)((char *)arg0 + 0x2B8), arg1[3], arg3);
}
