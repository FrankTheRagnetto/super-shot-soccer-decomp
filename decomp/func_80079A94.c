/* lineup_player_has_special - Tells whether a player in the line-up is one of his team's special-shot players. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 c; u8 x1; u8 x2; s8 x3; u8 pad[4]; } Slot;
typedef struct { u8 pad[3]; u8 idx[20]; } Pos;
typedef struct { u8 p[7][2]; } Team;
extern Pos D_800FA258[];
extern Slot D_800FA338[][20];
extern u16 D_800E971C;
extern u16 D_800E971E;
extern Team D_800DBEEC[];

s32 lineup_player_has_special(u8 a, u8 b) {
    u8 c;
    u16 t;
    s32 i;

    c = D_800FA258[a].idx[b];
    c = D_800FA338[a][c].c;
    if (a == 0) {
        t = D_800E971C;
    } else {
        t = D_800E971E;
    }
    for (i = 0; i < 7; i++) {
        if (c == D_800DBEEC[t].p[i][1]) {
            return 1;
        }
    }
    return 0;
}
