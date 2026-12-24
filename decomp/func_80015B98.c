/* cup_group_script_start - Starts the 2D animation that shows one of the eight cup groups (four teams each) on the group-table screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_8009F82E[];
extern u8 D_8009F8A2[];
extern u8 D_8009F916[];
extern u8 D_8009F98A[];
extern u8 D_8009F9FE[];
extern u8 D_8009FA72[];
extern u8 D_8009FAE6[];
extern u8 D_8009FB5A[];

void script_channel_start(s32, u8 *);

void cup_group_script_start(u16 arg0) {
    switch (arg0) {
    case 0:
        script_channel_start(1, D_8009F82E);
        break;
    case 1:
        script_channel_start(1, D_8009F8A2);
        break;
    case 2:
        script_channel_start(1, D_8009F916);
        break;
    case 3:
        script_channel_start(1, D_8009F98A);
        break;
    case 4:
        script_channel_start(1, D_8009F9FE);
        break;
    case 5:
        script_channel_start(1, D_8009FA72);
        break;
    case 6:
        script_channel_start(1, D_8009FAE6);
        break;
    case 7:
        script_channel_start(1, D_8009FB5A);
        break;
    }
}
