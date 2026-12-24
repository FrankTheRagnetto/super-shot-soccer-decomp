/* exec_program_by_index - Leaves the main program and starts one of the game's other programs on the disc (e.g. ANIM.EXE) chosen by number. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern char *D_800DDB2C[];
extern void exec_program(char *);

void exec_program_by_index(s32 arg0) {
    exec_program(D_800DDB2C[arg0]);
}
