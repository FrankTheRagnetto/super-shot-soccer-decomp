/* special_shockwave_user_pose - During the shockwave special (kind 27) the player who used it stands still and cannot be picked while the ball is loose (at most 1.5 seconds), then plays on. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16;
extern u8 D_800F0F42;
void task_sleep(int);
void player_task_restart(u8);
typedef struct { u16 flags; char pad[0x2E]; int x30; int x34; } S;
void special_shockwave_user_pose(S *arg0, u8 arg1) {
    int i;
    arg0->x34 = 0;
    arg0->x30 = 0;
    arg0->flags |= 0x2000;
    task_sleep(4);
    i = 0;
    if (D_800F0F42 == 0x17) {
        do {
            task_sleep(1);
            i++;
        } while (i < 0x5A && D_800F0F42 == 0x17);
    }
    arg0->flags &= 0xDFFF;
    player_task_restart(arg1);
}
