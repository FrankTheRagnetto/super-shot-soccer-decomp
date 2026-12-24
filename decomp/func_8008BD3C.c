/* goal_scene_side_pieces_show - Shows (1) or hides the two side pieces of the goal-scene 3D model, which also appear on the result screen and in some special shots. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef struct { unsigned int flags; int pad[4]; } V;
extern V D_80102DF8[2];
void goal_scene_side_pieces_show(int on) {
    V *p = D_80102DF8;
    int i;
    for (i = 0; i < 2; i++, p++) {
        if (on == 1) {
            p->flags &= 0x7FFFFFFF;
        } else {
            p->flags = 0x80000000;
        }
    }
}
