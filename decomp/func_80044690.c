/* special_gauge_reset - At the start of a match sets both teams' special-shot bars to half (50 out of 100), clears their special shots and saves the normal colour palettes. */
#include "m2c_macros.h"
typedef unsigned char u8;
extern int D_800FC368[2];
extern u8 D_800FC374[2][3];
void special_palette_backup(void);
void special_gauge_reset(void) {
    D_800FC368[0] = 0x32000;
    D_800FC368[1] = 0x32000;
    D_800FC374[0][2] = 0x6A;
    D_800FC374[0][0] = 0x6A;
    D_800FC374[1][2] = 0x6A;
    D_800FC374[1][0] = 0x6A;
    special_palette_backup();
}
