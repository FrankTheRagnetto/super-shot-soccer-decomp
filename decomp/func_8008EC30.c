/* match_weather_time_set - Sets the match's look from two choices, weather and day/night: which stadium lighting set, rain or not, and the sky colour. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef int s32;
typedef unsigned char u8;

extern u8 D_800F9552;
extern u8 D_800F1014;
extern u8 D_800F7C59;
extern u8 D_800F7851;
extern u8 D_800E965C;
extern u8 D_800F7853;

void match_weather_time_set(s32 arg0, s32 arg1) {
    switch (arg0 * 2 + arg1) {
    case 0:
        D_800F9552 = 0;
        D_800F1014 = 0;
        D_800F7C59 = 0;
        break;
    case 2:
        D_800F9552 = 2;
        D_800F1014 = 1;
        D_800F7C59 = 1;
        break;
    case 3:
        D_800F9552 = 1;
        D_800F1014 = 1;
        D_800F7C59 = 2;
        break;
    case 4:
        D_800F9552 = 2;
        D_800F1014 = 0;
        D_800F7C59 = 1;
        break;
    case 1:
    case 5:
        D_800F9552 = 1;
        D_800F1014 = 0;
        D_800F7C59 = 2;
        break;
    }
    D_800F7851 = arg1;
    D_800E965C = 0;
    D_800F7853 = 1;
}
