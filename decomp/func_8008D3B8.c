/* cd_command_retry - Sends a command to the CD drive, retrying until the drive accepts it. */
typedef unsigned char u8; typedef int s32;
s32 CdControl_v4(u8, u8 *, u8 *); void wait_frames(s32); s32 CdReset(s32);
void cd_command_retry(u8 arg0, u8 *arg1, u8 *arg2) {
    s32 i;
    for (;;) {
        for (i = 0; i < 10; i++) {
            if (CdControl_v4(arg0, arg1, arg2) == 1) {
                return;
            }
            wait_frames(1);
        }
        while (CdReset(1) != 1);
    }
}
