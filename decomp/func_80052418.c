/* special_fx_03_setup - Prepares the pieces of the on-screen effect of special-shot kind 3 (a spinning ball flash, 8005A508, a spark cloud on the ball and the ball trail) for one team, before special_fx_03_play runs it; kind 3 belongs to teams 4 (slot 2), 6 (slot 1) and 24 (shots 0x09-0x0B). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_gather_sprites_init();
int shotfx_ball_flash_init();
int shotfx_ball_trail_init();
int shotfx_ball_sparkcloud_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x43C))

void special_fx_03_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x19C) = (void *)0x1F800024;
    W(0x198) = (void *)0x1F800044;
    W(0x268) = (void *)0x1F800068;
    W(0x26C) = (void *)0x1F80008C;
    W(0x270) = (void *)0x1F8000AC;
    shotfx_ball_flash_init(arg0, ID, arg1[2], arg3);
    shotfx_gather_sprites_init(arg0 + 0x30, ID, arg1[3], arg3);
    shotfx_ball_sparkcloud_init(arg0 + 0x268, ID, arg1[5], arg3);
    shotfx_ball_trail_init(arg0 + 0x198, ID, arg1[4], arg3);
}
