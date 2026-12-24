/* run_stop_from_sprint - When the player in control without the ball lets go of the direction while sprinting, he plays a skidding stop and halts exactly as it ends. */
#include "m2c_macros.h"
int func_8004E038(int *, int);
void func_8001C3F0(int *, unsigned char, int, int, int, int);
void func_8004ED28(int *, unsigned char);
void func_80033A28(int *, unsigned char, int);
void func_80032BF0(int *arg0, unsigned char arg1) {
    func_8001C3F0(arg0, arg1, 0x7A, 0x180, 0xE3, func_8004E038(arg0, 0));
    func_8004ED28(arg0, arg1);
    func_80033A28(arg0, arg1, 0);
    arg0[12] = 0;
    arg0[13] = 0;
}
