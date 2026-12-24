/* sfx_slots_clear - Empties the two sets of 12 slots that track short sound effects. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 a; s16 b; s32 c; s32 d; } S;
extern S D_8010C300[];
extern S D_8010C390[];

void sfx_slots_clear(void) {
    s32 i;
    for (i = 0; i < 12; i++) {
        D_8010C300[i].a = 0xFF;
        D_8010C300[i].b = 0;
        D_8010C300[i].c = 0;
        D_8010C300[i].d = 0;
        D_8010C390[i].a = 0xFF;
        D_8010C390[i].b = 0;
        D_8010C390[i].c = 0;
        D_8010C390[i].d = 0;
    }
}
