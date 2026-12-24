/* lineup_find_player - Tells in which of the 20 line-up places a squad member stands (20 if nowhere), used when applying line-up changes. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[3]; u8 x[0x14]; } E;
extern E D_800FA258[];
s32 lineup_find_player(s32 arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < 0x14; i++) {
        if (arg1 == D_800FA258[arg0].x[i]) break;
    }
    return i;
}
