/* knockout_won_ending - After the player wins the 16-team Knockout, plays his team's ending movie, unlocks hidden team 33 in team select and goes to the memory-card save. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800F77AD, D_8010C547;
void heap_reset(void);
void clear_screen_vram(void);
void task_sleep(s32);
s32 any_ending_seen(void);
void movie_play(s32, s32);
void fade_clear(void);
void screen_mode_set(s32);
void memcard_overlay_run(s32);

void knockout_won_ending(u16 arg0) {
    heap_reset();
    D_800F77AD = 0;
    clear_screen_vram();
    task_sleep(2);
    if (any_ending_seen() != 0) {
        movie_play((arg0 >> 2) + 2, 1);
    } else {
        movie_play((arg0 >> 2) + 2, 0);
    }
    D_800F77AD = 0;
    clear_screen_vram();
    task_sleep(2);
    fade_clear();
    screen_mode_set(5);
    D_8010C547 = 1;
    memcard_overlay_run(1);
    D_800F77AD = 0;
}
