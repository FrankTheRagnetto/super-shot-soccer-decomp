/* obj_predict_speed - Works out how fast a player will be going after a number of frames if he keeps accelerating or slowing as now. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
int obj_predict_speed(int *p, unsigned short n) {
    int i;
    int cur = p[0x30/4];
    int step = p[0x34/4];
    int lim = p[0x2C/4];
    int nx;
    for (i = 0; i < n; i++) {
        nx = cur + step;
        if (lim < nx) {
            if (step < nx - lim) {
                if (step > 0) nx -= step * 2;
            } else {
                nx = lim;
            }
        } else if (nx < 0) {
            break;
        }
        cur = nx;
    }
    return cur;
}
