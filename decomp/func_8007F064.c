/* goal_net_mix_left_1_3 - Helper for bulging the goal net: the point one third of the way from the net's -488 edge to the given spot. */
#include "m2c_macros.h"
typedef short s16;
s16 goal_net_mix_left_1_3(s16 a) {
    s16 t = a + 0x1E8;
    s16 q = t / 3 * 2;
    return a - q;
}
