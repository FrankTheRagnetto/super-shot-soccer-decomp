/* special_fx_32_setup - Prepares the three on-screen pieces of the effect of special-move kind 32 (the team-spirit move of Paraguay, Germany and Tunisia, probably "Gods Voice" / "German Spirit" / "African Soul") for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_fullscreen_flash_init();
int fx_sprite_piece_init_tbl();
int fx_sprite_piece_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x6C))

void special_fx_32_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x8) = (void *)0x1F800024;
    fx_sprite_piece_init_tbl(arg0, ID, arg1[2], arg3);
    fx_sprite_piece_init(arg0 + 0x8, ID, arg1[3], arg3);
    shotfx_fullscreen_flash_init(arg0 + 0x10, ID, arg1[4], arg3);
}
