/* special_fx_load_common_pics_unused - Would load 26 shared special-shot effect pictures from the disc into video memory, but nothing in the shipped game ever calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void special_fx_load_common_pics_unused(void) {
    tim_upload_offset(archive_load_temp(0x19D), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x19E), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x196), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x197), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x198), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x19F), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A0), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x199), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x19A), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x19B), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x19C), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A2), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A3), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A4), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A5), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A6), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A8), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1A9), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1AA), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1AB), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1AC), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1AD), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1B2), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1AF), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1B0), 0, 0, 0, 0);
    tim_upload_offset(archive_load_temp(0x1AE), 0, 0, 0, 0);
}
