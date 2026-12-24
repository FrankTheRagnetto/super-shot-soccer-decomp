/* cd_get_status - Asks the CD drive for its status, retrying and resetting the drive until it answers. */
#include "m2c_macros.h"
typedef unsigned char u8;
int CdControl_v4(u8, u8 *, u8 *);
void func_8008CB40(int);
int func_800A4D58(int);
u8 func_8008D33C(void) {
    u8 res[8];
    int i;
    for (;;) {
        for (i = 0; i < 10; i++) {
            if (CdControl_v4(1, 0, res) == 1) {
                return res[0];
            }
            func_8008CB40(1);
        }
        while (func_800A4D58(1) != 1);
    }
}
