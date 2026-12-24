/* match_stats_count_any_unused - A left-over general version of the match statistics counter (kind 0 = shot with the kicker's tally, kinds 1-7 = the other columns); nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 id;
    u8 pad[7];
} Slot;

extern Slot D_800FA338[2][20];
extern u8 D_8010C728[2][8];
extern u8 D_8010C738[2][20];
extern s32 D_8010C760;

void match_stats_count_any_unused(s32 arg0, u8 arg1) {
    s32 side;
    u8 b;

    side = 0;
    if (arg1 >= 11) {
        side = 1;
        arg1 -= 11;
    }
    b = D_800FA338[side][arg1].id;
    switch (arg0) {
    case 0:
        D_8010C760 = 0xF;
        D_8010C728[side][0]++;
        D_8010C738[side][b]++;
        break;
    case 1:
        D_8010C728[side][1]++;
        break;
    case 2:
        D_8010C728[side][2]++;
        break;
    case 3:
        D_8010C728[side][3]++;
        break;
    case 4:
        D_8010C728[side][4]++;
        break;
    case 5:
        D_8010C728[side][5]++;
        break;
    case 6:
        D_8010C728[side][6]++;
        break;
    case 7:
        D_8010C728[side][7]++;
        break;
    }
}
