/* pad_clear_history - Clears the 32-frame button history of one controller, which the game uses to auto-repeat a held button in menus. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef short s16;
extern s16 D_800F7858[][32];
extern s16 D_800F77D0[][32];
void pad_clear_history(u8 n) {
    int i;
    for (i = 0; i < 32; i++) {
        D_800F7858[n][i] = 0;
        D_800F77D0[n][i] = 0;
    }
}
