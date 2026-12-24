/* ball_kick_preset - Kicks the ball in a direction at one of three fixed strengths (soft, very hard, medium) with the kick sound, for scripted kicks. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x1704];
    s16 x1704;
    u8 pad1[0x1728 - 0x1706];
    s32 x1728;
    u8 pad2[0x1730 - 0x172C];
    s32 x1730;
} D_800F7D28_t;

extern D_800F7D28_t D_800F7D28;
extern s32 D_80079C8C;
void sfx_play(s32);
void ball_kick_reset(void);
void ball_set_launch_angle(s32);
void ball_path_refresh(void);
void task_start(void *, s32);

void ball_kick_preset(s32 arg0, s16 arg1) {
    s32 var_s2;

    sfx_play(0xA);
    ball_kick_reset();
    D_800F7D28.x1704 = arg1;
    switch (arg0) {
    case 0:
        D_800F7D28.x1730 = 0x23000;
        D_800F7D28.x1728 = 0x2000;
        var_s2 = 0x80;
        break;
    case 1:
        D_800F7D28.x1730 = 0x64000;
        D_800F7D28.x1728 = 0x2000;
        var_s2 = 2;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        D_800F7D28.x1730 = 0x46000;
        D_800F7D28.x1728 = 0x2000;
        var_s2 = 0x80;
        break;
    }
    ball_set_launch_angle(var_s2);
    ball_path_refresh();
    task_start(&D_80079C8C, 0x27);
}
