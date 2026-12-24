/* special_fx_28_setup - Prepares the five on-screen pieces of the effect of special-move kind 28 (a no-ball move of Senegal, Ireland and Ecuador, probably "Desert Rally" / "Celtic Magic" / "Condor Wing") for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int fx_trail_init_6D2B4();
int shotfx_rising_model_init();
int shotfx_spark_stream_init();
int shotfx_ball_sparkcloud_init();
int shotfx_run_band_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0xE34))

void special_fx_28_setup(u8 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    ID = arg2;
    W(0) = (void *)0x1F800000;
    W(4) = (void *)0x1F800024;
    W(8) = (void *)0x1F800044;
    W(0xC) = (void *)0x1F800064;
    W(0x380) = (void *)0x1F800074;
    W(0x384) = (void *)0x1F800094;
    W(0x388) = (void *)0x1F8000B4;
    W(0x390) = (void *)0x1F8000D4;
    W(0x394) = (void *)0x1F8000F8;
    W(0x398) = (void *)0x1F800118;
    W(0x39C) = (void *)0x1F800138;
    W(0x3A0) = (void *)0x1F800158;
    W(0x3A4) = (void *)0x1F800178;
    W(0x3A8) = (void *)0x1F800198;
    W(0x3AC) = (void *)0x1F8001B8;
    W(0x3B0) = (void *)0x1F8001C8;
    W(0x80C) = (void *)0x1F8001C8;
    W(0x810) = (void *)0x1F8001E8;
    W(0x814) = (void *)0x1F800228;
    W(0x818) = (void *)0x1F800238;
    W(0x81C) = (void *)0x1F800240;
    W(0x638) = (void *)0x1F80024C;
    W(0x63C) = (void *)0x1F800270;
    W(0x640) = (void *)0x1F800290;
    fx_trail_init_6D2B4(arg0, ID, arg1[2], arg3);
    shotfx_rising_model_init(arg0 + 0x380, ID, arg1[3], arg3);
    shotfx_spark_stream_init(arg0 + 0x390, ID, arg1[4], arg3);
    shotfx_ball_sparkcloud_init(arg0 + 0x638, ID, arg1[5], arg3);
    shotfx_run_band_init(arg0 + 0x80C, ID, arg1[6], arg3);
}
