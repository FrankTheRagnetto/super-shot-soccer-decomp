/* special_fx_30_setup - Prepares the two on-screen pieces of the effect of goalkeeper special kind 30 (Poland's and Italy's keeper move, "Baltic Wave" / "Azzuri Wave") for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_rising_model_init();
int fx_piece_reset_0x34();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x48))

void special_fx_30_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x4) = (void *)0x1F800020;
    W(0x8) = (void *)0x1F800040;
    W(0x10) = (void *)0x1F800060;
    W(0x14) = (void *)0x1F800080;
    W(0x18) = (void *)0x1F8000A0;
    W(0x1C) = (void *)0x1F8000C0;
    W(0x20) = (void *)0x1F8000D0;
    shotfx_rising_model_init(arg0, ID, arg1[2], arg3);
    fx_piece_reset_0x34(arg0 + 0x10, ID, arg1[3], arg3);
}
