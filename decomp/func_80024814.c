/* restart_whistle_and_pause - Blows the referee's whistle at the start of a restart (goal kick, throw-in, corner or free kick) and holds the action for about half a second around a short screen effect before the ball is placed. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef int s32;
void sfx_play(s32);
int task_sleep();
int fade_out_black_wait();
void restart_whistle_and_pause(s32 arg0)
{
    s32 temp_s0;

    temp_s0 = arg0 & 0xFF;
    task_sleep(1);
    sfx_play(temp_s0);
    task_sleep(0xF);
    fade_out_black_wait(4);
    task_sleep(0xF);
}
