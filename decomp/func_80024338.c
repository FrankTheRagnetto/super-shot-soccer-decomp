/* team_active_lists_build - Makes the list of players actually on the pitch for each team, counting back from the last shirt slot. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad[0xFE];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800FB53C;
extern u8 D_800FB53D;
extern u8 D_800FB53E;
extern u8 D_800FB53F;
extern u8 D_800FB558[];
extern u8 D_800FB568[];

void team_active_lists_build(void) {
    u16 i;

    D_800FB53E = 0;
    D_800FB53C = 0;
    for (i = 0; i < 11; i++) {
        if (D_800F7D28[10 - i].flags & 0x8000) {
            D_800FB558[D_800FB53E++] = 10 - i;
        }
    }
    D_800FB53F = 0;
    D_800FB53D = 0;
    for (i = 0; i < 11; i++) {
        if (D_800F7D28[21 - i].flags & 0x8000) {
            D_800FB568[D_800FB53F++] = 21 - i;
        }
    }
}
