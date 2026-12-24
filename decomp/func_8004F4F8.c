/* obj_in_attacking_half - Tells whether an object (player or ball) is in the half of the pitch that the given team attacks, i.e. the opponents' half (0 = yes, -1 = no). */
#include "m2c_macros.h"
typedef unsigned char u8;
typedef struct { char pad[0x18]; int x; } O;
int player_attack_dir(u8);
/* own body matches 27/27; target span (39 words) also holds ball_trap_task, written below */
int obj_in_attacking_half(O *o, u8 side) {
    int r = -1;
    if (player_attack_dir(side) == 0) {
        if (o->x < 0) {
            r = 0;
        }
    } else {
        if (o->x > 0) {
            r = 0;
        }
    }
    return r;
}
