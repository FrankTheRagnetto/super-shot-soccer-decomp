/* goal_net_init - At match start, finds the 18 movable points of the goal-net model and remembers their resting positions so the net can bulge and spring back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u16 a; u16 b; u16 c; u16 d; } Ent;
typedef struct { u8 f0; u8 f1; s16 a[18]; s16 b[18]; s16 c[18]; } Tab;
typedef struct { s32 f0; s32 f4; s32 f8; } Res;
extern u8 D_800DC350[];
extern Res D_800E9810;
extern Tab D_801029E0;
extern Ent *D_80102B60[];
Ent *model_vertex_table_get(s32);

void goal_net_init(void) {
    s16 i;
    Ent *e;

    D_801029E0.f0 = 0;
    D_801029E0.f1 = 0;
    for (i = 0; i < 18; i++) {
        e = model_vertex_table_get(D_800E9810.f8) + D_800DC350[i];
        D_80102B60[i] = e;
        D_801029E0.a[i] = e->a;
        D_801029E0.b[i] = e->b;
        D_801029E0.c[i] = e->c;
    }
}
