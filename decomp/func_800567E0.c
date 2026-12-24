/* special_fx_22_setup - Prepares the three on-screen pieces of the effect of special-move kind 22, the "Charge" tackle of Uruguay, Costa Rica and Argentina, for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_rising_model_init();
int shotfx_run_streak_init();
int shotfx_ring_aura_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x678))

void special_fx_22_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x4) = (void *)0x1F800020;
    W(0x8) = (void *)0x1F800040;
    W(0xC) = (void *)0x1F800060;
    W(0x10) = (void *)0x1F800070;
    W(0x14) = (void *)0x1F800078;
    W(0xCC) = (void *)0x1F800084;
    W(0xD0) = (void *)0x1F8000A4;
    W(0xD4) = (void *)0x1F8000C4;
    W(0xD8) = (void *)0x1F8000E4;
    W(0xDC) = (void *)0x1F800104;
    W(0xE0) = (void *)0x1F800114;
    W(0xE8) = (void *)0x1F800124;
    W(0xE4) = (void *)0x1F800130;
    W(0x668) = (void *)0x1F800138;
    W(0x66C) = (void *)0x1F800158;
    W(0x670) = (void *)0x1F800178;
    shotfx_run_streak_init(arg0, ID, arg1[2], arg3);
    shotfx_ring_aura_init(arg0 + 0xCC, ID, arg1[3], arg3);
    shotfx_rising_model_init(arg0 + 0x668, ID, arg1[4], arg3);
}
