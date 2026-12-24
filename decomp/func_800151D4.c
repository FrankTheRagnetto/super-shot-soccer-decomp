/* formation_data_load - Loads from the disc the positioning data of one team formation (where each player stands in each zone of the pitch). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void archive_read_entry(s32, s32, s32);

void formation_data_load(u8 arg0, s32 arg1) {
    archive_read_entry(arg0 + 0xB, arg1, 0x3500);
}
