/* run_slow_down - When the player in control without the ball lets go of the direction while running, he slows down for a few frames; if he was not really running he simply stops. */
#include "m2c_macros.h"
typedef struct { char pad0[0x30]; int f30; int f34; char pad38[0x36]; unsigned short f6E; } Obj;
int func_8004E038();
int func_8001C3F0();
int func_80033F40();
int func_800149AC();

void func_80032B4C(Obj *arg0, unsigned char arg1) {
    unsigned int v;
    int m;
    arg0->f34 = -0x4000;
    v = arg0->f6E;
    m = v & 0xFFFE;
    v -= 0x24;
    v = (unsigned short)v;
    if (v < 0x4C) {
        if (m == 0x38) {
            func_8001C3F0(arg0, arg1, 0x34, 0x180, 0xE3, func_8004E038(arg0, 0));
        }
        func_80033F40(arg0, 4);
    } else {
        arg0->f30 = 0;
        arg0->f34 = 0;
        func_800149AC(1);
    }
}
