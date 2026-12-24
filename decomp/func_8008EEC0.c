/* ambient_stop_crowd - Fades the crowd noise out over two seconds and stops the crowd reaction job, at the end of a period or match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void func_8008EEC0(void) {
    func_8008E288(0, 0, 0x78);
    func_8008E288(1, 0, 0x78);
    func_8008E3B8(3);
    func_8008E3B8(6);
    func_800147A8(8);
}
