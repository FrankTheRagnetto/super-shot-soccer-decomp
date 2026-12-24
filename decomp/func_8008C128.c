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
extern void func_8008C288(void);
extern void func_8008CC54(void);
extern void func_8008CA54(char *, CdlFILE *);
extern int func_8008CBCC(CdlFILE *);
extern int func_8008CCAC(int, void *);
extern int func_800759E8(int);
extern void func_80014550(void *, int);

void func_8008C128(void) {
    CdlFILE file;
    s32 m, s;

    D_80104F98 = 1;
    while (1) {
        D_80104FB8 = 1;
        func_8008CC54();
        func_8008CA54(D_80011734, &file);
        if (func_8008CBCC(&file) != 0) continue;
        if (func_8008CCAC(((file.size + 0x7FF) & ~0x7FF) / 2048, D_80104FC0) == 0) break;
    }
    D_80104F9C = D_80104FCC;
    func_8008CA54(D_80011748, &file);
    m = func_800759E8(file.pos.minute);
    s = func_800759E8(file.pos.second);
    D_80104FB0 = (m * 60 + s) * 75 + func_800759E8(file.pos.sector);
    func_80014550(func_8008C288, 0);
    D_80104F98 = 0;
    D_80104788 = 0;
    D_8010477E = 0;
    D_8010715C = 0;
    D_80104FA0 = 8;
}
