/* script_is_running - Tells whether the 2D screen animation (titles, menus, intro screens) is still playing, so a screen can wait for it to finish. */
#include "m2c_macros.h"
void task_is_active(int);
void script_is_running(void) {
    task_is_active(6);
}
