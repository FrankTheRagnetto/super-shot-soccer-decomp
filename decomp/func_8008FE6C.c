/* friendly_menu_run - Runs the friendly match menu, where the player chooses who controls the teams (player against computer, two players, or computer against computer), then goes to the team choice; Triangle goes back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern char D_8009C4F8[];
extern char D_8009C6CA[];
extern char D_8009CB56[];
extern char D_8009CC3A[];
extern char D_8009CC46[];
extern char D_8009CC52[];
extern char D_8009CFCE[];
extern u8 D_800E9664;
extern s8 D_800F0FA4[];
extern u16 D_800F0FB0[];
void func_80019244(void);
int func_8008A2F4(u8, u16 *, u16, int);
void func_8008DFF0(s32);
void func_80093F7C(s32, unsigned int);
void func_80094164(u8, s32);
int func_800149AC();
int func_80090414();

s32 func_8008FE6C(void) {
    u16 sel;
    s32 r;

    func_80094164(0, (s32)D_8009CB56);
    func_800149AC(1);
    func_80094164(1, (s32)D_8009CC3A);
    func_800149AC(1);
    sel = 0;
    while (1) {
        if (func_8008A2F4(0, &sel, 3, 1) == 1) {
            if (D_800F0FA4[1] == 0 && sel == 1) {
                func_8008A2F4(0, &sel, 3, 1);
            }
            switch (sel) {
            case 0:
                func_80094164(1, (s32)D_8009CC3A);
                break;
            case 1:
                func_80094164(1, (s32)D_8009CC46);
                break;
            case 2:
                func_80094164(1, (s32)D_8009CC52);
                break;
            }
            func_800149AC(4);
        }
        if (D_800F0FA4[1] == 0 && sel == 1) {
            sel = 0;
            func_80094164(1, (s32)D_8009CC3A);
            func_800149AC(1);
        }
        if (D_800F0FB0[0] & 0x40) {
            func_8008DFF0(3);
            switch (sel) {
            case 0:
                D_800E9664 = 1;
                break;
            case 1:
                D_800E9664 = 3;
                break;
            case 2:
                D_800E9664 = 0;
                break;
            }
            r = func_80090414(D_800E9664);
            if (r == 0) {
                func_80019244();
                goto end;
            }
            func_80094164(0, (s32)D_8009CFCE);
            func_800149AC(1);
            switch (sel) {
            case 0:
                func_80094164(1, (s32)D_8009CC3A);
                break;
            case 1:
                func_80094164(1, (s32)D_8009CC46);
                break;
            case 2:
                func_80094164(1, (s32)D_8009CC52);
                break;
            }
            func_800149AC(1);
        }
        if (D_800F0FB0[0] & 0x10) {
            break;
        }
        func_800149AC(1);
    }
    func_8008DFF0(4);
    func_80093F7C((s32)D_8009C4F8, 1);
    func_800149AC(1);
    func_80094164(1, (s32)D_8009C6CA);
    func_800149AC(1);
    r = -1;
end:
    return r;
}
