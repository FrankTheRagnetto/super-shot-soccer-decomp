/* camera_script_task - The camera job that plays a camera script from start to end and then keeps the camera moving each frame. */
#include "m2c_macros.h"
extern void *D_800DA1D0[];
extern void *D_800DA880[];
extern void *D_800DAFC4[];
extern void *D_801028D4;
void camera_script_run();
void camera_update_frame(void);
void camera_cutscene_end(void);

void camera_script_task(unsigned short arg0) {
    if (arg0 < 0x32) {
        D_801028D4 = D_800DA1D0[arg0];
    } else {
        D_801028D4 = D_800DA880[arg0 - 0x32];
    }
    camera_script_run();
    for (;;) {
        camera_update_frame();
    }
}

void D_80076E2C(unsigned short arg0) {
    void *v = D_800DAFC4[arg0];
    if (v != 0) {
        D_801028D4 = v;
        camera_script_run();
        camera_cutscene_end();
    }
}
