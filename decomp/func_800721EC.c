/* control_switch_on_knockdown - When the outfield player a team is moving gets knocked down, restarts that team's switching helper so control jumps to another player. */
#include "m2c_macros.h"
extern unsigned char D_800E974C;
extern unsigned char D_800E974D;
extern signed char D_800FB585;
void control_switch_task_team0(void);
void control_switch_task_team1(void);
void control_switch_on_knockdown(unsigned char arg0) {
    if (D_800FB585 == 1 && arg0 != 0 && arg0 != 0xB) {
        if (arg0 < 0xB) {
            if (D_800E974C == arg0) {
                control_switch_task_team0();
            }
        } else if (D_800E974D == arg0) {
            control_switch_task_team1();
        }
    }
}
