/* anim_start_by_run_phase - Starts a dribbling cut move in the version that fits the step the running player is on, waiting a frame when his current step can't link into it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 id;
    u8 b2;
    u8 b3;
} E;

typedef struct {
    u8 pad[0x6E];
    u16 x6E;
    u8 pad2[4];
    s16 x74;
} S;

extern s8 D_800F955C;
extern s8 D_800F955D;
s32 run_cycle_phase(S *);
void task_sleep(s32);
void player_anim_start_turned(void *, u8, u16, s32, s32, u8);

void anim_start_by_run_phase(S *arg0, u8 arg1, E *arg2, s16 arg3) {
    E *p;
    s32 temp_a3;

    if ((u16)(arg0->x6E - 0x24) < 0x4C) {
        while (1) {
            p = (E *)(((run_cycle_phase(arg0) * 2) & 0x3FC) + (s32)arg2);
            temp_a3 = p->b3 * 0x10;
            if (p->id < 0x1FF) {
                break;
            }
            arg0->x74 = temp_a3;
            task_sleep(1);
        }
        player_anim_start_turned(arg0, arg1, p->id, temp_a3, arg3, p->b2);
        return;
    }
    player_anim_start_turned(arg0, arg1, arg2->id, arg2->b3 * 0x10, arg3, arg2->b2);
}

s32 player_team_is_human(u8 arg0) {
    if (arg0 < 11) {
        if (D_800F955C == -1) {
            return 0;
        }
    } else {
        if (D_800F955D == -1) {
            return 0;
        }
    }
    return -1;
}
