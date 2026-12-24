/* tim_load - Loads a picture from the disc archive into video memory at its own stored place. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void tim_load(s32 arg0) {
    tim_upload_offset(archive_load_temp(arg0 & 0xFFFF), 0, 0, 0, 0);
}
