/* music_request_stop - Queues a request to stop (pause) the CD music, used when leaving screens, at the end of a match and when pausing. */
#include "m2c_macros.h"
typedef unsigned char u8;
typedef struct { u8 a, b, c; } E;
extern u8 D_8010477E;
extern E D_80107160[];
void task_sleep(int);
void music_request_stop(void) {
    while (D_8010477E >= 15) {
        task_sleep(1);
    }
    D_80107160[D_8010477E].c = 3;
    D_8010477E++;
}
