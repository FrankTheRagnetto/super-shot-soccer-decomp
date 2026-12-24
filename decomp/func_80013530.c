/* empty_stub_after_screen_mode - An empty routine that does nothing; a leftover sitting right after the screen-mode setup and never used by the game. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern s32 D_800F7C74;
extern u8 D_800F7C58;
extern s16 D_800ECE70;
extern s16 D_800F0E7A;
extern s16 D_800F0E7C;
extern s16 D_800E97DC;
extern u16 D_800F9594;

int func_80013664();
int GsInitGraph_v2();
int GsInitGraph2_v2();
int GsDefDispBuff_v2();
int func_80013300();
int DrawSync_v2();
int GsInit3D_v3();
int func_800965C0();
int func_800149AC();

void func_80013324(s32 arg0) {
    if ((arg0 == 2 || arg0 == 3) && D_800F7C74 == arg0) {
        return;
    }
    func_80013664();
    switch (arg0) {
    case 0:
        GsInitGraph_v2(0x180, 0xF0, 4, 1, 0);
        break;
    case 1:
        GsInitGraph_v2(0x280, 0x1E0, 5, 1, 0);
        break;
    case 2:
        GsInitGraph2_v2(0x180, 0xF0, 4, 1, 0);
        break;
    case 3:
        GsInitGraph2_v2(0x280, 0x1E0, 5, 1, 0);
        break;
    }
    D_800F7C74 = arg0 & 1;
    if (!(arg0 & 1)) {
        GsDefDispBuff_v2(0, 0, 0, 0xF0);
        D_800F7C58 = 2;
        D_800ECE70 = 2;
        D_800F0E7A = 5;
        D_800F0E7C = 0xF;
        D_800E97DC = 0x10;
    } else {
        GsDefDispBuff_v2(0, 0, 0, 0);
        D_800F7C58 = 0;
        D_800ECE70 = 1;
        D_800F0E7A = 0xA;
        D_800F0E7C = 0x1E;
        D_800E97DC = 0x1F;
    }
    func_80013300(0, 0, 0);
    func_80013664();
    DrawSync_v2(0);
    GsInit3D_v3();
    func_800965C0();
    if (arg0 >= 2 && D_800F9594 < 0x28) {
        func_800149AC(2);
    }
}

void func_80013530(void) {
}
