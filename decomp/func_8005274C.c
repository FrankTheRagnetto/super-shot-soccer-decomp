/* special_fx_04_setup - Prepares the pieces of the on-screen effect of special-shot kind 4 (a spinning ball flash, 8005A508 and two 8005E224 pieces each with its own reset matrix (fx_matrix_reset_28)) for one team, before special_fx_04_play runs it; kind 4 belongs to teams 16, 18 and 23 (shots 0x0C-0x0E). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_gather_sprites_init();
int shotfx_ball_flash_init();
int shotfx_sprite_trail_init();
int fx_matrix_reset_28();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x5C8))

void special_fx_04_setup(u8 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    ID = arg2;
    W(0x4C) = (void *)0x1F800000;
    W(0x50) = (void *)0x1F800020;
    W(0x54) = (void *)0x1F800040;
    W(0x58) = (void *)0x1F800060;
    W(0x5C) = (void *)0x1F800080;
    W(0x60) = (void *)0x1F8000A0;
    W(0x64) = (void *)0x1F8000C0;
    W(0x68) = (void *)0x1F8000D0;
    W(0x0) = (void *)0x1F8000E0;
    W(0x4) = (void *)0x1F800100;
    W(0x8) = (void *)0x1F800120;
    W(0xC) = (void *)0x1F800140;
    W(0x10) = (void *)0x1F800160;
    W(0x14) = (void *)0x1F800180;
    W(0x18) = (void *)0x1F8001A0;
    W(0x1C) = (void *)0x1F8001C0;
    W(0x20) = (void *)0x1F8001D0;
    W(0x24) = (void *)0x1F8001D8;
    W(0x264) = (void *)0x1F8001E4;
    W(0x268) = (void *)0x1F800204;
    W(0x26C) = (void *)0x1F800224;
    W(0x270) = (void *)0x1F800244;
    W(0x274) = (void *)0x1F800264;
    W(0x278) = (void *)0x1F800284;
    W(0x27C) = (void *)0x1F8002A4;
    W(0x280) = (void *)0x1F8002B4;
    W(0x218) = (void *)0x1F8002C4;
    W(0x21C) = (void *)0x1F8002E4;
    W(0x220) = (void *)0x1F800304;
    W(0x224) = (void *)0x1F800324;
    W(0x228) = (void *)0x1F800344;
    W(0x22C) = (void *)0x1F800364;
    W(0x230) = (void *)0x1F800384;
    W(0x234) = (void *)0x1F8003A4;
    W(0x238) = (void *)0x1F8003B4;
    W(0x23C) = (void *)0x1F8003BC;
    W(0x430) = (void *)0x1F8003C8;
    fx_matrix_reset_28(arg0, ID, arg1[2], arg3);
    shotfx_sprite_trail_init(arg0 + 0x4C, ID, arg1[3], arg3);
    fx_matrix_reset_28(arg0 + 0x218, ID, arg1[4], arg3);
    shotfx_sprite_trail_init(arg0 + 0x264, ID, arg1[5], arg3);
    shotfx_ball_flash_init(arg0 + 0x430, ID, arg1[6], arg3);
    shotfx_gather_sprites_init(arg0 + 0x460, ID, arg1[7], arg3);
}
