/* dash_curve_slight - When the player in control without the ball holds dash in a slightly different direction, he sprints round in a gentle curve. */
#include "m2c_macros.h"
unsigned int func_80030BCC(int, unsigned char);
void func_800336A0(int, unsigned char, int, int, int);
void func_80032CF8(int arg0, unsigned char arg1) {
    unsigned int v = func_80030BCC(arg0, arg1);
    if (v < 2 || v == 4) {
        func_800336A0(arg0, arg1, 0x155, 0x38, 6);
    } else if (v == 2) {
        func_800336A0(arg0, arg1, 0x155, 0x3A, 6);
    } else {
        func_800336A0(arg0, arg1, 0x155, 0x3B, 6);
    }
}
