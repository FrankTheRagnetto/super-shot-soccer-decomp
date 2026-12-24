/* main_menu_run - Runs the main menu (Friendly, Cup, League, Knockout, Options) with its music until the player has chosen and set up a game mode. */
typedef unsigned char u8;
typedef unsigned short u16;

extern char D_8009C4F8[];
extern char D_8009C6CA[];
extern char D_8009C74A[];
extern char D_8009C7CA[];
extern char D_8009C84A[];
extern char D_8009C8CA[];
extern u16 D_800F0FB0[];
extern u8 D_800ECDF9;

void tim_load();
void script_start();
void task_sleep();
void music_request_play();
void script_channel_start();
int menu_cursor_updown();
void sfx_play();
int friendly_menu_run();
int cup_menu_new_or_continue();
int league_menu_new_or_continue();
int knockout_menu_new_or_continue();
void options_menu_run();
void script_stop();

void main_menu_run(void)
{
    u16 sel;
    int r;

    tim_load(0x191);
    script_start(D_8009C4F8, 1);
    task_sleep(1);
    music_request_play(1, 1);
    script_channel_start(1, D_8009C6CA);
    r = -1;
    sel = 0;
    do {
        if (menu_cursor_updown(0, &sel, 5, 1) == 1) {
            switch (sel) {
            case 0:
                script_channel_start(1, D_8009C6CA);
                break;
            case 1:
                script_channel_start(1, D_8009C74A);
                break;
            case 2:
                script_channel_start(1, D_8009C7CA);
                break;
            case 3:
                script_channel_start(1, D_8009C84A);
                break;
            case 4:
                script_channel_start(1, D_8009C8CA);
                break;
            }
            task_sleep(4);
        }
        if (D_800F0FB0[0] & 0x40) {
            sfx_play(3);
            switch (sel) {
            case 0:
                D_800ECDF9 = 0;
                r = friendly_menu_run();
                break;
            case 1:
                D_800ECDF9 = 1;
                r = cup_menu_new_or_continue();
                break;
            case 2:
                D_800ECDF9 = 2;
                r = league_menu_new_or_continue();
                break;
            case 3:
                D_800ECDF9 = 3;
                r = knockout_menu_new_or_continue();
                break;
            case 4:
                options_menu_run();
                break;
            }
        }
        task_sleep(1);
    } while (r == -1);
    script_stop();
}
