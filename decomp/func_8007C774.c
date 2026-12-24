/* ball_kick_ground_b - Kicks the ball low along the ground in a direction with one of 8 strengths from a second, flatter strength table (the game uses only the weakest). */
typedef int s32; typedef short s16; typedef unsigned short u16; typedef unsigned int u32;
typedef struct { char pad[0x1704]; s16 a; s16 b; char pad2[0x20]; s32 d; s32 pad3; s32 e; } G;
extern G D_800F7D28;
extern s16 D_800DCE18[];
extern s32 D_800DCDF8[];
extern s32 D_800DCDF4;
void D_80079DC8();
void sfx_play(s32);
void ball_kick_reset(void);
void ball_set_launch_angle(s32);
void ball_path_refresh(void);
void task_start(void (*)(), s32);
void ball_kick_ground_b(s16 arg0, u16 arg1) {
    G *g;
    sfx_play(9);
    arg1 >>= 1;
    ball_kick_reset();
    g = &D_800F7D28;
    g->a = arg0;
    if (arg1 >= 8) {
        arg1 = 7;
    }
    g->e = D_800DCDF8[arg1];
    g->d = D_800DCDF4;
    ball_set_launch_angle(D_800DCE18[arg1]);
    ball_path_refresh();
    task_start(D_80079DC8, 0x27);
}
