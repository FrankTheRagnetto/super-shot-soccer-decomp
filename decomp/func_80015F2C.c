/* cup_group_screen - Runs the Cup group-table screen: the player's row blinks, left and right flip through the eight groups, and the menu offers play the match, save or quit; without the menu it just waits for Cross. */
typedef int s32; typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
extern u16 D_800F0E8E;
extern u8 D_800F9550;
extern u16 D_800F0FB0;
extern u8 D_800F0FA6;
extern char D_8009F6B4[];
extern char D_8009F6BC[];
extern char D_8009F6C4[];
void cursor_set_row(u16);
void cup_group_script_start(u16);
void standings_player_row_blink(s32, s32);
int menu_cursor_updown(u8, u16 *, u16, int);
s32 menu_cursor_leftright(u8, u16 *, u16, s32);
void music_request_play(u8, s8);
void sfx_play(s32);
void script_start(s32, unsigned int);
void sprite_all_fade_out(s32);
void script_channel_stop(s32);
void sprite_vec_set(s32, s32, void *);
void sprite_hide(s32);
void sprite_show(s32);
void task_sleep();
void cup_group_table_draw();
void memcard_save_competition();

typedef struct {
    s32 a;
    s32 b;
    u16 sel;
    u16 page;
} Params;

void cup_group_screen(s32 arg0) {
    Params st;
    u16 cnt;
    u16 k;
    u32 page;
    u32 id;

    while (1) {
        st.a = 0xFFF56000;
        page = D_800F0E8E;
        id = page;
        page >>= 2;
        st.page = page;
        k = id & 3;
        st.b = k * 0x18000 - 0x20000;
        if (arg0 == 1) {
            if (D_800F9550 == 0) {
                script_start((s32)D_8009F6B4, 1);
                goto start;
            retry:
                script_channel_stop(1);
                sprite_all_fade_out(8);
                task_sleep(10);
                memcard_save_competition(3);
                task_sleep(1);
                music_request_play(1, 1);
                task_sleep(3);
                continue;
            }
            script_start((s32)D_8009F6BC, 1);
        start:
            st.sel = 0;
            task_sleep(1);
            cnt = 0;
            cup_group_script_start(st.page);
            sprite_vec_set(0x42, 0, &st);
            while (1) {
                if (menu_cursor_updown(0, &st.sel, 3, 1) == 1) {
                    cursor_set_row(st.sel);
                }
                if (cnt >= 0x58) {
                    if (menu_cursor_leftright(0, &st.page, 8, 1) == 1) {
                        cup_group_script_start(st.page);
                        if (st.page == D_800F0E8E >> 2) {
                            sprite_show(0x42);
                        } else {
                            sprite_hide(0x42);
                        }
                    }
                } else {
                    standings_player_row_blink(k + 0x25, cnt);
                }
                cup_group_table_draw(st.page);
                if (cnt < 9) goto loop;
                if (!(D_800F0FB0 & 0x40)) goto loop;
                sfx_play(3);
                if (st.sel == 0) {
                    return;
                }
                if (st.sel == 1) {
                    goto retry;
                }
                D_800F0FA6 = 2;
                return;
            loop:
                if (cnt < 300) {
                    cnt++;
                }
                task_sleep(1);
            }
        } else {
            script_start((s32)D_8009F6C4, 1);
            task_sleep(1);
            cnt = 0;
            cup_group_script_start(st.page);
            sprite_vec_set(0x42, 0, &st);
            while (standings_player_row_blink(k + 0x25, cnt), cup_group_table_draw(st.page), cnt < 9 || !(D_800F0FB0 & 0x40)) {
                if (cnt < 300) {
                    cnt++;
                }
                task_sleep(1);
            }
            sfx_play(3);
            return;
        }
    }
}
