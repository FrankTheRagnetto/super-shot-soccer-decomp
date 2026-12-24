/* tim_load_at - Loads a picture file from the disc into video memory shifted by the given offsets. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 archive_load_temp(u16);
void tim_upload_offset(s32, s16, s16, s16, s16);

void tim_load_at(u16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    tim_upload_offset(archive_load_temp(arg0), arg1, arg2, arg3, arg4);
}
