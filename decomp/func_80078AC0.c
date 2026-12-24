/* camera_angles_from_eye - Works out the camera's angles and distance from where it stands and where it looks, keeping the distance within limits. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { s32 x; s32 y; s32 z; } VEC;
typedef struct { s16 x; s16 y; s16 z; } SVEC;

s32 SquareRoot0_v3(s32);
s32 ratan2_v4(s32, s32);

extern VEC D_801028B0;
extern VEC D_801028C0;
extern SVEC D_801029B8;
extern s32 D_801028A8;
extern s32 D_80102994;
extern s32 D_80102998;

void camera_angles_from_eye(void) {
    s32 dx;
    s32 ax;
    s32 ay;
    s32 dy;
    s32 dz;
    s32 xz;
    s32 h;

    dx = D_801028B0.x - D_801028C0.x;
    ax = (dx + 0x800) >> 12;
    dz = D_801028B0.z - D_801028C0.z;
    xz = (dz + 0x800) >> 12;
    ax = ax * ax;
    ax += xz * xz;
    dy = D_801028B0.y - D_801028C0.y;
    ay = (dy + 0x800) >> 12;
    h = SquareRoot0_v3(ax) << 12;
    D_801029B8.y = ratan2_v4(dx, dz);
    D_801029B8.x = ratan2_v4(h, dy);
    D_801028A8 = SquareRoot0_v3(ax + ay * ay) << 12;
    if (D_801028A8 < D_80102994) {
        D_801028A8 = D_80102994;
    } else if (D_80102998 < D_801028A8) {
        D_801028A8 = D_80102998;
    }
}
