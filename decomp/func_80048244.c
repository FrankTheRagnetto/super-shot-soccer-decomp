/* special_dribble16_timer - Ends the kind-16 special dribble after 2 seconds (pause not counted) or as soon as the player loses the ball, clearing his special state and the ball's special mark. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800F0F42;
extern u8 D_800F7852;
extern u8 D_800F7D28[];
void task_sleep(s32);
void special_shot_finish(u8);
void task_exit(void);

void special_dribble16_timer(u16 *arg0, u8 arg1) {
    s32 i = 0x78;

    while (i > 0) {
        if (D_800F7852 == 0) {
            i--;
        }
        if (D_800F0F42 != arg1) {
            break;
        }
        task_sleep(1);
    }
    *arg0 &= 0xFBFF;
    D_800F7D28[0x17D1] = 0x6A;
    special_shot_finish(arg1);
    task_exit();
}
