/* ball_wait_while_touching - Waits a number of frames as long as this player is still the last to touch the ball; gives up (-1) if someone else touches it. */
typedef int s32; typedef unsigned short u16; typedef unsigned char u8;
extern u8 D_800F7C71;
void task_sleep(s32);
s32 ball_wait_while_touching(s32 arg0, s32 arg1, u8 arg2, u16 arg3) {
    s32 i;
    for (i = 0; i < arg3; i++) {
        if (arg2 != D_800F7C71) {
            return -1;
        }
        task_sleep(1);
    }
    return 0;
}
