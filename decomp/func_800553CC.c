/* special_fx_16_setup - Prepares the pieces of the on-screen effect of special-shot kind 16 (a 3D piece fx_piece_reset_0x34 and piece 8005BBFC) for one team, before special_fx_16_play runs it; kind 16 belongs to teams 22 and 28, slot 1 (shots 0x30-0x31). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_ground_ring_init();
int fx_piece_reset_0x34();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x558))

void special_fx_16_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x4) = (void *)0x1F800020;
    W(0x8) = (void *)0x1F800040;
    W(0xC) = (void *)0x1F800060;
    W(0x10) = (void *)0x1F800070;
    W(0x38) = (void *)0x1F800078;
    W(0x3C) = (void *)0x1F800098;
    fx_piece_reset_0x34(arg0, ID, arg1[2], arg3);
    shotfx_ground_ring_init(arg0 + 0x38, ID, arg1[3], arg3);
}
