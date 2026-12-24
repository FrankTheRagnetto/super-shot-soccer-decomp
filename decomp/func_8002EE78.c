/* pass_into_space_task - Plays a pass when no team-mate is in the chosen direction: the player kicks the ball where he is aiming, then goes back to normal play. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 func_8002FC84(void *, u8, s32);
void func_8002EED0(void *, u8, s32, s32);
void func_8002E960(u8);

void func_8002EE78(void *arg0, u8 arg1) {
    if (func_8002FC84(arg0, arg1, 0x1210) == 0) {
        func_8002EED0(arg0, arg1, 0x1F, M2C_FIELD(arg0, s16 *, 0x80));
    }
    func_8002E960(arg1);
}
