/* memcard_save_competition - Runs the memory-card screen to save the cup, league or knockout in progress, then rebuilds the competition screen so the player can carry on. */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern u8 D_800F77AD;
void screen_mode_set(s32);
s32 memcard_overlay_run(s16);
void tim_load(s32);
int frame_buffers_reset();
void memcard_save_competition(s16 arg0)
{
    D_800F77AD = 0;
    memcard_overlay_run(arg0);
    frame_buffers_reset();
    screen_mode_set(5);
    tim_load(0x192);
    D_800F77AD = 2;
}
