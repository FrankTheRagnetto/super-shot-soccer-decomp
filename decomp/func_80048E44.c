/* special_aura_holder_pose - For special kind 13: the player with the ball turns to it and holds his pose for a quarter of a second, while the special knocks down opponents who come close in front of him. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
extern unsigned short D_800F9560[];
void player_stop_stand(void *, int);
void ball_stop_if_owner(int);
void task_sleep(int);
void player_task_restart(int);
void special_aura_holder_pose(unsigned short *arg0, unsigned char arg1) {
    unsigned short v;
    v = D_800F9560[arg1];
    arg0[3] = v;
    arg0[2] = v;
    player_stop_stand(arg0, arg1);
    ball_stop_if_owner(arg1);
    task_sleep(0xF);
    player_task_restart(arg1);
}
