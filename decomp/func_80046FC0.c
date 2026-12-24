/* special_pass_receiver_wait - Job given to the team-mate chosen to receive the special pass of kinds 3, 8 and 18: he holds still in his job for up to 30 frames until the passer switches him to receiving the ball, then his normal behaviour takes over. */
#include "m2c_macros.h"
typedef struct { char pad0[3]; unsigned char f3; char pad4[0xB9]; unsigned char fBD; } Obj;
void func_800149AC(int);
void func_8002E960(int);
void func_80046FC0(Obj *p, unsigned char b) {
    int i;
    p->fBD = 0;
    for (i = 0; i < 30; i++) {
        if (p->f3 == 6 || p->f3 == 7) break;
        func_800149AC(1);
    }
    func_8002E960(b);
}
