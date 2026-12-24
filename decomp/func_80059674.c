/* special_fx_load_test_models_unused - Would load a fixed set of three effect 3D models into both teams' effect slots, a leftover test loader that the shipped game never calls. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void special_fx_load_test_models_unused(void) {
    model_load_slot(0x1A1, 0x1DC);
    model_load_slot(0x1A7, 0x1DD);
    model_load_slot(0x1B3, 0x1DE);
    model_load_slot(0x1A1, 0x1E1);
    model_load_slot(0x1A7, 0x1E2);
}
