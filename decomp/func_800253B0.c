/* kickoff_setup - Prepares a kick-off: picks the kicker of the team starting, gives him control and sets the kick-off shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800EC58E;
extern u8 D_800F0EE5;
extern s32 D_800F78D8[];
extern u8 D_800F7C70;
void func_800270F0(s32, s32);
void func_80027284(void);
u8 func_80025488(s32);
u8 func_80025520(s32, u8);
void func_80073B94(u8, s32);
void func_80073BF4(u8, s32);
void func_80074068(s32, s32, u8);

void func_800253B0(void) {
    func_800270F0(0, 0x28);
    func_80027284();
    D_800F78D8[1] = 0;
    D_800F78D8[0] = 0;
    if (D_800F7C70 == 0) {
        D_800F0EE5 = D_800E974C = func_80025488(1);
        func_80073B94(D_800E974C, 1);
        func_80074068(1, 1, D_800E974C);
        D_800EC58E = func_80025520(1, D_800E974C);
    } else {
        D_800F0EE5 = D_800E974D = func_80025488(0xC);
        func_80073BF4(D_800E974D, 1);
        func_80074068(1, 1, D_800E974D);
        D_800EC58E = func_80025520(0xC, D_800E974D);
    }
}
