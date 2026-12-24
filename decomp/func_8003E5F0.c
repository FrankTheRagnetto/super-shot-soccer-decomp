/* special_shot_bowls_player - When a player tries to play a ball that is a powerful special shot, the shot knocks him over instead and the move is cancelled. */
#include "m2c_macros.h"
typedef unsigned char u8;
int special_shot_on_touch(u8);
void player_knocked_by_ball(u8);
int special_shot_bowls_player(u8 a) {
    if (special_shot_on_touch(a) == 1) {
        player_knocked_by_ball(a);
        return -1;
    }
    return 0;
}
