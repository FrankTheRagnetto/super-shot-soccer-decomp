/* lineup_is_outfield_starter - Tells whether a squad member stands in one of the ten outfield places of his team's line-up (0 yes, -1 no), used to spot who was swapped in or out in the pause-menu line-up. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[3]; u8 x[0x14]; } E;
extern E D_800FA258[];
s32 lineup_is_outfield_starter(s32 arg0, s32 arg1) {
    s32 i;
    for (i = 1; i < 0xB; i++) {
        if (arg1 == D_800FA258[arg0].x[i]) {
            return 0;
        }
    }
    return -1;
}
