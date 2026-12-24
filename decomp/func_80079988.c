/* player_rating_f - Gives the sixth ability rating on the player data screen: for goalkeepers the average of their four keeper skills, for defenders tackling, for forwards ball-keeping, for midfielders the better of the two plus one. (name and description are a best reading, not yet confirmed) */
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
u8 *lineup_player_stats_get();
int player_position_get();

u8 player_rating_f(u8 a, u8 b) {
    u8 *p;
    u8 r;

    p = lineup_player_stats_get(a, b);
    switch (player_position_get(a, b)) {
    case 0:
        r = (p[0x11] + p[0x12] + p[0x10] + p[0x13] + 3) / 4;
        break;
    case 1:
        r = p[0x11];
        break;
    case 2:
        r = p[0x10];
        if (r < p[0x11]) {
            r = p[0x11];
        }
        r = r + 1;
        break;
    case 3:
        r = p[0x10];
        break;
    }
    return r;
}

s32 lineup_player_has_special(u8 a, u8 b) {
    u8 c;
    u16 t;
    s32 i;
    u8 k;

    k = D_800FA258[a].idx[b];
    c = D_800FA338[a][k].c;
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

s32 lineup_player_sent_off(u8 a, u8 b) {
    u8 k;

    k = D_800FA258[a].idx[b];
    return D_800FA338[a][k].x3 >= 2;
}
