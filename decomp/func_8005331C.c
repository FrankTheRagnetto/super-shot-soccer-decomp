/* special_fx_07_setup - Prepares the pieces of the on-screen effect of special-shot kind 7 (a full-screen colour wash, 8005D090, two glowing pictures on the ball, a sparkle on the ball, a black-out, 8005EBB4 and 80070E9C) for one team, before special_fx_07_play runs it; kind 7 belongs to team 8 (record 5) and team 33 (record 1), both in slot 6 (shots 0x15-0x16). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_ball_sparkle_init();
int shotfx_ball_ribbon_init();
int shotfx_ball_light_rays_init();
int fx_ball_glow_init();
int fx_screen_fill_init();
int fx_blackout_init();
int fx_ground_streak_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x24F8))

void special_fx_07_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0xF54) = (void *)0x1F800000;
    W(0xF58) = (void *)0x1F800020;
    W(0xF5C) = (void *)0x1F800040;
    W(0xF60) = (void *)0x1F800060;
    W(0xF64) = (void *)0x1F800070;
    W(0xF68) = (void *)0x1F800078;
    W(0x8) = (void *)0x1F800084;
    W(0xC) = (void *)0x1F8000A4;
    W(0xB44) = (void *)0x1F8000C4;
    W(0xB4C) = (void *)0x1F8000E8;
    W(0xB54) = (void *)0x1F80010C;
    W(0x0) = (void *)0x1F800130;
    fx_screen_fill_init(arg0, ID, arg1[2], arg3);
    shotfx_ball_ribbon_init(arg0 + 0x8, ID, arg1[3], arg3);
    fx_ball_glow_init(arg0 + 0xB44, ID, arg1[4], arg3);
    fx_ball_glow_init(arg0 + 0xB4C, ID, arg1[5], arg3);
    shotfx_ball_sparkle_init(arg0 + 0xB54, ID, arg1[6], arg3);
    fx_blackout_init(arg0 + 0xB5C, ID, arg1[7], arg3);
    shotfx_ball_light_rays_init(arg0 + 0xB60, ID, arg1[8], arg3);
    fx_ground_streak_init(arg0 + 0xF54, ID, arg1[9], arg3);
}
