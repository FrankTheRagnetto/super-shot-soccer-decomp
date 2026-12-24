/* camera_smooth_apply - Moves the camera a step towards where it should be and eases its angles towards their targets, then writes the final camera position and viewing direction used to draw the match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
typedef struct { s32 x, y, z, x2, y2, z2, a, b; } S_VIEW;

extern V3 D_80102958;
extern V3 D_801028B0;
extern S3 D_80102944;
extern S3 D_801029B8;
extern S_VIEW D_800F7C98;

s32 angle_blend_shortest();
s32 rsin();
s32 rcos_v3();
s32 fixed_mul();

void camera_smooth_apply(s32 arg0, s32 arg1) {
    s32 a0;
    s32 v0;
    s32 s0;
    s32 s4;
    s32 s5;
    s32 s3;
    s32 v0_2;

    a0 = arg0 & 0xFFFF;
    v0 = (0x10 - a0) & 0xFFFF;
    s0 = (0x100 - ((arg1 & 0xFFFF) << 4)) & 0xFFFF;

    D_80102958.x = (D_80102958.x * a0 + D_801028B0.x * v0) >> 4;
    D_80102958.y = (D_80102958.y * a0 + D_801028B0.y * v0) >> 4;
    D_80102958.z = (D_80102958.z * a0 + D_801028B0.z * v0) >> 4;

    D_80102944.x = angle_blend_shortest(D_80102944.x, D_801029B8.x, s0);
    D_80102944.y = angle_blend_shortest(D_80102944.y, D_801029B8.y, s0);
    D_80102944.z = angle_blend_shortest(D_80102944.z, D_801029B8.z, s0);

    D_800F7C98.x = D_80102958.x >> 0xC;
    D_800F7C98.y = D_80102958.y >> 0xC;
    D_800F7C98.z = D_80102958.z >> 0xC;

    s4 = rsin(D_80102944.x);
    s5 = rcos_v3(D_80102944.x);
    s3 = fixed_mul(rsin(D_80102944.y), s4);
    v0_2 = fixed_mul(rcos_v3(D_80102944.y), s4);

    D_800F7C98.y2 = D_800F7C98.y - s5;
    D_800F7C98.x2 = D_800F7C98.x - s3;
    D_800F7C98.z2 = D_800F7C98.z - v0_2;
}
