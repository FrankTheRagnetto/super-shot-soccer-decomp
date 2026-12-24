/* special_team_powerup - A special that boosts the whole team's abilities by 60% for about 7.5 seconds, then puts them back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u8 a, b, c; } Rec3;
extern s8 D_800FC3B0;
extern Rec3 D_800FC374[];
void team_stats_boost();
void task_sleep();
void special_shot_finish();
void task_exit();

void special_team_powerup(u8 arg0) {
    s32 i;
    s32 t;

    D_800FC3B0 = 1;
    team_stats_boost(arg0, 0x1999);
    for (i = 0; i < 450; i++) {
        if (D_800FC3B0 == 0) {
            team_stats_boost(arg0, 0x1999);
        }
        task_sleep(1);
    }
    t = arg0 >= 11;
    D_800FC374[t].a = 0x6A;
    team_stats_boost(arg0, 0x1000);
    special_shot_finish(arg0);
    task_exit();
}
