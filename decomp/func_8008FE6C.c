/* friendly_menu_run - Runs the friendly match menu, where the player chooses who controls the teams (player against computer, two players, or computer against computer), then goes to the team choice; Triangle goes back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern char D_8009C4F8[];
extern char D_8009C6CA[];
extern char D_8009CB56[];
extern char D_8009CC3A[];
extern char D_8009CC46[];
extern char D_8009CC52[];
extern char D_8009CFCE[];
extern u8 D_800E9664;
extern s8 D_800F0FA4[];
extern u16 D_800F0FB0[];
void rosters_init_both(void);
int menu_cursor_updown(u8, u16 *, u16, int);
void sfx_play(s32);
void script_start(s32, unsigned int);
void script_channel_start(u8, s32);
int task_sleep();
int team_select_both();

s32 friendly_menu_run(void) {
    u16 sel;
    s32 r;

    script_channel_start(0, (s32)D_8009CB56);
    task_sleep(1);
    script_channel_start(1, (s32)D_8009CC3A);
    task_sleep(1);
    sel = 0;
    while (1) {
        if (menu_cursor_updown(0, &sel, 3, 1) == 1) {
            if (D_800F0FA4[1] == 0 && sel == 1) {
                menu_cursor_updown(0, &sel, 3, 1);
            }
            switch (sel) {
            case 0:
                script_channel_start(1, (s32)D_8009CC3A);
                break;
            case 1:
                script_channel_start(1, (s32)D_8009CC46);
                break;
            case 2:
                script_channel_start(1, (s32)D_8009CC52);
                break;
            }
            task_sleep(4);
        }
        if (D_800F0FA4[1] == 0 && sel == 1) {
            sel = 0;
            script_channel_start(1, (s32)D_8009CC3A);
            task_sleep(1);
        }
        if (D_800F0FB0[0] & 0x40) {
            sfx_play(3);
            switch (sel) {
            case 0:
                D_800E9664 = 1;
                break;
            case 1:
                D_800E9664 = 3;
                break;
            case 2:
                D_800E9664 = 0;
                break;
            }
            r = team_select_both(D_800E9664);
            if (r == 0) {
                rosters_init_both();
                goto end;
            }
            script_channel_start(0, (s32)D_8009CFCE);
            task_sleep(1);
            switch (sel) {
            case 0:
                script_channel_start(1, (s32)D_8009CC3A);
                break;
            case 1:
                script_channel_start(1, (s32)D_8009CC46);
                break;
            case 2:
                script_channel_start(1, (s32)D_8009CC52);
                break;
            }
            task_sleep(1);
        }
        if (D_800F0FB0[0] & 0x10) {
            break;
        }
        task_sleep(1);
    }
    sfx_play(4);
    script_start((s32)D_8009C4F8, 1);
    task_sleep(1);
    script_channel_start(1, (s32)D_8009C6CA);
    task_sleep(1);
    r = -1;
end:
    return r;
}
