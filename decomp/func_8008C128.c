/* cd_system_init - Prepares disc access at start-up: loads the index of the game's big data file, finds where that file is on the disc and starts the background job that serves file loads and music. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 minute; u8 second; u8 sector; u8 track; } CdlLOC;
typedef struct { CdlLOC pos; s32 size; char name[16]; } CdlFILE;
extern char D_80011734[];
extern char D_80011748[];
extern u8 D_8010477E;
extern u8 D_80104788;
extern s32 D_80104F98;
extern u16 D_80104F9C;
extern s32 D_80104FA0;
extern s32 D_80104FB0;
extern u8 D_80104FB8;
extern u8 D_80104FC0[];
extern u16 D_80104FCC;
extern u8 D_8010715C;
extern void cd_music_task(void);
extern void cd_mode_data(void);
extern void cd_search_file_retry(char *, CdlFILE *);
extern int cd_seek_wait(CdlFILE *);
extern int cd_read_sectors_wait(int, void *);
extern int bcd_to_int(int);
extern void task_start(void *, int);

void cd_system_init(void) {
    CdlFILE file;
    s32 m, s;

    D_80104F98 = 1;
    while (1) {
        D_80104FB8 = 1;
        cd_mode_data();
        cd_search_file_retry(D_80011734, &file);
        if (cd_seek_wait(&file) != 0) continue;
        if (cd_read_sectors_wait(((file.size + 0x7FF) & ~0x7FF) / 2048, D_80104FC0) == 0) break;
    }
    D_80104F9C = D_80104FCC;
    cd_search_file_retry(D_80011748, &file);
    m = bcd_to_int(file.pos.minute);
    s = bcd_to_int(file.pos.second);
    D_80104FB0 = (m * 60 + s) * 75 + bcd_to_int(file.pos.sector);
    task_start(cd_music_task, 0);
    D_80104F98 = 0;
    D_80104788 = 0;
    D_8010477E = 0;
    D_8010715C = 0;
    D_80104FA0 = 8;
}
