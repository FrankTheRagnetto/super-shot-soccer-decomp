/* obj_set_target_on_pitch - Sets where a player is heading, kept inside the pitch. */
#include "m2c_macros.h"
void obj_set_target_on_pitch(char *p, int x, int y) {
    if (x > 0x1BDFFFF) x = 0x1BE0000;
    if (x < -0x1BE0000) x = -0x1BE0000;
    if (y < -0x1202000) y = -0x1202000;
    if (y > 0x1201FFF) y = 0x1202000;
    *(int *)(p + 0x8C) = x;
    *(int *)(p + 0x90) = y;
}
