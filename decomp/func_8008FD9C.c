/* tournament_continue_load - Continues a saved competition by loading it from the memory card (one save type per competition). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800F77AD;
extern u8 D_8009CB48[];
void script_channel_start(s32, u8 *);
void task_sleep(s32);
void clear_screen_vram(void);
s32 memcard_load_competition(s32);
void squad_prepare_next_match(void);
void music_request_play(s32, s32);

s32 tournament_continue_load(s32 arg0) {
    s32 ret;

    D_800F77AD = 0;
    script_channel_start(2, D_8009CB48);
    task_sleep(1);
    clear_screen_vram();
    switch (arg0) {
    case 1:
        ret = memcard_load_competition(2);
        break;
    case 2:
        ret = memcard_load_competition(4);
        break;
    case 3:
        ret = memcard_load_competition(6);
        break;
    }
    if (ret == 0) {
        squad_prepare_next_match();
    } else {
        task_sleep(1);
        music_request_play(1, 1);
        task_sleep(4);
    }
    return ret;
}
