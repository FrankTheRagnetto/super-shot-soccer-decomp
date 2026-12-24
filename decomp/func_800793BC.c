/* keeper_catch_chance_get - Gives a goalkeeper's chance (0-255) of going for a clean catch on a hard close shot instead of a punch or block (byte 19 of his record), scaled by his team's strength level. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef int s32;

typedef struct { u8 pad[0x13]; u8 unk13; u8 pad14[0x20 - 0x14]; } Rec;

Rec *player_stats_get(u8);
extern u8 D_800DC340[];
extern u8 D_800F0E84;
extern u8 D_800F0E8C;
extern s32 D_800D1D94[];

u8 keeper_catch_chance_get(u8 i) {
    Rec *r = player_stats_get(i);
    u8 s = D_800DC340[r->unk13];
    u8 k;

    if (i < 11) {
        k = D_800F0E84;
    } else {
        k = D_800F0E8C;
    }
    return (D_800D1D94[k] * s) >> 12;
}
