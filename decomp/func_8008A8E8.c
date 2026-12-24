/* player_tactical_role - Gives the tactical role number of a player on the pitch (0-10 team 0, 11-21 team 1), used by the team-movement scripts to pick his chance of going along. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef unsigned char u8;
extern u8 D_80102E28[][11];
u8 player_tactical_role(u8 n) {
    int bank = 0;
    if (n >= 11) {
        bank = 1;
        n -= 11;
    }
    return D_80102E28[bank][n];
}
