/* player_beat_keeper_chance_get - Gives the chance (140-254 out of 256) that a computer player running at the goalkeeper picks a clever way round him instead of a random direction (byte 20 of his record). (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef struct { char pad[0x14]; u8 x14; } S;
S *player_stats_get(u8);
extern u8 D_800DC330[];
u8 player_beat_keeper_chance_get(u8 arg0) {
    S *p = player_stats_get(arg0);
    return D_800DC330[p->x14];
}
