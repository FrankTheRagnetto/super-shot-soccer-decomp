/* frame_draw_stadium_only - Each frame draws only the stadium surroundings (stadium, sky, flags, weather) without players or ball, for the moments outside live play. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef signed char s8;
typedef struct { int w[5]; } R;
extern int D_800E9628;
extern s8 D_800F77AA;
extern char D_800DB410[];
extern R D_800F78E0[];
void pitch_stadium_draw(int);
void sky_horizon_update(void);
void GsSortBoxFill(void *, void *, int);
void stadium_flags_draw(int);
void rain_update_draw(void);
void frame_draw_stadium_only(void) {
    pitch_stadium_draw(D_800E9628);
    sky_horizon_update();
    if (D_800F77AA == 1) {
        GsSortBoxFill(D_800DB410, &D_800F78E0[D_800E9628], 1);
    }
    stadium_flags_draw(D_800E9628);
    rain_update_draw();
}
