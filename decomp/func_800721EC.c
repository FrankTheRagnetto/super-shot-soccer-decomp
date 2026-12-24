#include "m2c_macros.h"
extern unsigned char D_800E974C;
extern unsigned char D_800E974D;
extern signed char D_800FB585;
void func_8007219C(void);
void func_800721C4(void);
void func_800721EC(unsigned char arg0) {
    if (D_800FB585 == 1 && arg0 != 0 && arg0 != 0xB) {
        if (arg0 < 0xB) {
            if (D_800E974C == arg0) {
                func_8007219C();
            }
        } else if (D_800E974D == arg0) {
            func_800721C4();
        }
    }
}
