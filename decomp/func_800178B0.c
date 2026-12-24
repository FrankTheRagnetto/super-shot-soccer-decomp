/* title_intro_skippable - Plays the title animation with the first music track at start-up; after one second Start or Cross jumps straight to its end; says whether it was skipped. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

extern s32 D_80096B58;
extern s32 D_80096B60;
extern u16 D_800F0FB0;
extern u8 D_800F77AD;
void set_clear_color(s32, s32, s32);
void tim_load(s32);
void script_start(s32 *, s32);
void music_request_stop(void);
void music_request_play(s32, s32);
s32 script_is_running(void);
void sfx_play(s32);
void script_stop(void);
void script_play_wait(s32 *, s32);
void task_sleep(s32);

s32 title_intro_skippable(void) {
    s32 i;

    set_clear_color(0, 0, 0);
    tim_load(0x190);
    D_800F77AD = 1;
    script_start(&D_80096B58, 1);
    i = 0;
    music_request_stop();
    music_request_play(0, 1);
    while (script_is_running() == 1) {
        if (i > 60 && (D_800F0FB0 & 0x840)) {
            music_request_stop();
            sfx_play(3);
            script_stop();
            script_play_wait(&D_80096B60, 1);
            return 1;
        }
        if (i < 1000) {
            i++;
        }
        task_sleep(1);
    }
    music_request_stop();
    return 0;
}
