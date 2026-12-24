/* fx_particle_init_jitter - Starts one effect particle at a given spot with a small random offset, full brightness and normal size; used by the spark/particle piece shared by several special shots. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 pad0[4];
    u16 unk8;
    u16 pad1[7];
} D4E64;

typedef struct {
    u16 unk0[3];
    s16 unk6[3];
    s16 unkC;
    s16 unkE;
    u8 unk10;
    u8 unk11;
    u8 unk12;
} Obj;

extern D4E64 D_800D4E64[];
s32 rand16(void);

void fx_particle_init_jitter(Obj *arg0, u16 *arg1, u8 arg2) {
    D4E64 *e;
    s32 i;
    u16 u;
    s16 t;

    e = &D_800D4E64[arg2];
    arg0->unk10 = 0x80;
    arg0->unk12 = 0xF;
    arg0->unk11 = 1;
    arg0->unkE = 0;
    arg0->unkC = 0x400;
    for (i = 0; i < 3; i++) {
        t = rand16() % (e->unk8 * 2);
        u = arg1[i];
        arg0->unk6[i] = t - e->unk8;
        arg0->unk0[i] = u;
    }
}

void fx_particle_empty_stub(void) {
}
