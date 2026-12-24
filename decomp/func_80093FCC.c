/* script_task_body - The background job behind a 2D screen animation: plays the script to the end and then ends itself. */
#include "m2c_macros.h"
void script_play_fresh_wait(void);
void task_exit(void);
void script_task_body(void) {
    script_play_fresh_wait();
    task_exit();
}
