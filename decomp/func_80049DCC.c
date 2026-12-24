/* special31_keeper_wall_wait - Special kind 31: for up to about 5 seconds watches the ball in front of the goalkeeper and, as soon as its path is about to cross the wide line in front of him, stops it and makes him catch it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad0[4];
    u16 angle;
    u8 pad[0x10];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0xC];
    s32 w;
    u8 pad2[0xCC];
} Obj;

extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern s32 D_800FC388[2];
extern s32 D_800F7918[2];
extern u8 D_80049B68[];
extern u8 D_80049C68[];
int player_task_start();
int task_sleep();
int rsin();
int rcos_v3();
int fixed_mul();
int segments_intersect();

void special31_keeper_wall_wait(u8 arg0) {
    s32 side;
    Obj *p;
    s32 i;
    s16 ang;
    s32 s;
    s32 c;
    struct { s32 x, y; } a, b;

    side = 0xB;
    if (arg0 < 0xB) {
        side = 0;
    }
    p = &D_800F7D28[side];
    player_task_start(D_80049B68, p, (u8)side);
    for (i = 0; i < 0x11D; i++) {
        D_800FC388[0] = p->x;
        D_800FC388[1] = p->y;
        if (D_800E9780[side] < 0x1C6E39 && D_800F7D28[23].z < 0x555554) {
            ang = p->angle + 0x400;
            s = fixed_mul(rsin(ang), 0x555553);
            c = fixed_mul(rcos_v3(ang), 0x555553);
            a.x = D_800FC388[0] + s;
            a.y = D_800FC388[1] + c;
            b.x = D_800FC388[0] - s;
            b.y = D_800FC388[1] - c;
            if (segments_intersect(a.x >> 12, a.y >> 12, b.x >> 12, b.y >> 12,
                              D_800F7D28[23].x >> 12, D_800F7D28[23].y >> 12,
                              D_800F7918[0] >> 12, D_800F7918[1] >> 12) == 1) {
                D_800F7D28[23].w = 0;
                player_task_start(D_80049C68, p, (u8)side);
                task_sleep(0xB4);
                return;
            }
        }
        task_sleep(1);
    }
}
