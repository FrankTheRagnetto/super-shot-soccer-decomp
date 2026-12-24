/* ball_kick_long_plain - Kicks the ball (a pass/clearance, not a shot) with one of 8 strengths from the charge bar, long and high, with no curve. (name and description are a best reading, not yet confirmed) */
typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { char p0[0x1704]; s16 x1704; char p1[0x1728 - 0x1706]; s32 x1728; s32 x172C; s32 x1730; } S;
extern S D_800F7D28; extern s16 D_800DCCB4[]; extern s32 D_800DCC74[]; extern s32 D_800DCD5C;
void D_80079C8C(void);
void sfx_play(s32); void ball_kick_reset(void); void ball_set_launch_angle(s16); void ball_path_refresh(void);
void task_start(void (*)(void), s32);
void ball_kick_long_plain(s32 arg0, s32 arg1, u16 arg2) {
    u16 i = arg2; s16 a = arg1; sfx_play(10); i >>= 1;
    ball_kick_reset();
    D_800F7D28.x1704 = a;
    if (i >= 8) {
        i = 7;
    }
    D_800F7D28.x1728 = D_800DCD5C;
    D_800F7D28.x1730 = D_800DCC74[i];
    ball_set_launch_angle(D_800DCCB4[i]);
    ball_path_refresh();
    task_start(D_80079C8C, 0x27);
}
