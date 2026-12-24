/* group_pick_higher_pair - Of two teams in a group keeps the one with more points; on equal points prefers the player's team, then team number 1, then the team with the higher built-in strength. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    s16 x;
    s16 y;
} Pair;

extern u8 D_800D0810[];

s32 group_pick_higher_pair(s32 n, Pair *out, Pair *a, Pair *b) {
    if (a->y == b->y) {
        if (a->x == n) {
            *out = *a;
            return 0;
        }
        if (b->x == n) {
            *out = *b;
            return 0;
        }
        if (a->x == 1) {
            *out = *a;
            return 0;
        }
        if (b->x == 1) {
            *out = *b;
            return 0;
        }
        if (D_800D0810[b->x] > D_800D0810[a->x]) {
            *out = *b;
            return 0;
        }
        *out = *a;
        return 0;
    }
    if (b->y < a->y) {
        *out = *a;
    } else {
        *out = *b;
    }
    return 0;
}
