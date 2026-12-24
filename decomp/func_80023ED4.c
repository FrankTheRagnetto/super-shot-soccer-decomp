/* ball_restore_saved_pos - Puts the ball back still on the remembered spot with nobody owning it. */
#include "m2c_macros.h"
extern char D_800F0EE5;
extern char D_800F0F42;
extern int D_800F7D28[];
extern int D_800FB578[];
void ball_reset_start_task(void);
void ball_trail_reset(void);
void goal_net_reset(void);
void ball_restore_saved_pos(void) {
    ball_reset_start_task();
    D_800F7D28[0x1720/4] = 0;
    D_800F7D28[0x1730/4] = 0;
    D_800F7D28[0x1734/4] = 0;
    D_800F7D28[0x1718/4] = D_800FB578[0];
    D_800F7D28[0x171C/4] = D_800FB578[1];
    ball_trail_reset();
    D_800F0EE5 = 0x17;
    D_800F0F42 = 0x17;
    goal_net_reset();
}
