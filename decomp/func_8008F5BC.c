/* cup_menu_new_or_continue - Menu of the Cup (32 teams, groups then knockout): choose New to pick a team and start, or Continue to load the saved cup from the memory card; Back returns. */
typedef unsigned char u8;
typedef unsigned short u16;

extern char D_8009C954[];
extern char D_8009CC3A[];
extern char D_8009CC46[];
extern char D_8009C4F8[];
extern char D_8009C74A[];
extern u16 D_800F0FB0[];
extern u8 D_800E9664;

void script_channel_start();
void task_sleep();
int menu_cursor_updown();
void sfx_play();
int tournament_new_start();
int tournament_continue_load();
void script_start();

int cup_menu_new_or_continue(void)
{
    u16 sel;
    int r;

    script_channel_start(0, D_8009C954);
    task_sleep(1);
    script_channel_start(1, D_8009CC3A);
    sel = 0;
    while (1) {
        if (menu_cursor_updown(0, &sel, 2, 1) == 1) {
            if (sel == 0) {
                script_channel_start(1, D_8009CC3A);
            } else {
                script_channel_start(1, D_8009CC46);
            }
            task_sleep(4);
        }
        if (D_800F0FB0[0] & 0x40) {
            sfx_play(3);
            D_800E9664 = 1;
            if (sel == 0) {
                r = tournament_new_start(1);
            } else {
                r = tournament_continue_load(1);
            }
            if (r == 0) {
                return 0;
            }
            script_channel_start(0, D_8009C954);
            task_sleep(1);
            if (sel == 0) {
                script_channel_start(1, D_8009CC3A);
            } else {
                script_channel_start(1, D_8009CC46);
            }
        }
        if (D_800F0FB0[0] & 0x10) {
            break;
        }
        task_sleep(1);
    }
    sfx_play(4);
    script_start(D_8009C4F8, 1);
    task_sleep(1);
    script_channel_start(1, D_8009C74A);
    return -1;
}
