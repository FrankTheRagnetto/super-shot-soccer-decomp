/* task_run_all - Every frame walks the 40 job slots: counts down the sleeping ones and wakes them at zero, and lets the ready ones run their next step. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 type;
    u16 timer;
    s32 a4;
    s32 a8;
    s32 pad;
    s32 a10;
    s32 a14;
    s32 pad2[2];
} Ent;

extern Ent *D_800F9590;
extern u16 D_800F9594;
extern Ent D_800F9598;

void task_switch_to_sleeping();
void task_switch_to_new(s32, s32, s32, s32);

void task_run_all(void) {
    D_800F9590 = &D_800F9598;
    D_800F9594 = 0;
    do {
        if (D_800F9590->type == 0x80) {
            if (--D_800F9590->timer == 0) {
                task_switch_to_sleeping();
            }
        } else if (D_800F9590->type == 0xA0) {
            task_switch_to_new(D_800F9590->a10, D_800F9590->a14, D_800F9590->a8, D_800F9590->a4);
        }
        D_800F9590++;
    } while (++D_800F9594 < 0x28);
}

void task_empty_stub(void) {
}
