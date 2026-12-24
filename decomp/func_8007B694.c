/* ball_move_frame - Moves the ball for one frame, turns its spinning look by its speed and counts down the just-shot timer, then waits for the next frame. */
typedef int s32; typedef unsigned short u16;
typedef struct { char pad[0x1704]; u16 a; u16 pad2; u16 b; u16 c; char pad3[0x24]; s32 v; } G;
extern G D_800F7D28;
extern s32 D_8010C760;
void ball_step_with_goal(void);
void task_sleep(s32);
void ball_move_frame(void) {
    G *g;
    ball_step_with_goal();
    g = &D_800F7D28;
    g->c = g->a;
    g->b += g->v / 200;
    if (D_8010C760 > 0) {
        D_8010C760--;
    }
    task_sleep(1);
}
