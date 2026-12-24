/* nearest_of_ten_to_point - Finds which of 10 players (one team) is closest to a point, and how far. */
#include "m2c_macros.h"
typedef unsigned short u16; typedef unsigned int u32;
typedef struct { int x; int z; char pad[0xF8]; } Pl;
extern Pl D_800F7D40[];
typedef struct { u16 idx; u32 dist; } Res;
Res nearest_of_ten_to_point(u16 start, int x, int z) {
    Res r;
    u16 i;
    int dx, dz;
    u32 d;
    r.dist = -1;
    for (i = start; i < start + 10; i++) {
        dx = (x - D_800F7D40[i].x) >> 12;
        dz = (z - D_800F7D40[i].z) >> 12;
        d = dx * dx + dz * dz;
        if (d < r.dist) {
            r.dist = d;
            r.idx = i;
        }
    }
    return r;
}
