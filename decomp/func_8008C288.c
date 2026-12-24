/* cd_music_task - The background job that owns the CD drive: it loads the files waiting in its queue first, and otherwise carries out music requests (play, pause, resume, stop). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s8 b0; u8 b1; u8 b2; } S7160;
typedef struct { s8 b0; u8 pad; u16 h2; s32 w4; s32 w8; } S7190;

extern s32 D_800E9650;
extern s32 D_800E9654;
extern u16 D_8010477C;
extern u8 D_8010477E;
extern s32 D_80104780;
extern u8 D_80104788;
extern s32 D_80104FA0;
extern u8 D_8010715C;
extern S7160 D_80107160;
extern S7190 D_80107190;

void fatal_error();
void cd_load_queue_pop(void);
void music_queue_pop(void);
void cd_mode_data(void);
void cd_mode_audio();
void cd_command_retry();
int archive_read_entry_to();
void tim_upload_offset();
void task_sleep();
void cd_music_track_play();
void CdReadyCallback();

void cd_music_task(void) {
    s32 old;
    u8 m;

    while (1) {
        if (D_80104788 != 0) {
            cd_mode_data();
            while (D_80104788 != 0) {
                if (D_80107190.b0 == 0) {
                    archive_read_entry_to(D_80107190.h2, D_80107190.w4, D_80107190.w8);
                } else {
                    old = D_800E9654;
                    archive_read_entry_to(D_80107190.h2, old, D_800E9650);
                    if (old != D_800E9654) {
                        fatal_error(0x53, 0x13);
                    }
                    tim_upload_offset(D_800E9654, 0, 0, 0, 0);
                }
                cd_load_queue_pop();
                task_sleep(1);
            }
            continue;
        }
        if (D_8010477E != 0) {
            cd_mode_audio(D_80104FA0);
            while (D_80107160.b2 != 0 && D_8010477E != 0) {
                music_queue_pop();
            }
            D_8010477C = 0;
            while (D_80104788 == 0) {
                if (D_8010477E != 0) {
                    m = D_80107160.b2;
                    switch (m) {
                    case 0:
                        cd_mode_audio(D_80104FA0);
                        cd_music_track_play(D_80107160.b1, D_80107160.b0);
                        music_queue_pop();
                        D_8010477C = 0;
                        D_8010715C = 1;
                        break;
                    case 1:
                    case 3:
                        while (D_8010715C == 1) {
                            task_sleep(1);
                        }
                        if (D_8010715C == 2) {
                            if (D_8010477C >= 0xB) {
                                if (D_80104780 != 9) {
                                    D_80104780 = 9;
                                    cd_command_retry(9, 0, 0);
                                }
                                music_queue_pop();
                                D_8010715C = 3;
                            }
                        } else if (D_8010477E != 0) {
                            music_queue_pop();
                        }
                        break;
                    case 2:
                        if (D_8010715C == 3) {
                            if (D_80104780 != 3) {
                                D_80104780 = 3;
                                cd_command_retry(3, 0, 0);
                            }
                            D_8010715C = 2;
                            D_8010477C = 0;
                        }
                        music_queue_pop();
                        break;
                    }
                }
                D_8010477C++;
                task_sleep(1);
            }
            D_8010477E = 0;
            CdReadyCallback(0);
        } else {
            task_sleep(1);
        }
    }
}
