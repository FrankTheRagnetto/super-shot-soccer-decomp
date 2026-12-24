/* special_aura_holder_pose - For special kind 13: the player with the ball turns to it and holds his pose for a quarter of a second, while the special knocks down opponents who come close in front of him. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
extern unsigned short D_800F9560[];
void func_8004B974(void *, int);
void func_8004CC2C(int);
void func_800149AC(int);
void func_8002E960(int);
void func_80048E44(unsigned short *arg0, unsigned char arg1) {
    unsigned short v;
    v = D_800F9560[arg1];
    arg0[3] = v;
    arg0[2] = v;
    func_8004B974(arg0, arg1);
    func_8004CC2C(arg1);
    func_800149AC(0xF);
    func_8002E960(arg1);
}
