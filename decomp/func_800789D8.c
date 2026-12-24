/* camera_eye_from_angles - Works out where the camera stands from the point it looks at, its two angles and its distance. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { s16 vx, vy, vz, pad; } SVEC;
typedef struct { s32 vx, vy, vz, pad; } VEC;

extern SVEC D_801029B8;
extern s32 D_801028A8;
extern VEC D_801028B0;
extern VEC D_801028C0;
s32 rsin(s32);
s32 rcos_v3(s32);
s32 func_80075D48(s32, s32);

void func_800789D8(void) {
    s32 s1;
    s32 s2;
    s32 s3;
    s32 s5;
    s32 s4;

    s1 = rsin(D_801029B8.vx);
    s2 = rcos_v3(D_801029B8.vx);
    s3 = rsin(D_801029B8.vy);
    s5 = rcos_v3(D_801029B8.vy);
    s4 = func_80075D48(s1, D_801028A8);
    D_801028B0.vy = D_801028C0.vy + func_80075D48(s2, D_801028A8);
    D_801028B0.vx = D_801028C0.vx + func_80075D48(s3, s4);
    D_801028B0.vz = D_801028C0.vz + func_80075D48(s5, s4);
}
