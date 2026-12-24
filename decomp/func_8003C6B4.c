/* keep_out_of_restart_circle - At kick-off keeps every player except the taker outside the circle around the restart spot (the centre circle). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x8C];
    s32 x;
    s32 y;
    s32 pad94;
    s32 px;
    s32 py;
} Obj;

typedef struct {
    s32 x;
    s32 y;
} Vec2;

extern Vec2 D_800F78D8;

s32 ratan2_v4(s32, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
void obj_set_target_on_pitch(Obj *, s32, s32);

void keep_out_of_restart_circle(Obj *arg0) {
    s32 dx;
    s32 dy;
    s16 ang;
    s32 nx;
    s32 t;

    nx = arg0->x;
    dx = (nx - D_800F78D8.x) >> 12;
    t = arg0->y;
    dy = (t - D_800F78D8.y) >> 12;
    if (dx * dx + dy * dy <= 0x1C6E38) {
        t = -dx;
        ang = ratan2_v4(t, -dy);
        nx = D_800F78D8.x - rsin(ang) * 0x555;
        obj_set_target_on_pitch(arg0, nx, D_800F78D8.y - rcos_v3(ang) * 0x555);
        arg0->px = arg0->x;
        arg0->py = arg0->y;
    }
}
