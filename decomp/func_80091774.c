/* options_row_change - On the Options screen, changes the value of the chosen row with left/right (difficulty, match length, day/night, weather, extra time, penalties, vibration, music volume, effects volume) and shows the new value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad00[0x12];
    u8 unk12;
    u8 unk13;
} S8010C538;
extern S8010C538 D_8010C538;
void text_draw_plain(s16, s16, s32);
void num_to_2digits(u8, s8 *);
s32 menu_cursor_leftright(u8, u16 *, u16, s32);
void music_volume_set_level(u32);
void sound_set_sfx_volume(s32);
void sfx_play(s32);
void options_label_difficulty(u16);
void options_label_match_length(u16);
void options_label_day_night(u16);
void options_label_weather(u16);
void options_label_extra_time(u16);
void options_label_penalties(u16);
void options_label_vibration(u16);

void options_row_change(u16 arg0, u16 *p, s32 arg2, s32 arg3) {
    s8 buf[4];
    s16 x;
    s32 f;

    switch (arg0) {
    case 1:
        if (menu_cursor_leftright(0, &p[1], 5, 1) == 1) {
            options_label_difficulty(p[1]);
        }
        break;
    case 2:
        if (menu_cursor_leftright(0, &p[2], 4, 1) == 1) {
            options_label_match_length(p[2]);
        }
        break;
    case 3:
        if (menu_cursor_leftright(0, &p[3], 2, 1) == 1) {
            options_label_day_night(p[3]);
        }
        break;
    case 4:
        if (menu_cursor_leftright(0, &p[4], 2, 1) == 1) {
            options_label_weather(p[4]);
        }
        break;
    case 5:
        if (menu_cursor_leftright(0, &p[5], 2, 1) == 1) {
            options_label_extra_time(p[5]);
        }
        break;
    case 6:
        if (menu_cursor_leftright(0, &p[6], 2, 1) == 1) {
            options_label_penalties(p[6]);
        }
        break;
    case 7:
        if (arg2 == 0) {
            if (menu_cursor_leftright(0, &p[7], 2, 1) == 1) {
                options_label_vibration(p[7]);
            }
        }
        break;
    case 8:
        if (menu_cursor_leftright(0, &p[8], 0x10, 1) == 1) {
            D_8010C538.unk12 = p[8];
            music_volume_set_level(D_8010C538.unk12);
        }
        break;
    case 9:
        if (menu_cursor_leftright(0, &p[9], 0x10, 0) == 1) {
            D_8010C538.unk13 = p[9];
            sound_set_sfx_volume(D_8010C538.unk13);
            sfx_play(5);
        }
        break;
    }
    if (arg3 >= 9) {
        buf[2] = 0;
        num_to_2digits(p[8], buf);
        x = 0x26;
        f = 0;
        if (p[8] < 10) {
            f = 1;
            x = 0x36;
        }
        text_draw_plain(x, 0x8C, (s32)buf | f);
        num_to_2digits(p[9], buf);
        x = 0x26;
        f = 0;
        if (p[9] < 10) {
            f = 1;
            x = 0x36;
        }
        text_draw_plain(x, 0xAC, (s32)buf | f);
    }
}
