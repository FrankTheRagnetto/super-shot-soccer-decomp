/* dash_curve_wide - When the player in control without the ball holds dash in a quite different direction, he sprints round in a tighter curve. */
#include "m2c_macros.h"
unsigned int carrier_chase_side(int, unsigned char);
void dash_curve_run(int, unsigned char, int, int, int);
void dash_curve_wide(int arg0, unsigned char arg1) {
    unsigned int v = carrier_chase_side(arg0, arg1);
    if (v < 2 || v == 4) {
        dash_curve_run(arg0, arg1, 0x18E, 0x38, 7);
    } else if (v == 2) {
        dash_curve_run(arg0, arg1, 0x18E, 0x3A, 7);
    } else {
        dash_curve_run(arg0, arg1, 0x18E, 0x3B, 7);
    }
}
