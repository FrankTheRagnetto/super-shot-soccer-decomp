/* special_fx_00_setup - Prepares the pieces of the on-screen effect of special-shot kind 0 (8 parts (spinning ball flash, 8005D090, spinning 3D piece on the ball, flat sprite, camera-facing sprite, 8005EBB4, 8006EBEC, 80070E9C) and 20 scratchpad pointers) for one team, before special_fx_00_play runs it; kind 0 belongs to teams 12, 20 (record 8) and 34 (shots 0x00-0x02). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_ball_flash_init();
int fx_sprite3d_init();
int shotfx_ball_ribbon_init();
int shotfx_ball_model_init();
int fx_sprite_init();
int shotfx_ball_light_rays_init();
int fx00_debris_init();
int fx_ground_streak_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x320C))

void special_fx_00_setup(u8 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x34) = (void *)0x1F800024;
    W(0x38) = (void *)0x1F800044;
    W(0x74) = (void *)0x1F800064;
    W(0x78) = (void *)0x1F800084;
    W(0xBB0) = (void *)0x1F8000A4;
    W(0xBCC) = (void *)0x1F8000C4;
    W(0xFF8) = (void *)0x1F8000E4;
    W(0xFFC) = (void *)0x1F800104;
    W(0x1000) = (void *)0x1F800124;
    W(0x1004) = (void *)0x1F800144;
    W(0x1008) = (void *)0x1F800164;
    W(0x100C) = (void *)0x1F800174;
    W(0x1010) = (void *)0x1F80017C;
    W(0x1C68) = (void *)0x1F800188;
    W(0x1C6C) = (void *)0x1F8001A8;
    W(0x1C70) = (void *)0x1F8001C8;
    W(0x1C74) = (void *)0x1F8001E8;
    W(0x1C78) = (void *)0x1F8001F8;
    W(0x1C7C) = (void *)0x1F800200;
    shotfx_ball_flash_init(arg0, ID, arg1[2], arg3);
    shotfx_ball_ribbon_init(arg0 + 0x74, ID, arg1[3], arg3);
    shotfx_ball_model_init(arg0 + 0xBB0, ID, arg1[4], arg3);
    fx_sprite_init(arg0 + 0xBCC, ID, arg1[6], arg3);
    fx_sprite3d_init(arg0 + 0x30, ID, arg1[5], arg3);
    shotfx_ball_light_rays_init(arg0 + 0xC04, ID, arg1[7], arg3);
    fx00_debris_init(arg0 + 0xFF8, ID, arg1[8], arg3);
    fx_ground_streak_init(arg0 + 0x1C68, ID, arg1[9], arg3);
}
