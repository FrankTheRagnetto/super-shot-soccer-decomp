/* match_session_run - Runs one whole match from start to finish: shows the cup, league or knockout screen first, loads everything, starts the game, waits until it ends or the player quits, then cleans up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u16 D_800DF5E8[];
extern u8 D_800E9664;
extern u8 D_800EC570;
extern u8 D_800ECDF9;
extern u8 D_800F0E96;
extern u8 D_800F77AD;
extern s8 D_800F7C18;
extern s32 D_800F7C34;
extern u8 D_800F9550;
extern s8 D_800F0FA6;
extern u8 D_800F0FA7;
extern u8 D_800D0808[][2];
extern u8 D_800F955C;
extern u8 D_800F955D;
extern s32 D_800ECE40;
extern s8 D_801034E9;
extern s32 D_8002090C;

void func_80013300();
void func_80013324();
void func_80014550();
int func_800147C0();
void func_80014C94(void);
void func_800151FC(void);
void func_80015248(void);
void func_800159D0(void);
void func_80015C94();
void func_800171E4(void);
void func_8001A34C(void);
void func_8002B6C4(void);
void func_8002E6C8();
void func_80076CD8();
void func_8008944C();
void func_8008A988(void);
void func_8008D95C(void);
void func_8008EAA8(void);
void func_8008ED60(void);
void func_80091D5C();
void func_800941A0(void);
void func_80096638();
void func_80096710();
void func_80096760();
void func_80096858(void);
void func_8009688C(void);
void func_80013700();
void func_80091238();
void func_80016C94();
void func_80016F74();
void func_800149AC();
void func_80013864();
void func_8001B4A4();
void func_80096930();

void func_80015680(s32 arg0) {
    func_80013700();
    func_8009688C();
    D_800F0FA6 = 0;
    if (arg0 == 1) {
        func_80091238(1);
    }
    switch (D_800ECDF9) {
    case 1:
        func_80015C94(1, D_800F9550);
        break;
    case 2:
        func_80016C94(1);
        break;
    case 3:
        func_80016F74(1);
        break;
    }
    func_800149AC(2);
    if (D_800F0FA6 > 0) {
        return;
    }
    func_800941A0();
    func_80091D5C(0);
    func_80096760(1);
    func_80013324(2);
    D_800F77AD = 0;
    func_80014C94();
    func_80013864();
    D_800F955C = D_800D0808[D_800E9664][0];
    D_800F955D = D_800D0808[D_800E9664][1];
    func_8002E6C8(0);
    D_800ECE40 = 0;
    D_800F7C34 = 0;
    func_8008EAA8();
    D_800EC570 = 0;
    D_801034E9 = 1;
    func_80014550((u8 *)func_80014C94 + 0x20, 3);
    while (D_800EC570 == 0) {
        func_800149AC(1);
    }
    D_800F7C18 = 0;
    D_800F0E96 = 0;
    D_800F0FA7 = 0;
    func_800171E4();
    func_80013300(0, 0, 0);
    func_80096858();
    func_80096710(8);
    D_800F77AD = 2;
    func_8001A34C();
    D_800DF5E8[0] = 9;
    D_800DF5E8[1] = 9;
    func_8008944C(0);
    while (D_800EC570 < 7) {
        func_800149AC(1);
    }
    func_8002B6C4();
    func_80096858();
    func_80096710(0x1E);
    func_80076CD8(0x49);
    func_800151FC();
    func_80015248();
    D_800F77AD = 5;
    func_80096638(7);
    while (D_800EC570 < 9 || D_801034E9 == 1) {
        func_800149AC(1);
    }
    func_80096638(0);
    func_8002E6C8(1);
    func_8008ED60();
    func_8008A988();
    func_8001B4A4();
    func_80014550(&D_8002090C, 2);
    D_800F77AD = 4;
    while (D_800F0FA6 == 0 && func_800147C0(2) == 1) {
        func_800149AC(1);
    }
    func_80096930(8);
    func_800159D0();
    func_800941A0();
    D_800F77AD = 0;
    func_8008D95C();
    func_800149AC(2);
}
