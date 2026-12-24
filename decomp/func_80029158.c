/* ai_score_situation - The team-tactics script asks it whether the score is level, one goal up, two or more up, one down or two or more down for the player's team, so the computer can change shape with the score. */
#include "m2c_macros.h"
typedef int s32;
typedef short s16;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;

extern u16 D_800F0E90;
extern u16 D_800F0E92;

s8 ai_score_situation(u16 arg0, u8 arg1) {
    s32 ret;
    s16 diff;

    ret = 0xFF;
    if (arg0 < 11) {
        diff = D_800F0E90 - D_800F0E92;
    } else {
        diff = D_800F0E92 - D_800F0E90;
    }
    switch (arg1) {
    case 0:
        if (diff == 0) ret = 0;
        break;
    case 1:
        if (diff == 1) ret = 0;
        break;
    case 2:
        if (diff >= 2) ret = 0;
        break;
    case 3:
        if (diff == -1) ret = 0;
        break;
    case 4:
        if (diff < -1) ret = 0;
        break;
    }
    return ret;
}
