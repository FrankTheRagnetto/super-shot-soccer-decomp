/* special_fx_27_setup - Prepares the six on-screen pieces of the effect of special-move kind 27, the "Tower" move of France, Nigeria and England ("Eiffel Tower", "Oil Tower", "Big Ben"), for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_rising_model_init();
int shotfx_piece_init_at_player();
int fx27_beams_init();
int fx27_column_init();
int fx_piece_reset_0x3C();
int fx_piece_reset_0x90();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x10E4))

void special_fx_27_setup(u8 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x4) = (void *)0x1F800010;
    W(0x8) = (void *)0x1F800030;
    W(0xC) = (void *)0x1F800050;
    W(0x10) = (void *)0x1F800070;
    W(0x14) = (void *)0x1F800080;
    W(0x18) = (void *)0x1F800088;
    W(0xCC) = (void *)0x1F800094;
    W(0xD0) = (void *)0x1F8000B4;
    W(0xD4) = (void *)0x1F8000D4;
    W(0xD8) = (void *)0x1F8000F4;
    W(0xDC) = (void *)0x1F800104;
    W(0xE0) = (void *)0x1F80010C;
    W(0xE20) = (void *)0x1F800118;
    W(0xE24) = (void *)0x1F800138;
    W(0xE28) = (void *)0x1F800158;
    W(0xE2C) = (void *)0x1F800178;
    W(0xE30) = (void *)0x1F800188;
    W(0xE34) = (void *)0x1F800190;
    W(0x1000) = (void *)0x1F80019C;
    W(0x1004) = (void *)0x1F8001BC;
    W(0x1008) = (void *)0x1F8001DC;
    W(0x100C) = (void *)0x1F8001FC;
    W(0x1010) = (void *)0x1F80020C;
    W(0x1040) = (void *)0x1F800214;
    W(0x1044) = (void *)0x1F800234;
    W(0x1048) = (void *)0x1F800254;
    W(0x104C) = (void *)0x1F800264;
    W(0x1050) = (void *)0x1F80026C;
    W(0x1054) = (void *)0x1F800278;
    W(0x10D4) = (void *)0x1F80029C;
    W(0x10D8) = (void *)0x1F8002BC;
    W(0x10DC) = (void *)0x1F8002DC;
    shotfx_piece_init_at_player(arg0, ID, arg1[2], arg3);
    fx27_beams_init(arg0 + 0xCC, ID, arg1[3], arg3);
    fx27_column_init(arg0 + 0xE20, ID, arg1[4], arg3);
    fx_piece_reset_0x3C(arg0 + 0x1000, ID, arg1[5], arg3);
    fx_piece_reset_0x90(arg0 + 0x1040, ID, arg1[6], arg3);
    shotfx_rising_model_init(arg0 + 0x10D4, ID, arg1[7], arg3);
}
