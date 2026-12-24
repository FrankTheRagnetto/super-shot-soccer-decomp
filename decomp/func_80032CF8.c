/* dash_curve_slight - When the player in control without the ball holds dash in a slightly different direction, he sprints round in a gentle curve. */
#include "m2c_macros.h"
unsigned int carrier_chase_side(int, unsigned char);
void dash_curve_run(int, unsigned char, int, int, int);
void dash_curve_slight(int arg0, unsigned char arg1) {
    unsigned int v = carrier_chase_side(arg0, arg1);
    if (v < 2 || v == 4) {
        dash_curve_run(arg0, arg1, 0x155, 0x38, 6);
    } else if (v == 2) {
        dash_curve_run(arg0, arg1, 0x155, 0x3A, 6);
    } else {
        dash_curve_run(arg0, arg1, 0x155, 0x3B, 6);
    }
}
