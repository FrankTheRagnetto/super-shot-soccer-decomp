/* camera_orbit_update_moving - Updates the camera when it circles around a point that is itself sliding along, during scripted camera moves. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern s32 D_801029A0;
extern s32 D_801028C0[3];
extern s32 D_80102988[3];
extern u8 D_80102906;
extern u8 D_801028EE;
extern u8 D_801028A8[];
extern u8 D_80102934[];
extern u8 D_80102950[];
extern u8 D_80102968[];
extern u8 D_801029B8[];
extern u8 D_801028CC[];
extern u8 D_801028E8[];
extern u8 D_80102900[];
void camera_look_at_target_set(s32);
void camera_eye_from_angles(void);
void camera_smooth_apply(u8, u8);
void cam_axis_step(u8 *, u8 *, u8 *, u8 *, s32);
void cam_angle_step(u8 *, u8 *, u8 *, u8 *, s32);
void camera_zoom_update(void);

void camera_orbit_update_moving(void) {
    camera_look_at_target_set(D_801029A0);
    D_801028C0[0] += D_80102988[0];
    D_801028C0[1] += D_80102988[1];
    D_801028C0[2] += D_80102988[2];
    camera_eye_from_angles();
    camera_smooth_apply(D_80102906, D_801028EE);
    cam_axis_step(D_801028A8, D_80102934, D_80102950, D_80102968, 0x10);
    cam_angle_step(D_801029B8, D_801028CC, D_801028E8, D_80102900, 0x80);
    cam_angle_step(D_801029B8 + 2, D_801028CC + 2, D_801028E8 + 2, D_80102900 + 2, 0x40);
    camera_zoom_update();
}
