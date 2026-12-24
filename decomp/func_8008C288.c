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

void func_800143C0();
void func_8008C5D4(void);
void func_8008C660(void);
void func_8008CC54(void);
void func_8008CF20();
void func_8008D3B8();
int func_8008C8A8();
void func_80074890();
void func_800149AC();
void func_8008CE64();
void func_800A4E68();

void func_8008C288(void) {
    s32 old;
    u8 m;

    while (1) {
        if (D_80104788 != 0) {
            func_8008CC54();
            while (D_80104788 != 0) {
                if (D_80107190.b0 == 0) {
                    func_8008C8A8(D_80107190.h2, D_80107190.w4, D_80107190.w8);
                } else {
                    old = D_800E9654;
                    func_8008C8A8(D_80107190.h2, old, D_800E9650);
                    if (old != D_800E9654) {
                        func_800143C0(0x53, 0x13);
                    }
                    func_80074890(D_800E9654, 0, 0, 0, 0);
                }
                func_8008C5D4();
                func_800149AC(1);
            }
            continue;
        }
        if (D_8010477E != 0) {
            func_8008CF20(D_80104FA0);
            while (D_80107160.b2 != 0 && D_8010477E != 0) {
                func_8008C660();
            }
            D_8010477C = 0;
            while (D_80104788 == 0) {
                if (D_8010477E != 0) {
                    m = D_80107160.b2;
                    switch (m) {
                    case 0:
                        func_8008CF20(D_80104FA0);
                        func_8008CE64(D_80107160.b1, D_80107160.b0);
                        func_8008C660();
                        D_8010477C = 0;
                        D_8010715C = 1;
                        break;
                    case 1:
                    case 3:
                        while (D_8010715C == 1) {
                            func_800149AC(1);
                        }
                        if (D_8010715C == 2) {
                            if (D_8010477C >= 0xB) {
                                if (D_80104780 != 9) {
                                    D_80104780 = 9;
                                    func_8008D3B8(9, 0, 0);
                                }
                                func_8008C660();
                                D_8010715C = 3;
                            }
                        } else if (D_8010477E != 0) {
                            func_8008C660();
                        }
                        break;
                    case 2:
                        if (D_8010715C == 3) {
                            if (D_80104780 != 3) {
                                D_80104780 = 3;
                                func_8008D3B8(3, 0, 0);
                            }
                            D_8010715C = 2;
                            D_8010477C = 0;
                        }
                        func_8008C660();
                        break;
                    }
                }
                D_8010477C++;
                func_800149AC(1);
            }
            D_8010477E = 0;
            func_800A4E68(0);
        } else {
            func_800149AC(1);
        }
    }
}
