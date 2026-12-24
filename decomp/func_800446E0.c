/* special_gauge_fill - Adds a little to both teams' special-shot bars every second of the match clock (twice as fast from minute 40), up to full. */
#include "m2c_macros.h"
extern int D_800FC368[2];
void special_gauge_fill(void) {
    int i;
    for (i = 0; i < 2; i++) {
        D_800FC368[i] += 0xCC;
        if (D_800FC368[i] > 0x64000) {
            D_800FC368[i] = 0x64000;
        }
    }
}
