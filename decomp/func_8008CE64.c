/* cd_music_track_play - Starts playing a music track from the disc and remembers where it begins and ends, so it can be looped or stopped at the end. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8008D204;
s32 CdPosToInt(u8 *);
int func_800A1908();
int func_800A4C48();
int func_8008D3B8();
int func_800A4E68();
extern s32 D_80104780;
extern s32 D_80104784;
extern s32 D_80104790;
extern s32 D_80106FC0;
extern u8 D_80106FC8[];
void func_8008CE64(u8 arg0, s8 arg1) {
    u8 sp10[8];
    if (func_800A1908(D_80106FC8) >= 6) {
        D_80106FC0 = CdPosToInt(&D_80106FC8[8] + arg0 * 4);
        D_80104790 = CdPosToInt(&D_80106FC8[0xC] + arg0 * 4) - 0x96;
        D_80104780 = 3;
        func_800A4C48(D_80106FC0, sp10);
        func_8008D3B8(3, sp10, NULL);
        func_800A4E68(&D_8008D204);
        D_80104784 = arg1;
    }
}
