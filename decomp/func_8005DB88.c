/* fx_sprite_init - Sets up a flat effect sprite, picking its picture for the home or away team. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u16 x, y; } Pt;
typedef struct { u8 pad[4]; u8 id; u8 pad5; } Ent6;
typedef struct { s16 x, y, w, h; } R8;
typedef struct { u8 pad[0xC]; RECT r[1]; } Item8;
typedef struct {
    u8 pad[0x28];
    RECT r;
    s16 h30;
    s16 h32;
    u16 idx;
    s8 b36;
} Obj;

extern Ent6 D_800D45F4[];
Item8 *fx_anim_record_get(u8);

void fx_sprite_init(Obj *arg0, u16 arg1, u8 arg2, u8 arg3) {
    Pt p;
    Item8 *base;
    Ent6 *e;

    e = &D_800D45F4[arg2];

    base = fx_anim_record_get(e->id);
    arg0->idx = arg1;
    arg0->b36 = 0;
    if (arg3 == 1) {
        p.x = 0x300;
        p.y = 0x100;
    } else {
        p.x = 0x340;
        p.y = 0x100;
    }
    arg0->r = base->r[arg0->idx];
    arg0->h30 = 0;
    arg0->h32 = 0;
    arg0->r.x += p.x;
    arg0->r.y += p.y;
}
