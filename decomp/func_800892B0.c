/* pause_quit_confirm - The 'quit the match?' question in the pause menu: No/Yes with the d-pad, Cross on Yes ends the match and goes back to the menus, Triangle or Cross on No returns to the pause menu. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

extern char D_80098B42[];
extern char D_80098B9C[];
extern char D_80098BA8[];
extern char D_80098BC0[];
extern char D_80098A12[];
extern u8 D_800FC1D8;
extern u16 D_800F0FB0[];
extern u8 D_800F0FA6;

void script_channel_start();
void task_sleep();
int menu_cursor_updown();
void sfx_play();

void pause_quit_confirm(void)
{
    u16 sel[4];
    u16 pad;

    script_channel_start(1, D_80098B42);
    task_sleep(1);
    script_channel_start(1, D_80098B9C);
    sel[0] = 0;
    while (1) {
        if (menu_cursor_updown(D_800FC1D8, sel, 2, 1) == 1) {
            switch (sel[0]) {
            case 0:
                script_channel_start(1, D_80098B9C);
                break;
            case 1:
                script_channel_start(1, D_80098BA8);
                break;
            }
            task_sleep(4);
        }
        pad = D_800F0FB0[D_800FC1D8];
        if (pad & 0x40) {
            sfx_play(3);
            if (sel[0] != 0) {
                D_800F0FA6 = sel[0];
                script_channel_start(2, D_80098BC0);
                script_channel_start(1, D_80098A12);
                task_sleep(0x63);
            }
        } else if (pad & 0x10) {
            sfx_play(4);
        } else {
            task_sleep(1);
            continue;
        }
        break;
    }
    script_channel_start(2, D_80098BC0);
    script_channel_start(1, D_80098A12);
    task_sleep(7);
}
