/* replay_wait_or_skip - During the goal replay waits a number of frames, but stops at once if the player presses Start or Cross to skip. */
typedef int s32; typedef unsigned short u16;
s32 skip_button_pressed(s32);
void task_sleep(s32);
s32 replay_wait_or_skip(u16 arg0) {
    while (arg0--) {
        if (skip_button_pressed(0) == 1) {
            return -1;
        }
        task_sleep(1);
    }
    return 0;
}
