/* special_fx_02_setup - Prepares the pieces of the on-screen effect of special-shot kind 2 (a spinning ball flash, the ball trail, 8005A508 and two 3D pieces from a table turned to the shooter (shotfx_piece_init_tbl)) for one team, before special_fx_02_play runs it; kind 2 belongs to teams 11 and 19 (shots 0x06-0x07). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int func_8005A508();
int func_8005ABBC();
int func_8005B810();
int func_8006AA20();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x2F8))

void func_80051FF0(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x34) = (void *)0x1F800024;
    W(0x30) = (void *)0x1F800044;
    W(0x268) = (void *)0x1F800068;
    W(0x26C) = (void *)0x1F800088;
    W(0x270) = (void *)0x1F8000A8;
    W(0x274) = (void *)0x1F8000C8;
    W(0x278) = (void *)0x1F8000E8;
    W(0x27C) = (void *)0x1F8000F8;
    W(0x2B0) = (void *)0x1F800100;
    W(0x2B4) = (void *)0x1F800120;
    W(0x2B8) = (void *)0x1F800140;
    W(0x2BC) = (void *)0x1F800160;
    W(0x2C0) = (void *)0x1F800180;
    W(0x2C4) = (void *)0x1F800190;
    func_8005ABBC(arg0, ID, arg1[2], arg3);
    func_8005B810(arg0 + 0x30, ID, arg1[3], arg3);
    func_8005A508(arg0 + 0x100, ID, arg1[4], arg3);
    func_8006AA20(arg0 + 0x268, ID, arg1[5], arg3);
    func_8006AA20(arg0 + 0x2B0, ID, arg1[6], arg3);
}
