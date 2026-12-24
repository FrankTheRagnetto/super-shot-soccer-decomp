/* sound_resume_all - After the pause, brings every sound back to its volume and restarts the background-sound job. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    s16 id;
    s16 pad2;
    s32 val;
    s32 pad8;
} Ent;

extern Ent D_8010C428[];
extern Ent D_8010C300[];
extern Ent D_8010C390[];
void func_800C5784(s32, s32, s32, s32);
void func_80014728(s32);

void func_8008DF10(void) {
    s32 i;
    s32 v;

    for (i = 0; i < 8; i++) {
        v = (D_8010C428[i].val << 4) >> 16;
        if (D_8010C428[i].id < 0x18) {
            func_800C5784(D_8010C428[i].id, 0, v, 1);
        }
    }
    for (i = 0; i < 12; i++) {
        v = (D_8010C300[i].val << 4) >> 16;
        if (D_8010C300[i].id < 0x18) {
            func_800C5784(D_8010C300[i].id, 0, v, 1);
        }
    }
    for (i = 0; i < 12; i++) {
        v = (D_8010C390[i].val << 4) >> 16;
        if (D_8010C390[i].id < 0x18) {
            func_800C5784(D_8010C390[i].id, 0, v, 1);
        }
    }
    func_80014728(8);
}
