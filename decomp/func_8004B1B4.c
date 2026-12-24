/* team_powerup_reapply - When the players' abilities are reloaded (for example after a substitution), tells a running team power-up special to apply its x1.6 boost again to the fresh values. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u8 a, b, c; } Rec3;
extern s8 D_800FC3B0;

void team_powerup_reapply(void) {
    D_800FC3B0 = 0;
}

