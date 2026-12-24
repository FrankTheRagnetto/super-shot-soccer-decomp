/* player_rating_speed - Gives the fifth ability rating on the player data screen, the player's speed: running speed for keepers, best of running-with-ball and running speed for defenders/midfielders, running-with-ball for forwards. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef unsigned char u8;
u8 *lineup_player_stats_get(u8, u8);
int player_position_get(u8, u8);
u8 player_rating_speed(u8 a, u8 b) {
    u8 *p;
    u8 r;
    p = lineup_player_stats_get(a, b);
    switch (player_position_get(a, b)) {
    case 0:
        r = p[0x10];
        break;
    case 1:
    case 2:
        r = p[9];
        if (r < p[10]) {
            r = p[10];
        }
        break;
    case 3:
        r = p[9];
        break;
    }
    return r;
}
