/* player_rating_c - Gives the third ability rating on the player data screen: catching for goalkeepers, passing for defenders and midfielders, passing plus beating the keeper for forwards. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef struct { u8 pad[0xD]; u8 d; u8 e; u8 pad2[4]; u8 x13; u8 x14; } S;
S *lineup_player_stats_get();
int player_position_get();
u8 player_rating_c(u8 a, u8 b) {
    S *p;
    u8 r;
    int n;
    p = lineup_player_stats_get(a, b);
    n = player_position_get(a, b);
    switch (n) {
    case 0:
        r = p->x13;
        break;
    case 1:
    case 2:
        r = (p->d + p->e + 1) >> 1;
        break;
    case 3:
        r = (p->d + p->e + p->x14 + 2) / 3 + 1;
        break;
    }
    return r;
}
