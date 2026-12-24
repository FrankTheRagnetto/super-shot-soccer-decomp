/* shot_top_level_speed_bonus - At the very top shot level (7) adds a random extra to the shot speed; in practice it never fires, because the build-up counter cannot reach that level. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
int rand_byte(void);
int shot_top_level_speed_bonus(int base, int kind, int scale) {
    if (kind != 7) {
        return base;
    }
    return base + ((rand_byte() * scale) >> 8);
}
