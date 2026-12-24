/* match_stats_count - Adds one to a team's match statistic (fouls, offsides, free kicks, corners or penalties) shown on the statistics screen. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_8010C728[][8];

void match_stats_count(s32 arg0, s32 arg1) {
    switch (arg0) {
    case 2:
        D_8010C728[arg1][6]++;
        break;
    case 3:
        D_8010C728[arg1][4]++;
        break;
    case 6:
        D_8010C728[arg1][1]++;
        break;
    case 4:
        D_8010C728[arg1][2]++;
        break;
    case 7:
        D_8010C728[arg1][3]++;
        break;
    case 10:
        D_8010C728[arg1][5]++;
        break;
    case 11:
        D_8010C728[arg1][7]++;
        break;
    }
}
