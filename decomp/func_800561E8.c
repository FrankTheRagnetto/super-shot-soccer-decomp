/* special_fx_20_setup - Gets ready the on-screen pieces of the effect for special-shot kind 20 (a rising 3D shape, a trail behind the ball and a third 3D piece) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { s32 a[0x48]; u16 h; } S;
void shotfx_rising_model_init(void *, u16, u8, u8);
void shotfx_ball_trail_init(void *, u16, u8, u8);
void fx_piece_reset_0x3C(void *, u16, u8, u8);
void special_fx_20_setup(S *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    arg0->h = arg2;
    arg0->a[0] = 0x1F800000;
    arg0->a[1] = 0x1F800020;
    arg0->a[2] = 0x1F800040;
    arg0->a[5] = 0x1F800060;
    arg0->a[4] = 0x1F800080;
    arg0->a[0x38] = 0x1F8000A4;
    arg0->a[0x39] = 0x1F8000C4;
    arg0->a[0x3A] = 0x1F8000E4;
    arg0->a[0x3B] = 0x1F800104;
    arg0->a[0x3C] = 0x1F800114;
    shotfx_rising_model_init(arg0, arg0->h, arg1[2], arg3);
    shotfx_ball_trail_init(&arg0->a[4], arg0->h, arg1[3], arg3);
    fx_piece_reset_0x3C(&arg0->a[0x38], arg0->h, arg1[4], arg3);
}
