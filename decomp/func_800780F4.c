/* camera_free_update - Updates the camera when its own position glides along and it turns to keep looking at its target, during scripted camera moves. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern s32 D_801028B0[];
extern s32 D_801028D8[];
extern s32 D_801028F0[];
extern s32 D_80102920[];
extern u8 D_80102906;
extern u8 D_801028EE;

void cam_axis_step(s32 *, s32 *, s32 *, s32 *, s32);
void camera_angles_from_eye(void);
void camera_smooth_apply(u8, u8);
void camera_zoom_update(void);

void camera_free_update(void) {
    cam_axis_step(D_801028B0, D_801028D8, D_801028F0, D_80102920, 0x80);
    cam_axis_step(D_801028B0 + 1, D_801028D8 + 1, D_801028F0 + 1, D_80102920 + 1, 0x40);
    cam_axis_step(D_801028B0 + 2, D_801028D8 + 2, D_801028F0 + 2, D_80102920 + 2, 0x20);
    camera_angles_from_eye();
    camera_smooth_apply(D_80102906, D_801028EE);
    camera_zoom_update();
}
