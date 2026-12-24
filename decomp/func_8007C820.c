/* ball_deflect_half_speed - Makes the ball glance off a player in a new direction at half its speed and flat, for deflections where the ball just brushes him. */
typedef int s32; typedef short s16;
typedef struct { char pad[0x1704]; s16 a; char pad2[0x22]; s32 b; s32 pad3; s32 c; } G;
extern G D_800F7D28;
void D_80079C8C();
void sfx_play(s32);
void ball_kick_reset(void);
s32 fixed_mul(s32, s32);
void ball_set_launch_angle(s32);
void ball_path_refresh(void);
void task_start(void (*)(), s32);
void ball_deflect_half_speed(s16 arg0) {
    G *g;
    sfx_play(9);
    ball_kick_reset();
    g = &D_800F7D28;
    g->a = arg0;
    g->b = 0x2000;
    g->c = fixed_mul(g->c, 0x800);
    ball_set_launch_angle(0);
    ball_path_refresh();
    task_start(D_80079C8C, 0x27);
}
