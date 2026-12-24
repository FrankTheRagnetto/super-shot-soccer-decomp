/* attack_heading - Gives the facing that points toward the goal the player's team is attacking. */
#include "m2c_macros.h"
typedef unsigned char u8;
int player_attack_dir(u8);
int attack_heading(u8 a) {
    int v;
    if (player_attack_dir(a) == 0) {
        v = 0x400;
    } else {
        v = -0x400;
    }
    return v;
}
