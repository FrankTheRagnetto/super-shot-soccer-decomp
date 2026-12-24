/* ball_dir_to_lead_point - Gives the direction from the ball to the spot just ahead of a running team-mate, so a player can turn that way before passing to him. */
#include "m2c_macros.h"
typedef unsigned char u8;
int ball_aim_to_lead_point(u8 com, u8 *param, u8 *result);
int ball_dir_to_lead_point(u8 com, u8 *param) {
    return ball_aim_to_lead_point(com, param, 0);
}
