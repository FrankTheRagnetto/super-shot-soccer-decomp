/* script_task_body - The background job behind a 2D screen animation: plays the script to the end and then ends itself. */
#include "m2c_macros.h"
void func_80093FF4(void);
void func_80014AE0(void);
void func_80093FCC(void) {
    func_80093FF4();
    func_80014AE0();
}
