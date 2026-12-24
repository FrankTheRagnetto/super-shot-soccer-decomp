/* replay_pause_task - The background job that runs during a whole match recording the last two seconds of play, opening the pause menu when Start is pressed and showing the action replays after goals, fouls and offsides. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800FBE5C, D_800FBE54, D_801028D2, D_800FBE75;
extern u16 D_800FBE5A, D_800FBE50, D_800FBE52, D_800FBE58, D_800FC1DA, D_800F958C, D_800FB536;
extern s16 D_800FBE42;
extern s8 D_800FBE40, D_800FBE44, D_800FBE4D, D_800FBE4E, D_800FC1DC, D_800FC1DE;
void task_sleep();
void replay_record_frame(void);
int pause_requested(void);
void sound_pause_all(void);
void music_request_pause(void);
void match_freeze();
void pause_menu_run(void);
void match_unfreeze(void);
int pad_reset_all(void);
void music_request_resume(void);
void sound_resume_all(void);
void replay_goal_play(void);
void music_request_stop(void);
void replay_short_play(u8, s32);
void camera_script_start();
void controls_turn_set();

void replay_pause_task(void)
{
    u16 i;
    u8 st;

    D_800FBE5A = 0;
    D_800FBE4E = 0;
    D_800FBE75 = 0;
    D_800FBE44 = 1;
    D_800FC1DC = D_800FC1DE = 0;
    while (1) {
        switch (D_800FBE5C) {
        case 11:
            break;
        case 0:
            while (D_800FBE5C == 0) {
                task_sleep(1);
            }
            break;
        case 1:
            D_800FBE5A = 0;
            D_800FBE4E = 0;
        case 12:
            st = D_800FBE5C;
            while (st == D_800FBE5C) {
                replay_record_frame();
                if (pause_requested() == 1) {
                    D_800FC1DE = 1;
                    D_800FC1DC = 1;
                    D_800FBE54 = D_801028D2;
                    D_800FBE42 = D_800F958C;
                    sound_pause_all();
                    music_request_pause();
                    match_freeze(0);
                    if (D_800FBE5A == 0) {
                        D_800FBE52 = 0x77;
                    } else {
                        D_800FBE52 = D_800FBE5A - 1;
                    }
                    D_800FBE50 = D_800FBE52 << 8;
                    if (D_800FBE4E == 1) {
                        D_800FBE58 = D_800FBE5A;
                    } else {
                        D_800FBE58 = 0;
                    }
                    D_800FC1DA = 0x100;
                    pause_menu_run();
                    match_unfreeze();
                    pad_reset_all();
                    D_800FC1DE = 0;
                    D_800FC1DC = 0;
                    music_request_resume();
                    sound_resume_all();
                }
                task_sleep(1);
            }
            break;
        case 2:
            for (i = 0; i < 25; i++) {
                replay_record_frame();
                task_sleep(1);
            }
            while (D_800FBE5C == 2) {
                task_sleep(1);
            }
            break;
        case 3:
            D_800FC1DA = 0x80;
            D_800FBE4D = 1;
            replay_goal_play();
            while (D_800FBE5C == 3) {
                task_sleep(1);
            }
            music_request_stop();
            break;
        case 4:
            D_800FC1DA = 0x100;
            D_800FBE4D = 1;
            replay_short_play(D_800FBE40, 1);
            while (D_800FBE5C == 4) {
                task_sleep(1);
            }
            break;
        case 5:
            D_800FC1DA = 0x100;
            D_800FBE4D = 1;
            replay_short_play(D_800FBE40, 2);
            while (D_800FBE5C == 5) {
                task_sleep(1);
            }
            break;
        case 6:
            D_800FC1DA = 0x100;
            D_800FBE4D = 1;
            replay_short_play(D_800FBE40, 3);
            while (D_800FBE5C == 6) {
                task_sleep(1);
            }
            break;
        case 9:
            D_800FC1DA = 0x80;
            D_800FBE4D = 1;
            replay_short_play(D_800FBE40, 4);
            while (D_800FBE5C == 9) {
                task_sleep(1);
            }
            break;
        case 7:
            for (i = 0; i < 25; i++) {
                replay_record_frame();
                task_sleep(1);
            }
            if (D_800FBE5C == 7) {
                D_800FBE5C++;
            }
        case 8:
            if (D_800FBE4E == 0 && D_800FBE5A == 0) {
                D_800FBE44 = 0;
            }
            while (D_800FBE5C == 8) {
                if (pause_requested() == 1) {
                    D_800FC1DE = 1;
                    D_800FC1DC = 1;
                    D_800FBE54 = D_801028D2;
                    D_800FBE42 = D_800F958C;
                    sound_pause_all();
                    music_request_pause();
                    match_freeze(0);
                    if (D_800FBE5A == 0) {
                        D_800FBE52 = 0x77;
                    } else {
                        D_800FBE52 = D_800FBE5A - 1;
                    }
                    D_800FBE50 = D_800FBE52 << 8;
                    if (D_800FBE4E == 1) {
                        D_800FBE58 = D_800FBE5A;
                    } else {
                        D_800FBE58 = 0;
                    }
                    D_800FC1DA = 0x100;
                    pause_menu_run();
                    if (D_800FBE54 != D_801028D2 && (s8)D_800FBE54 < 0) {
                        camera_script_start(D_800FBE54 & 0x7F);
                        controls_turn_set(D_800FBE42);
                    }
                    match_unfreeze();
                    pad_reset_all();
                    D_800FC1DE = 0;
                    D_800FC1DC = 0;
                    if (D_800FB536 != 0) {
                        music_request_resume();
                    }
                    sound_resume_all();
                }
                task_sleep(1);
            }
            D_800FBE44 = 1;
            break;
        case 10:
            D_800FBE5A = 0;
            D_800FBE4E = 0;
            while (D_800FBE5C == 10) {
                replay_record_frame();
                task_sleep(1);
            }
            break;
        }
    }
}
