/* player_run_anim_set_accel - Starts the normal running animation (0x30) and sets top speed and acceleration, leaving the current speed alone so he speeds up smoothly. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16;
typedef struct { char pad[0x2C]; int b; int pad2; int a; } O;
void player_anim_start_turned();
void player_run_anim_set_accel(O *o, u8 id, int unused, int a, int b, u16 c) {
    player_anim_start_turned(o, id, 0x30, 0x159, 0xE3, (u8)c);
    o->b = b;
    o->a = a;
}
