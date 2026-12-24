/* run_stop_from_sprint - When the player in control without the ball lets go of the direction while sprinting, he plays a skidding stop and halts exactly as it ends. */
#include "m2c_macros.h"
int run_anim_matching_start_frame(int *, int);
void player_anim_start_turned(int *, unsigned char, int, int, int, int);
void obj_brake_to_anim_end(int *, unsigned char);
void anim_wait_while_steady(int *, unsigned char, int);
void run_stop_from_sprint(int *arg0, unsigned char arg1) {
    player_anim_start_turned(arg0, arg1, 0x7A, 0x180, 0xE3, run_anim_matching_start_frame(arg0, 0));
    obj_brake_to_anim_end(arg0, arg1);
    anim_wait_while_steady(arg0, arg1, 0);
    arg0[12] = 0;
    arg0[13] = 0;
}
