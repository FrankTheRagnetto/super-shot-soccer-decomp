/* archive_read_entry_cd - Reads one numbered file from the CDALL.BIN archive off the disc, switching the drive to data mode first and clearing music requests after. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
#define NULL 0
extern s32 D_80104F98;
extern u8 D_8010477E;
extern u8 D_8010715C;
void func_8008CC54(void);
s32 func_8008C8A8(u16, s32, s32);
s32 func_8008CACC(u16 arg0, s32 arg1, s32 arg2) {
    s32 r;
    D_80104F98 = 1; func_8008CC54();
    r = func_8008C8A8(arg0, arg1, arg2);
    D_8010477E = 0;
    D_80104F98 = 0;
    D_8010715C = 0;
    return r;
}
