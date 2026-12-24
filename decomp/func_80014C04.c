/* archive_load_temp - Loads a numbered archive file into free memory just for a moment (not kept). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 *D_800E9654;
extern s32 D_800E9650;
s32 archive_read_entry(u16, u8 *, s32);
void fatal_error(s32, s32);
s32 archive_check_stub(s32);

u8 *archive_load_temp(u16 arg0) {
    u8 *buf = D_800E9654;
    s32 n = archive_read_entry(arg0, buf, D_800E9650);
    *(s32 *)(buf + n) = 0;
    if (buf != D_800E9654) {
        fatal_error(0x53, 0x13);
    }
    if (archive_check_stub(n) == -1) {
        fatal_error(0x53, 0xD);
    }
    return buf;
}
