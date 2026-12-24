/* camera_update_frame - Each frame moves the camera in the way its current mode says, then waits for the next frame. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

extern u8 D_801028E4;
extern u8 D_801029B4;
extern s32 D_801028B0[];
extern s32 D_801028D8[];
extern s32 D_801028F0[];
extern s32 D_80102920[];
extern s16 D_801029B8[];
extern s16 D_801028CC[];
extern s16 D_801028E8[];
extern s16 D_80102900[];
extern u8 D_80102906;
extern u8 D_801028EE;

void camera_orbit_update_moving();
void camera_follow_update();
void camera_orbit_update();
void camera_free_update();
void cam_axis_step();
void cam_angle_step();
void camera_smooth_apply();
void camera_zoom_update();
void task_sleep();

void camera_update_frame(void) {
    if (D_801028E4 != 2) {
        if (D_801028E4 == 0) {
            if (D_801029B4 == 0) {
                camera_orbit_update_moving();
            } else {
                camera_follow_update();
            }
        } else if (D_801029B4 == 0) {
            camera_orbit_update();
        } else {
            camera_free_update();
        }
    } else {
        cam_axis_step(&D_801028B0[0], &D_801028D8[0], &D_801028F0[0], &D_80102920[0], 0x80);
        cam_axis_step(&D_801028B0[1], &D_801028D8[1], &D_801028F0[1], &D_80102920[1], 0x40);
        cam_axis_step(&D_801028B0[2], &D_801028D8[2], &D_801028F0[2], &D_80102920[2], 0x20);
        cam_angle_step(&D_801029B8[0], &D_801028CC[0], &D_801028E8[0], &D_80102900[0], 0x80);
        cam_angle_step(&D_801029B8[1], &D_801028CC[1], &D_801028E8[1], &D_80102900[1], 0x40);
        camera_smooth_apply(D_80102906, D_801028EE);
        camera_zoom_update();
    }
    task_sleep(1);
}
