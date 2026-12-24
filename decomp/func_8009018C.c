/* options_menu_run - Runs the Options screen and, if the player confirms, makes the new settings live and saves them to the memory card. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 a[7]; u8 b[7]; } S;
extern S D_8010C538; extern u8 D_800F77AD; extern char D_8009C4F8[], D_8009C8CA[];
s32 options_screen_run(s32); void memcard_overlay_run(s32); void tim_load(s32); void music_request_play(u8, s8);
void script_start(char *, s32); void task_sleep(s32); void script_channel_start(s32, char *);
void options_menu_run(void) {
    if (options_screen_run(0) == 1) {
        D_8010C538.a[0] = D_8010C538.b[0];
        D_8010C538.a[1] = D_8010C538.b[1];
        D_8010C538.a[2] = D_8010C538.b[2];
        D_8010C538.a[3] = D_8010C538.b[3];
        D_8010C538.a[4] = D_8010C538.b[4];
        D_8010C538.a[5] = D_8010C538.b[5];
        D_8010C538.a[6] = D_8010C538.b[6];
        memcard_overlay_run(1);
        tim_load(0x191);
        music_request_play(1, 1);
    }
    D_800F77AD = 2;
    script_start(D_8009C4F8, 1);
    task_sleep(1);
    script_channel_start(1, D_8009C8CA);
    task_sleep(1);
}
