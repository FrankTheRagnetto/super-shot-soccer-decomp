/* player_face_get - Gives which face picture a player wears (byte 0 of his record), so each footballer gets his own face on the 3D model. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

u8 *player_stats_get(u8);

u8 player_face_get(u8 arg0) {
    return *player_stats_get(arg0);
}
