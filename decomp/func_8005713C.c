/* special_fx_25_setup - Prepares the two on-screen pieces of the effect of special-move kind 25 (the defensive wall of Slovenia, Italy and Russia, probably "Alpine Wall" / "Catenaccio" / "Aurora Wall") for one team: a 3D shape at the aimed spot and a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_rising_model_init();
int shotfx_target_model_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x2C))

void special_fx_25_setup(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x10) = (void *)0x1F800000;
    W(0x14) = (void *)0x1F800020;
    W(0x18) = (void *)0x1F800040;
    W(0x0) = (void *)0x1F800050;
    W(0x4) = (void *)0x1F800070;
    W(0x8) = (void *)0x1F800090;
    shotfx_target_model_init(arg0 + 0x10, ID, arg1[2], arg3);
    shotfx_rising_model_init(arg0, ID, arg1[3], arg3);
}
