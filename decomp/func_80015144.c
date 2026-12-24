/* load_team_kit_players - Loads a team's kit picture and the 3D body of its 10 outfield players, in its first or second kit, for the home or the away side. */
#include "m2c_macros.h"
typedef unsigned short u16;
void tim_load_side(u16, int);
void model_load_copies(u16, int, int, int);
void load_team_kit_players(u16 y, u16 side, u16 mode) {
    int w;
    int x = y;
    int o = 0x19;
    if (side == 1) {
        o = 0x63;
    }
    if (mode == 1) {
        tim_load_side(o + x, 0);
        w = 0x93;
    } else {
        tim_load_side(o + x, 1);
        w = 0x138;
    }
    o = 0x3E;
    if (side == 1) {
        o = 0x88;
    }
    model_load_copies(o + x, w, 10, 15);
}
