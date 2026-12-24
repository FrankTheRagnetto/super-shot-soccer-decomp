/* pass_chain_receiver_wait - Job given to each team-mate who receives a pass in the automatic pass-chain special (kind 19): he turns to face the ball, stops standing, and waits up to 30 frames to be switched to receiving it before his normal behaviour takes over. */
#include "m2c_macros.h"
typedef struct { char pad0[3]; unsigned char f3; char pad4[2]; unsigned short f6; char pad8[0xB5]; unsigned char fBD; } Obj;
extern unsigned short D_800F9560[];
void player_stop_stand(Obj *, int);
void task_sleep(int);
void player_task_restart(int);
void pass_chain_receiver_wait(Obj *p, unsigned char b) {
    int i;
    p->f6 = D_800F9560[b];
    player_stop_stand(p, b);
    p->fBD = 0;
    for (i = 0; i < 30; i++) {
        if (p->f3 == 6 || p->f3 == 7) break;
        task_sleep(1);
    }
    player_task_restart(b);
}
