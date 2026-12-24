/* options_screen_run - Shows the Options screen and lets the player change its rows (difficulty, match length, day or night, weather, extra time, penalties, vibration and more), then stores the values and says whether anything changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800ECDF9;
extern u8 D_800F77AD;
extern u16 D_800F0FB0[2];
extern u8 D_8010C538[];
extern u8 D_800A0642[], D_800A0680[], D_800A06C0[];
extern u8 D_800A0874[], D_800A088C[], D_800A0898[], D_800A08A4[], D_800A08B0[], D_800A08BC[], D_800A08C8[],
    D_800A08D4[], D_800A08E6[], D_800A08F8[];
s32 pad_vibration_available(void);
void task_sleep(int);
int menu_cursor_updown(u8, u16 *, u16, int);
void music_request_stop(void);
void sfx_play(s32);
void options_row_change(u16, u16 *, s32, s32);
void options_label_difficulty(u16);
void options_label_match_length(u16);
void options_label_day_night(u16);
void options_label_weather(u16);
void options_label_extra_time(u16);
void options_label_penalties(u16);
void options_label_vibration(u16);
void script_start(void *, int);
void script_channel_start(int, void *);
void sprite_all_fade_out(s32);
void script_channel_stop(s32);

s32 options_screen_run(s32 arg0) {
    u16 v[10];
    u16 old[10];
    u16 sel;
    s32 i;
    s32 pad;
    s32 run;
    s32 mask;
    s32 now;

    sel = 0;
    v[1] = D_8010C538[0];
    v[2] = D_8010C538[1];
    v[3] = D_8010C538[2];
    v[4] = D_8010C538[3];
    v[5] = D_8010C538[4];
    v[6] = D_8010C538[5];
    v[7] = D_8010C538[6];
    v[8] = D_8010C538[0x12];
    v[9] = D_8010C538[0x13];
    pad = pad_vibration_available();
    if (pad == -1) {
        v[7] = 1;
    }
    for (i = 0; i < 10; i++) {
        old[i] = v[i];
    }
    if (arg0 == 0) {
        script_start(D_800A06C0, 1);
        mask = 0x50;
    } else {
        if (D_800ECDF9 == 0) {
            script_start(D_800A0680, 1);
        } else {
            script_start(D_800A0642, 1);
        }
        mask = 0x40;
    }
    task_sleep(1);
    D_800F77AD = 2;
    script_channel_start(1, D_800A0874);
    options_label_difficulty(v[1]);
    options_label_match_length(v[2]);
    if (arg0 == 0 || D_800ECDF9 == 0) {
        options_label_day_night(v[3]);
        options_label_weather(v[4]);
        options_label_extra_time(v[5]);
        options_label_penalties(v[6]);
    }
    options_label_vibration(v[7]);
    run = 1;
    while (run) {
        if (menu_cursor_updown(0, &sel, 10, 1) == 1) {
            if (arg0 != 0 && D_800ECDF9 != 0) {
                while (sel >= 3 && sel <= 6) {
                    menu_cursor_updown(0, &sel, 10, 0);
                }
            }
            switch (sel) {
            case 0:
                script_channel_start(1, D_800A0874);
                break;
            case 1:
                script_channel_start(1, D_800A088C);
                break;
            case 2:
                script_channel_start(1, D_800A0898);
                break;
            case 3:
                script_channel_start(1, D_800A08A4);
                break;
            case 4:
                script_channel_start(1, D_800A08B0);
                break;
            case 5:
                script_channel_start(1, D_800A08BC);
                break;
            case 6:
                script_channel_start(1, D_800A08C8);
                break;
            case 7:
                script_channel_start(1, D_800A08D4);
                break;
            case 8:
                script_channel_start(1, D_800A08E6);
                break;
            case 9:
                script_channel_start(1, D_800A08F8);
                break;
            }
            for (i = 0; i < 4; i++) {
                options_row_change(sel, v, pad, 10);
                task_sleep(1);
            }
        }
        now = pad_vibration_available();
        if (pad != now) {
            if (pad == 0 && now == -1) {
                v[7] = 1;
                options_label_vibration(1);
            }
            pad = now;
        }
        options_row_change(sel, v, pad, 10);
        if (sel == 0 && (D_800F0FB0[0] & mask)) {
            sfx_play(3);
            run = 0;
        }
        if (D_800F0FB0[0] & 0x10) {
            if (sel != 0) {
                sfx_play(5);
                script_channel_start(1, D_800A0874);
                sel = 0;
            } else if (arg0 == 0) {
                sfx_play(3);
                run = 0;
            }
        }
        task_sleep(1);
    }
    script_channel_stop(1);
    sprite_all_fade_out(8);
    task_sleep(10);
    D_8010C538[7] = v[1];
    D_8010C538[8] = v[2];
    D_8010C538[9] = v[3];
    D_8010C538[0xA] = v[4];
    D_8010C538[0xB] = v[5];
    D_8010C538[0xC] = v[6];
    D_8010C538[0xD] = v[7];
    D_8010C538[0x12] = v[8];
    D_8010C538[0x13] = v[9];
    for (i = 0; i < 10; i++) {
        if (old[i] != v[i]) {
            run = 1;
        }
    }
    if (run == 1) {
        music_request_stop();
    }
    return run;
}
