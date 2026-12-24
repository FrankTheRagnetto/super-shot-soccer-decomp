/* cd_get_status - Asks the CD drive for its status, retrying and resetting the drive until it answers. */
#include "m2c_macros.h"
typedef unsigned char u8;
int CdControl_v4(u8, u8 *, u8 *);
void wait_frames(int);
int CdReset(int);
u8 cd_get_status(void) {
    u8 res[8];
    int i;
    for (;;) {
        for (i = 0; i < 10; i++) {
            if (CdControl_v4(1, 0, res) == 1) {
                return res[0];
            }
            wait_frames(1);
        }
        while (CdReset(1) != 1);
    }
}
