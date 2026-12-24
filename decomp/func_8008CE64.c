/* cd_music_track_play - Starts playing a music track from the disc and remembers where it begins and ends, so it can be looped or stopped at the end. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8008D204;
s32 CdPosToInt(u8 *);
int CdGetToc();
int CdIntToPos();
int cd_command_retry();
int CdReadyCallback();
extern s32 D_80104780;
extern s32 D_80104784;
extern s32 D_80104790;
extern s32 D_80106FC0;
extern u8 D_80106FC8[];
void cd_music_track_play(u8 arg0, s8 arg1) {
    u8 sp10[8];
    if (CdGetToc(D_80106FC8) >= 6) {
        D_80106FC0 = CdPosToInt(&D_80106FC8[8] + arg0 * 4);
        D_80104790 = CdPosToInt(&D_80106FC8[0xC] + arg0 * 4) - 0x96;
        D_80104780 = 3;
        CdIntToPos(D_80106FC0, sp10);
        cd_command_retry(3, sp10, NULL);
        CdReadyCallback(&D_8008D204);
        D_80104784 = arg1;
    }
}
