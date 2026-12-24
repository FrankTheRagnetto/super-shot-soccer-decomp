/* camera_special_scene_start - Starts the special camera shot that goes with a special shot, if that shot has one and none is already playing. */
#include "m2c_macros.h"
extern void *D_800DAFC4[];
extern char D_801028D2;
extern short D_80102918;
extern char D_80102940;
extern signed char D_80102974;
extern void D_80076E2C();
void camera_script_state_reset(void);
void task_start_arg1(void *, int, int);

void camera_special_scene_start(unsigned short arg0, unsigned char arg1) {
    if (D_800DAFC4[arg0] != 0 && D_80102974 == 0) {
        D_801028D2 = arg0 + 0x80;
        D_80102918 = arg0;
        camera_script_state_reset();
        D_80102974 = 1;
        D_80102940 = arg1;
        task_start_arg1(D_80076E2C, 5, arg0);
    }
}
