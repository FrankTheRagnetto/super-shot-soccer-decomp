/* special_fx_18_setup - Prepares the five on-screen pieces of the effect of special shot kind 18 (the curling shot of Brazil, Japan and Yugoslavia, probably "Canary Shot" / "Samurai Blade" / "Danube Stream") for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_ball_ribbon_init();
int shotfx_rising_model_init();
int fx_ground_disc_init();
int fx18_wake_init();
int fx_ground_streak_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x2AA4))

void special_fx_18_setup(u8 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x4) = (void *)0x1F800020;
    W(0x8) = (void *)0x1F800040;
    W(0xC) = (void *)0x1F800050;
    W(0x180) = (void *)0x1F80005C;
    W(0x184) = (void *)0x1F80007C;
    W(0x188) = (void *)0x1F80009C;
    W(0x18C) = (void *)0x1F8000BC;
    W(0x190) = (void *)0x1F8000CC;
    W(0x194) = (void *)0x1F8000D4;
    W(0x9B4) = (void *)0x1F8000E0;
    W(0x9B8) = (void *)0x1F800100;
    W(0x9BC) = (void *)0x1F800120;
    W(0x9C4) = (void *)0x1F800140;
    W(0x9C8) = (void *)0x1F800160;
    W(0x1500) = (void *)0x1F800180;
    W(0x1504) = (void *)0x1F8001A0;
    W(0x1508) = (void *)0x1F8001C0;
    W(0x150C) = (void *)0x1F8001E0;
    W(0x1510) = (void *)0x1F8001F0;
    W(0x1514) = (void *)0x1F8001F8;
    fx_ground_disc_init(arg0, ID, arg1[2], arg3);
    fx18_wake_init(arg0 + 0x180, ID, arg1[3], arg3);
    shotfx_rising_model_init(arg0 + 0x9B4, ID, arg1[4], arg3);
    shotfx_ball_ribbon_init(arg0 + 0x9C4, ID, arg1[5], arg3);
    fx_ground_streak_init(arg0 + 0x1500, ID, arg1[6], arg3);
}
