/* bracket_markers_close_in - Animation step of the bracket: slides the markers of the teams that won sideways towards each other, 2 pixels a frame, while the player's marker keeps blinking. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void sprite_vec_get(s32, s32, s32 *);
void sprite_vec_set(s32, s32, s32 *);
void bracket_blink_player(void);
void task_sleep(s32);

void bracket_markers_close_in(s32 arg0, s32 arg1, s8 *arg2, s32 arg3) {
    s32 sp10[2];
    s32 n;
    s32 i;
    s32 j;

    n = arg0 >> 1;
    for (i = 0; i < n; i++) {
        for (j = 0; j < arg1; j++) {
            if (arg2[j] > 0) {
                sprite_vec_get(arg2[j], 0, sp10);
                if (j & arg3) {
                    sp10[0] -= 0x2000;
                } else {
                    sp10[0] += 0x2000;
                }
                sprite_vec_set(arg2[j], 0, sp10);
            }
        }
        bracket_blink_player();
        task_sleep(1);
    }
}
