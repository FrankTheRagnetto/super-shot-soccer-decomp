/* match_kill_object_tasks - Stops the jobs of the 24 match objects except number 22. */
#include "m2c_macros.h"
typedef unsigned short u16;
void task_kill(int);
void match_kill_object_tasks(void) {
    u16 i; for (i = 0; i < 24; i++) { if (i == 22) continue; task_kill(i + 16); }
}
