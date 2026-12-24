/* league_opponent_on_matchday - Tells which team the player meets on a given matchday of the League. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 pad; s32 arr[8]; } Obj;
extern u8 D_800D08AC[][8];
Obj *group_get();

s32 league_opponent_on_matchday(s32 arg0, s32 arg1) {
    Obj *p;
    s32 i;
    s32 j;

    p = group_get(0);
    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (p->arr[i] == arg0) {
            break;
        }
    }
    for (j = 0; j < 8; j++) {
        if (D_800D08AC[i][j] == arg1 + 1) {
            return p->arr[j];
        }
    }
    return -1;
}
