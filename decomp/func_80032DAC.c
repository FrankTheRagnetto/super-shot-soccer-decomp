/* dash_curve_wide - When the player in control without the ball holds dash in a quite different direction, he sprints round in a tighter curve. */
#include "m2c_macros.h"
unsigned int func_80030BCC(int, unsigned char);
void func_800336A0(int, unsigned char, int, int, int);
void func_80032DAC(int arg0, unsigned char arg1) {
    unsigned int v = func_80030BCC(arg0, arg1);
    if (v < 2 || v == 4) {
        func_800336A0(arg0, arg1, 0x18E, 0x38, 7);
    } else if (v == 2) {
        func_800336A0(arg0, arg1, 0x18E, 0x3A, 7);
    } else {
        func_800336A0(arg0, arg1, 0x18E, 0x3B, 7);
    }
}
