/* model_load_copies - Loads a 3D model once and puts N copies of it in object slots spaced evenly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern s32 D_800E9650;
extern u32 D_800E9654;
s32 archive_read_entry(s32, u32, s32);
void model_link_slot(u32, s32);
void heap_alloc(u32);
void mem_copy(u32, u32, u32);

void model_load_copies(u16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 size;
    u32 base;
    u32 i;

    size = (archive_read_entry(arg0, D_800E9654, D_800E9650) + 3) & ~3;
    base = D_800E9654;
    model_link_slot(base, arg1);
    heap_alloc(size);
    arg1 += arg3;
    for (i = 0; i < arg2 - 1; i++) {
        mem_copy(base, D_800E9654, size);
        model_link_slot(D_800E9654, arg1);
        heap_alloc(size);
        arg1 += arg3;
    }
}
