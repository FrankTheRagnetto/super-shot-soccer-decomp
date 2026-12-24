/* league_player_is_champion - Checks whether the player's team finished top of the League; if teams are level on points the player's team wins the tie. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 a; s16 b; } Pair;
extern u16 D_800F0E8E;
int group_team_points(s32, s32, void *);
s32 league_player_is_champion(void) {
    Pair buf[8];
    s32 i;
    s32 max;
    s32 best;
    u16 id;
    for (i = 0; i < 8; i++) {
        group_team_points(0, i, &buf[i]);
    }
    id = D_800F0E8E;
    max = 0;
    best = -1;
    for (i = 0; i < 8; i++) {
        if (max < buf[i].b) {
            max = buf[i].b;
            best = buf[i].a;
        } else if (max == buf[i].b && id != best) {
            best = buf[i].a;
        }
    }
    if (id == best) return 0;
    return -1;
}
