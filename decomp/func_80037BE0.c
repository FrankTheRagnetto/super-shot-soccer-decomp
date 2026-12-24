/* move_anim_until_class_changes - Lets a player's movement animation play to the end, but if his distance/angle situation to his target changes or he gets a new action, switches him to a given animation and reports it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void task_sleep(s32);
s32 obj_dist2_to_target(u8 *);
u16 move_situation_class(u8 *, u8, s32, s16);
s32 run_anim_matching_start_frame(u8 *, s32);
void obj_anim_change(u8 *, u8, u16, s32, s32, s32);

s32 move_anim_until_class_changes(u8 *arg0, u8 arg1, u8 arg2, u16 arg3, s16 arg4, u16 arg5) {
    s32 ret;

    ret = 0;
    task_sleep(arg2);
    while (!(arg0[0x70] & 0x80)) {
        if (move_situation_class(arg0, arg1, obj_dist2_to_target(arg0), arg4) != arg3) {
            ret = -1;
            break;
        }
        if (arg0[2] != arg0[3]) {
            ret = -1;
            break;
        }
        task_sleep(1);
    }
    if (ret == -1) {
        obj_anim_change(arg0, arg1, arg5, 0x159, 0xE3, run_anim_matching_start_frame(arg0, 0));
    }
    return ret;
}
