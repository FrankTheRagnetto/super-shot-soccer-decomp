/* special_fx_33_setup - Prepares the pieces of the common follow-up effect (routine 33) played at the ball when most special shots finish: one 3D piece, a marker at the ball's spot and three bursts of flying bits. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_debris_burst_init();
int fx_pos_at_ball();
int fx33_debris_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x1A34))

void special_fx_33_setup(u8 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x4) = (void *)0x1F800024;
    W(0xEC) = (void *)0x1F800044;
    W(0xF0) = (void *)0x1F800064;
    W(0x108) = (void *)0x1F800084;
    W(0x10C) = (void *)0x1F8000A4;
    W(0x110) = (void *)0x1F8000C4;
    W(0x114) = (void *)0x1F8000E4;
    W(0x118) = (void *)0x1F800104;
    W(0x11C) = (void *)0x1F800114;
    W(0x120) = (void *)0x1F800124;
    W(0x124) = (void *)0x1F80012C;
    W(0x96C) = (void *)0x1F800138;
    W(0x970) = (void *)0x1F800158;
    W(0x974) = (void *)0x1F800178;
    W(0x978) = (void *)0x1F800198;
    W(0x97C) = (void *)0x1F8001B8;
    W(0x984) = (void *)0x1F8001D8;
    W(0x988) = (void *)0x1F8001E0;
    W(0x11D0) = (void *)0x1F8001EC;
    W(0x11D4) = (void *)0x1F80020C;
    W(0x11D8) = (void *)0x1F80022C;
    W(0x11DC) = (void *)0x1F80024C;
    W(0x11E0) = (void *)0x1F80026C;
    W(0x980) = (void *)0x1F80027C;
    W(0x11E8) = (u8 *)W(0x11E4) + 0x10;
    W(0x11EC) = (u8 *)W(0x11E4) + 0x18;
    shotfx_debris_burst_init(arg0, ID, arg1[2], arg3);
    fx_pos_at_ball(arg0 + 0xEC, ID, arg1[3], arg3);
    fx33_debris_init(arg0 + 0x108, ID, arg1[4], arg3);
    fx33_debris_init(arg0 + 0x96C, ID, arg1[5], arg3);
    fx33_debris_init(arg0 + 0x11D0, ID, arg1[6], arg3);
}
