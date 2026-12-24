/* lineups_reset_both - Resets both teams' line-up order to players 0-19 in order and clears their counters. */
#include "m2c_macros.h"
typedef unsigned char u8;
typedef struct { u8 a; u8 b; u8 c; u8 d[20]; } Rec17;
extern Rec17 D_800FA258[];

void lineups_reset_both(void) {
    int i;
    i = 0;
    do {
        int j;
        int n = i + 1;
        D_800FA258[i].a = 0;
        D_800FA258[i].b = 0;
        D_800FA258[i].c = 0;
        for (j = 19; j >= 0; j--) {
            D_800FA258[i].d[j] = j;
        }
        i = n;
    } while (i < 2);
}
