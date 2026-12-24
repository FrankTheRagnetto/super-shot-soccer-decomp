/* special_fx_08_setup - Prepares the pieces of the on-screen effect of special-shot kind 8 (the ball trail, a colour, a spinning ball flash, 8005A508, a spark cloud and three more 3D pieces (8006DF1C, 8006E4EC, 8006F66C)) for one team, before special_fx_08_play runs it; kind 8 belongs to teams 14, 15 and 22 (record 8) (shots 0x18-0x1A). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int shotfx_gather_sprites_init();
int shotfx_ball_flash_init();
int shotfx_ball_trail_init();
int fx_colour_set();
int shotfx_ball_sparkcloud_init();
int fx_piece_reset_0x5C();
int fx_piece_reset_0x5A();
int fx08_quad_burst_init();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x698))

void special_fx_08_setup(u8 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    ID = arg2;
    W(0x19C) = (void *)0x1F800000;
    W(0x198) = (void *)0x1F800020;
    W(0x268) = (void *)0x1F800044;
    W(0x26C) = (void *)0x1F800054;
    W(0x270) = (void *)0x1F800064;
    W(0x274) = (void *)0x1F800084;
    W(0x278) = (void *)0x1F8000A4;
    W(0x168) = (void *)0x1F8000C4;
    W(0x46C) = (void *)0x1F8000E8;
    W(0x470) = (void *)0x1F800108;
    W(0x474) = (void *)0x1F800128;
    W(0x478) = (void *)0x1F800148;
    W(0x47C) = (void *)0x1F800168;
    W(0x480) = (void *)0x1F800178;
    W(0x484) = (void *)0x1F800180;
    W(0x4CC) = (void *)0x1F80018C;
    W(0x4D0) = (void *)0x1F8001AC;
    W(0x4D4) = (void *)0x1F8001CC;
    W(0x4D8) = (void *)0x1F8001EC;
    W(0x4DC) = (void *)0x1F80020C;
    W(0x4E0) = (void *)0x1F80021C;
    W(0x4E4) = (void *)0x1F800224;
    W(0x52C) = (void *)0x1F800230;
    W(0x530) = (void *)0x1F800250;
    W(0x534) = (void *)0x1F800270;
    W(0x538) = (void *)0x1F800290;
    W(0x298) = (void *)0x1F8002B4;
    W(0x29C) = (void *)0x1F8002D8;
    W(0x2A0) = (void *)0x1F8002F8;
    shotfx_ball_trail_init(arg0 + 0x198, ID, arg1[2], arg3);
    fx_colour_set(arg0 + 0x268, ID, arg1[3], arg3);
    shotfx_ball_flash_init(arg0 + 0x168, ID, arg1[4], arg3);
    shotfx_gather_sprites_init(arg0, ID, arg1[5], arg3);
    shotfx_ball_sparkcloud_init(arg0 + 0x298, ID, arg1[6], arg3);
    fx_piece_reset_0x5C(arg0 + 0x46C, ID, arg1[7], arg3);
    fx_piece_reset_0x5A(arg0 + 0x4CC, ID, arg1[8], arg3);
    fx08_quad_burst_init(arg0 + 0x52C, ID, arg1[9], arg3);
}
