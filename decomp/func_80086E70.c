/* hud_team_names_draw - Draws the two teams' short names at the top of the screen on a grey box, in the order they are playing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad[0x14];
} S80086E70;

extern s32 D_800E9628;
extern S80086E70 D_800ECDD0[];
extern u8 D_800F0FA7;
extern u16 D_800E971C;
extern u16 D_800E971E;

void draw_box_fill(S80086E70 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void team_name_label_draw(u16, s32, s32);

void hud_team_names_draw(void) {
    u16 v[8];

    draw_box_fill(&D_800ECDD0[D_800E9628], 4, 0, -0xB0, -0x64, 0x68, 0xC, 0x50, 0x50, 0x50);
    if (D_800F0FA7 == 0) {
        v[0] = D_800E971C;
        v[1] = D_800E971E;
    } else {
        v[0] = D_800E971E;
        v[1] = D_800E971C;
    }
    team_name_label_draw(v[0], -0xB0, -0x64);
    team_name_label_draw(v[1], -0x68, -0x64);
}
