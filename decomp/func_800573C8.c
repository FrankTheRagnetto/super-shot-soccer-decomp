/* special_fx_26_setup - Prepares the two on-screen pieces of the effect of special-move kind 26 (a no-ball move of Saudi Arabia, Sweden and Japan, probably "Desert Storm" / "Blizzard" / "Kamikaze") for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_rising_model_init();
int fx26_scrolling_tiles_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x2F0))

void special_fx_26_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x2E0) = (void *)0x1F800024;
    W(0x2E4) = (void *)0x1F800044;
    W(0x2E8) = (void *)0x1F800064;
    fx26_scrolling_tiles_init(arg0, ID, arg1[2], arg3);
    shotfx_rising_model_init(arg0 + 0x2E0, ID, arg1[3], arg3);
}
