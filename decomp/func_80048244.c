typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800F0F42;
extern u8 D_800F7852;
extern u8 D_800F7D28[];
void func_800149AC(s32);
void func_80045ADC(u8);
void func_80014AE0(void);

void func_80048244(u16 *arg0, u8 arg1) {
    s32 i = 0x78;

    while (i > 0) {
        if (D_800F7852 == 0) {
            i--;
        }
        if (D_800F0F42 != arg1) {
            break;
        }
        func_800149AC(1);
    }
    *arg0 &= 0xFBFF;
    D_800F7D28[0x17D1] = 0x6A;
    func_80045ADC(arg1);
    func_80014AE0();
}
