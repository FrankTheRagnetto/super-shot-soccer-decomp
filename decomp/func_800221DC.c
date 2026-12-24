/* restart_kickoff - Runs a kick-off: resets players and ball, sets up the kicker, fades the picture in, blows the whistle and waits for the kick-off pass before play goes on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_800ECDC8;
extern u16 D_800FB536;
extern u8 D_800FB530;
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800FBE5C;
extern u8 D_800F7C70;
extern u16 D_800FB58C;
extern u8 D_800F7CD6;
extern u8 D_800ECDF8;

void func_80026B18();
void func_8004ED80(void);
void func_8008EDBC(void);
void func_80024B1C(s32);
void func_8008BCCC(void);
void func_8002E6C8(s32);
void func_800253B0(void);
void func_8002E7C8(void);
void func_80072004(s32);
void func_80076C5C(void);
void func_80096710(s32);
void func_800149AC(s32);
void func_8002380C(s32);
void func_80088870(s32, u8);
void func_80027284(void);
u16 func_80023A10(s32, s32, s32);
void func_8007436C(void);
s32 func_80072174(void);

void func_800221DC(void) {
    u16 temp_v0;

    D_800ECDC8 = 0;
    D_800FB536 = 0;
    D_800FB530 = 0;
    D_800F0EE5 = 0x17;
    D_800F0F42 = 0x17;
    func_80026B18();
    func_8004ED80();
    func_8008EDBC();
    func_80024B1C(1);
    func_8008BCCC();
    func_8002E6C8(1);
    func_800253B0();
    func_8002E7C8();
    func_80072004(0);
    D_800FBE5C = 8;
    func_80076C5C();
    func_80096710(4);
    func_800149AC(1);
    func_8002380C(1);
    func_80088870(0, D_800F7C70);
    while (1) {
        func_80027284();
        temp_v0 = func_80023A10(5, 0x25, 0);
        if (temp_v0 != 0) {
            break;
        }
        func_800149AC(1);
    }
    do {
        D_800FB58C = temp_v0;
    } while (0);
    D_800FBE5C = 1;
    D_800F7CD6 = 1;
    do {
        D_800ECDF8 = 1;
    } while (0);
    func_8007436C();
    func_800149AC(1);
    func_80072174();
}
