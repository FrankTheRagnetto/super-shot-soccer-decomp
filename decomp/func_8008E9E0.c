/* vab_transfer_wait - Waits up to one second for the sound samples to finish copying into the sound chip. */
#include "m2c_macros.h"
extern volatile unsigned int D_800ECE40;
int SsVabTransCompleted(int);
int vab_transfer_wait(void) {
    unsigned int limit = D_800ECE40 + 60;
    while (SsVabTransCompleted(0) != 1) {
        if (D_800ECE40 >= limit) {
            return -1;
        }
    }
    return 0;
}
