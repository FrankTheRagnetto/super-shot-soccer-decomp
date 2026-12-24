/* fx_model_piece_init_b - Prepares a 3D-model piece of special-shot effect kind 29: sets its start frame and picks the model slot of the team that fired (0x10 home, 0x11 away). */
#include "m2c_macros.h"
typedef unsigned char u8; typedef short s16;
typedef struct { char pad[0x1C]; s16 v; u8 code; } P;
void fx_model_piece_init_b(P *p, s16 v, int unused, u8 mode) {
    p->v = v;
    if (mode == 1) {
        p->code = 0x10;
    } else {
        p->code = 0x11;
    }
}
