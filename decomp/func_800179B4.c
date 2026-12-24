/* opening_logo_screen - Shows an opening still-and-animation screen at start-up and waits until it ends or the player presses Start/Cross; with argument 1 it just draws it without waiting. (name and description are a best reading, not yet confirmed) */
typedef int s32; typedef unsigned short u16; typedef unsigned char u8;
extern u8 D_800F77AD;
extern u16 D_800F0FB0;
extern u8 D_80096AFC[];
void tim_load(s32);
void script_play_fresh_wait(void *, s32);
void script_start(void *, s32);
s32 script_is_running(void);
void script_stop(void);
void task_sleep(s32);
s32 opening_logo_screen(s32 arg0) {
    tim_load(0x18F);
    D_800F77AD = 1;
    if (arg0 == 1) {
        script_play_fresh_wait(D_80096AFC, 1);
        return 0;
    }
    script_start(D_80096AFC, 1);
    while (script_is_running() == 1) {
        if (D_800F0FB0 & 0x840) {
            script_stop();
            task_sleep(1);
            return 1;
        }
        task_sleep(1);
    }
    return 0;
}
