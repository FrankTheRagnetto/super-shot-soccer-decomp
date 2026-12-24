/* special_kind_shows_ball - Tells whether a team's current special kind leaves the ball visible (every kind except 7, 14 and 16, which hide it). */
#include "m2c_macros.h"
typedef unsigned short u16;
int special_kind_shows_ball(u16 a) {
    if (a != 0x6A && (a == 7 || a == 0xE || a == 0x10)) {
        return 0;
    }
    return 1;
}
