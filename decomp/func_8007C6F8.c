/* ball_kick_dir_fixed - Hits a loose ball first time into space with one fixed strength and a small lift, when the alternative pass style has no team-mate to go to. */
typedef short s16; typedef int s32;
typedef struct { char p0[0x1704]; s16 x1704; char p1[0x1728 - 0x1706]; s32 x1728; s32 x172C; s32 x1730; } S;
extern S D_800F7D28; extern s16 D_800DCDF0; extern s32 D_800DCDEC; extern s32 D_800DCDE8;
void D_80079DC8(void);
void sfx_play(s32); void ball_kick_reset(void); void ball_set_launch_angle(s16); void ball_path_refresh(void);
void task_start(void (*)(void), s32);
void ball_kick_dir_fixed(s16 arg0) {
    sfx_play(9);
    ball_kick_reset();
    D_800F7D28.x1704 = arg0;
    D_800F7D28.x1730 = D_800DCDEC;
    D_800F7D28.x1728 = D_800DCDE8;
    ball_set_launch_angle(D_800DCDF0);
    ball_path_refresh();
    task_start(D_80079DC8, 0x27);
}
