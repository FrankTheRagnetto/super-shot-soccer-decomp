/* special_shot_f11_launch - Fires the special shot of family 0x11: the ball sets off sideways towards a point far ahead and is then flown by its own special motion routine. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct {
    char pad0[0x1704];
    s16 a1704; s16 a1706;
    char pad1708[0x1718 - 0x1708];
    s32 a1718; s32 a171C; s32 a1720; s32 a1724; s32 a1728; s32 pad172C; s32 a1730;
    char pad1734[0x178C - 0x1734];
    s32 a178C; s32 a1790;
} G;
extern G D_800F7D28;
s32 rcos_v3(s32);
s32 rsin(s32);
void ball_straight_then_drop_task(void);
void sfx_play(s32);
void ball_kick_reset(void);
void ball_set_kicker(u8, s32, s32);
s32 fixed_mul(s32, s32);
void ball_path_refresh(void);
void task_start(void (*)(void), s32);

void special_shot_f11_launch(u8 arg0, s16 arg1) {
    G *g;

    sfx_play(0xB);
    ball_kick_reset();
    ball_set_kicker(arg0, 0, 0x11);
    g = &D_800F7D28;
    if (g->a1720 <= 0) {
        g->a1720 = 0x1000;
    }
    g->a1730 = 0x4B000;
    g->a1724 = 0;
    g->a1728 = 0;
    g->a178C = g->a1718 - fixed_mul(rsin(arg1), 0x666664);
    g->a1790 = g->a171C - fixed_mul(rcos_v3(arg1), 0x666664);
    g->a1704 = (arg1 + 0x400) & 0xFFF;
    g->a1706 = -0x38;
    ball_path_refresh();
    task_start(ball_straight_then_drop_task, 0x27);
}
