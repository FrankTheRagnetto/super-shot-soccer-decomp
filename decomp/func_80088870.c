/* match_event_announce - For a match moment (kick-off after goal, throw-in, foul, offside, free kick, goal kick, corner, penalty, half time, full time) shows its caption picture and adds it to the match statistics. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void func_80088968(s32);
void func_8009211C(s32, s32);

void func_80088870(u32 arg0, s32 arg1) {
    switch (arg0) {
    case 0:
        func_80088968(4);
        break;
    case 1:
        func_80088968(6);
        break;
    case 2:
        func_8009211C(2, arg1 ^ 1);
        func_80088968(1);
        break;
    case 3:
        func_8009211C(3, arg1 ^ 1);
        func_80088968(5);
        break;
    case 5:
        func_80088968(2);
        break;
    case 6:
        func_8009211C(arg0, arg1);
        func_80088968(0);
        break;
    case 4:
    case 7:
        func_8009211C(arg0, arg1);
        break;
    case 8:
        func_80088968(3);
        break;
    case 9:
        func_80088968(7);
        break;
    }
}
