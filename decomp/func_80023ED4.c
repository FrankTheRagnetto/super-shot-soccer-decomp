/* ball_restore_saved_pos - Puts the ball back still on the remembered spot with nobody owning it. */
#include "m2c_macros.h"
extern char D_800F0EE5;
extern char D_800F0F42;
extern int D_800F7D28[];
extern int D_800FB578[];
void func_8007C9B0(void);
void func_8002EB04(void);
void func_8007EF40(void);
void func_80023ED4(void) {
    func_8007C9B0();
    D_800F7D28[0x1720/4] = 0;
    D_800F7D28[0x1730/4] = 0;
    D_800F7D28[0x1734/4] = 0;
    D_800F7D28[0x1718/4] = D_800FB578[0];
    D_800F7D28[0x171C/4] = D_800FB578[1];
    func_8002EB04();
    D_800F0EE5 = 0x17;
    D_800F0F42 = 0x17;
    func_8007EF40();
}
