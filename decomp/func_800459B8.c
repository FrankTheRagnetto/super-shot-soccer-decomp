/* special_shot_start - Starts a special shot for a player: records which shot and who, and starts its picture effect. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern s8 D_800FB585;
extern u8 D_800E9664;
extern u8 D_800F0FA7;
extern u8 D_800FC374[2][3];
extern void D_800514F8(void);
s32 special_fx_frame_set(s32, s32);
s32 camera_special_scene_start(u16, u8);
void task_start_arg3(void (*)(void), s32, u8, s32, s32);

void special_shot_start(u8 arg0, s32 arg1) {
    s32 k;
    s32 id;
    s32 q;

    if (D_800FB585 == 1) {
        q = arg1 / 3;
        k = q * 4;
        if (D_800E9664 == D_800FB585 && arg0 >= 11) {
            k += 2;
        }
        if (arg0 < 11) {
            id = 10;
            D_800FC374[0][0] = q;
            D_800FC374[0][2] = arg1;
            D_800FC374[0][1] = arg0;
            if (D_800F0FA7 != 0) {
                k++;
            }
            special_fx_frame_set(0, 1);
        } else {
            id = 11;
            D_800FC374[1][0] = q;
            D_800FC374[1][2] = arg1;
            D_800FC374[1][1] = arg0;
            if (D_800F0FA7 == 0) {
                k++;
            }
            special_fx_frame_set(0, 2);
        }
        camera_special_scene_start(k, arg0);
        task_start_arg3(D_800514F8, id, arg0, arg1, 0);
    }
}
