/* task_start - Starts a routine as a background task in the given slot (43 places use it). */
#include "m2c_macros.h"
typedef unsigned short u16;
extern u16 D_800F9594;
void task_setup(int a, int b);
void task_yield_to_scheduler(void);
void task_start(int a, int b) {
    task_setup(a, b);
    if (b == D_800F9594) {
        task_yield_to_scheduler();
    }
}
