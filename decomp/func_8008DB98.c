/* sound_fades_update - Every frame moves each fading sound one step towards its new loudness, and stops a background sound or team sound once it has faded out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    s16 kind;
    s16 timer;
    s32 val;
    s32 step;
} Fade;

extern Fade D_8010C428[8];
extern Fade D_8010C300[12];
extern Fade D_8010C390[12];

int ambient_stop();
int team_sfx_stop();

void sound_fades_update(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_8010C428[i].kind < 0x18 && D_8010C428[i].timer > 0) {
            D_8010C428[i].val += D_8010C428[i].step;
            if (--D_8010C428[i].timer == 0 && D_8010C428[i].val < 0x1000) {
                ambient_stop(i);
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_8010C300[i].kind < 0x18 && D_8010C300[i].timer > 0) {
            D_8010C300[i].val += D_8010C300[i].step;
            if (--D_8010C300[i].timer == 0 && D_8010C300[i].val < 0x1000) {
                team_sfx_stop(i, 0);
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_8010C390[i].kind < 0x18 && D_8010C390[i].timer > 0) {
            D_8010C390[i].val += D_8010C390[i].step;
            if (--D_8010C390[i].timer == 0 && D_8010C390[i].val < 0x1000) {
                team_sfx_stop(i, 1);
            }
        }
    }
}
