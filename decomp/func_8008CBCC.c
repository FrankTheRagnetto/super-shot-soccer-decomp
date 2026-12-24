/* cd_seek_wait - Tells the CD drive where to read and waits up to about 100 frames for it, resetting the drive if it hangs. */
typedef unsigned char u8; typedef int s32;
extern u8 D_80104FA8[];
void cd_command_retry(s32, u8 *, u8 *); s32 CdSync(s32, u8 *); s32 CdReset(s32); void wait_frames(s32);
s32 cd_seek_wait(u8 *arg0) {
    s32 i;
    cd_command_retry(2, arg0, D_80104FA8);
    i = 0;
    while (CdSync(1, D_80104FA8) == 0) {
        if (i++ >= 100) {
            while (CdReset(1) != 1);
            return -1;
        }
        wait_frames(1);
    }
    return 0;
}
