/* run_turnback_fast - When the player in control without the ball is running fast and asks for the opposite direction, he brakes, spins round and runs off the other way. */
#include "m2c_macros.h"
void func_80033510(char *arg0, unsigned char arg1);
void func_80033D94(char *arg0, unsigned char arg1, int arg2, int arg3, int arg4, int arg5, int arg6);
void func_80033264(char *a, unsigned char b) {
    func_80033510(a, b);
    func_80033D94(a, b, *(short *)(a + 0x80), 0x34, 0x180, 4, 0xFF);
}
