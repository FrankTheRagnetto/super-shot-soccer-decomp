/* any_ending_seen - Tells whether at least one of the three cup-winner ending movies has already been unlocked, so the next ending may be skipped with a button. */
#include "m2c_macros.h"
typedef unsigned char u8;
extern u8 D_8010C546[];
int any_ending_seen(void) {
    int i;
    for (i = 0; i < 3; i++) {
        if (D_8010C546[i] != 0) {
            return 1;
        }
    }
    return 0;
}
