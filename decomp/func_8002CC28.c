/* match_unfreeze - Ends a pause or replay: shows the newest recorded frame, puts every player and the ball back exactly as they were and lets the match run again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { s16 v; } Word;

extern u8 D_800ECDF8;
extern u8 D_800F7852;
extern u16 D_800FBE52;
extern u8 D_800FBE75;
extern u8 D_800FC1C4;

void replay_frame_show(Word);
void match_state_restore(void);
void goal_net_reset_wrap(void);
void task_resume(s32);
void match_resume_object_tasks(void);

void match_unfreeze(void) {
    Word w;
    w.v = D_800FBE52 << 8;
    replay_frame_show(w);
    match_state_restore();
    D_800F7852 = 0;
    goal_net_reset_wrap();
    task_resume(2);
    task_resume(3);
    task_resume(0xC);
    task_resume(0xD);
    task_resume(5);
    task_resume(0xE);
    task_resume(0xF);
    match_resume_object_tasks();
    task_resume(9);
    D_800FBE75 = 0;
    D_800ECDF8 = D_800FC1C4;
}

