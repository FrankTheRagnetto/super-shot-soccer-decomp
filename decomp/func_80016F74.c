/* knockout_bracket_screen - Runs the bracket screen of the Knockout competition: shows who has gone through, left and right switch between the two halves, and the menu offers play the match, save or quit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_8009FEF8[];
extern u8 D_8009FF00[];
extern u8 D_800F9550;
extern u8 D_800F77AD;
extern u8 D_8009FBEC[];
extern u8 D_8009FC06[];
extern u8 D_8009FC28[];
extern u16 D_800F0FB0;
extern u8 D_800F9AE8;
extern u8 D_800F0FA6;
void tournament_load_bracket(); int script_start(); void task_sleep(); int bracket_player_in_lower_half(); int script_channel_start();
void bracket_find_player(); int bracket_markers_advance(); int menu_cursor_updown(); int cursor_set_row(); int menu_cursor_leftright();
void sprite_show(); int sfx_play(); int script_channel_stop(); int sprite_all_fade_out(); int memcard_save_competition();
void music_request_play(); void bracket_blink_player(); int tim_load(); int script_stop();

void knockout_bracket_screen(void) {
    u16 a;
    u16 b;
    u16 first;
    s32 i;
    s32 done;

    tim_load(0x192);
    D_800F77AD = 2;
    tournament_load_bracket();
    music_request_play(1, 1);
loop:
    if (D_800F9550 == 0) {
        script_start(D_8009FEF8, 1);
    } else {
        script_start(D_8009FF00, 1);
    }
    task_sleep(1);
    a = 0;
    first = bracket_player_in_lower_half();
    b = first;
    if (b == 1) {
        script_channel_start(1, D_8009FBEC);
    }
    task_sleep(8);
    done = 0;
    bracket_find_player();
    bracket_markers_advance(b);
    i = 0;
    while (1) {
        if (menu_cursor_updown(0, &a, 3, 1) == 1) {
            cursor_set_row(a);
        }
        if (i >= 0x10 && menu_cursor_leftright(0, &b, 2, 1) == 1) {
            sprite_show(D_800F9AE8);
            if (b == 0) {
                script_channel_start(1, D_8009FC06);
            } else {
                script_channel_start(1, D_8009FC28);
            }
            task_sleep(0x10);
            if (b != first && done == 0) {
                task_sleep(8);
                done = 1;
                bracket_markers_advance(b);
            }
        }
        if (D_800F0FB0 & 0x40) {
            sfx_play(3);
            if (a == 0) {
                goto end;
            }
            if (a == 1) {
                script_channel_stop(1);
                sprite_all_fade_out(8);
                task_sleep(0xA);
                memcard_save_competition(7);
                task_sleep(1);
                music_request_play(1, 1);
                goto loop;
            }
            D_800F0FA6 = 2;
            goto end;
        }
        bracket_blink_player();
        if (i < 0x3C) {
            i++;
        }
        task_sleep(1);
    }
end:
    script_stop();
}
