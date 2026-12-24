/* sound_bank_load - Loads a sound bank (header and samples, two archive files) into the sound chip, retrying until it works. */
typedef int s32; typedef unsigned short u16;

void archive_read_entry(s32, s32, s32);
void task_sleep(s32);
s32 archive_load_temp(s32);
s32 SsVabOpenHead(s32, s32);
s32 SsVabTransBody(s32, s32);
s32 vab_transfer_wait(void);
void sound_system_init(void);

s32 sound_bank_load(u16 arg0, u16 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 r;
    s32 h;

    for (;;) {
        archive_read_entry(arg0, arg2, arg3);
        task_sleep(1);
        i = 0;
        while ((r = SsVabOpenHead(arg2, -1)) < 0) {
            if (i++ > 100) {
                sound_system_init();
                i = 0;
            }
        }
        task_sleep(1);
        h = archive_load_temp(arg1);
        i = 0;
        while (r != SsVabTransBody(h, r)) {
            if (i++ > 100) {
                goto fail;
            }
        }
        if (vab_transfer_wait() != -1) {
            return r;
        }
fail:
        sound_system_init();
    }
}
