/* tournament_continue_load - Continues a saved competition by loading it from the memory card (one save type per competition). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800F77AD;
extern u8 D_8009CB48[];
void func_80094164(s32, u8 *);
void func_800149AC(s32);
void func_80013664(void);
s32 func_80017AE8(s32);
void func_800192BC(void);
void func_8008CFA8(s32, s32);

s32 func_8008FD9C(s32 arg0) {
    s32 ret;

    D_800F77AD = 0;
    func_80094164(2, D_8009CB48);
    func_800149AC(1);
    func_80013664();
    switch (arg0) {
    case 1:
        ret = func_80017AE8(2);
        break;
    case 2:
        ret = func_80017AE8(4);
        break;
    case 3:
        ret = func_80017AE8(6);
        break;
    }
    if (ret == 0) {
        func_800192BC();
    } else {
        func_800149AC(1);
        func_8008CFA8(1, 1);
        func_800149AC(4);
    }
    return ret;
}
