/* special_fx_01_setup - Prepares the five pieces of the on-screen effect of special-shot kind 1 (shots 0x03-0x05, owned by teams 4, 21 and 27) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
void fx_cam_model_piece_init(void *, u16, u8, u8);
void fx_sprite_init(void *, u16, u8, u8);
void shotfx_ball_light_rays_init(void *, u16, u8, u8);
void shotfx_ball_trail_init(void *, u16, u8, u8);
void fx_model_piece_init(void *, u16, u8, u8);
void special_fx_01_setup(s32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    *(u16 *)((char *)arg0 + 0x578) = arg2;
    arg0[0] = 0x1F800000;
    arg0[1] = 0x1F800020;
    arg0[3] = 0x1F800040;
    arg0[0x10F] = 0x1F800060;
    arg0[0x10E] = 0x1F800080;
    arg0[0x142] = 0x1F8000A4;
    fx_cam_model_piece_init(arg0, *(u16 *)((char *)arg0 + 0x578), arg1[3], arg3);
    fx_sprite_init(arg0 + 3, *(u16 *)((char *)arg0 + 0x578), arg1[2], arg3);
    shotfx_ball_light_rays_init(arg0 + 0x11, *(u16 *)((char *)arg0 + 0x578), arg1[4], arg3);
    shotfx_ball_trail_init(arg0 + 0x10E, *(u16 *)((char *)arg0 + 0x578), arg1[5], arg3);
    fx_model_piece_init(arg0 + 0x142, *(u16 *)((char *)arg0 + 0x578), arg1[6], arg3);
}
