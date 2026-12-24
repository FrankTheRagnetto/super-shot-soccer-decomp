/* hud_shot_power_bar_draw - Draws, for about half a second after the button is pressed, the blue shot-power bar of a team under the top of the screen, growing with how long the shoot button is held. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 a; u8 b; u8 c; } S;
typedef struct { s32 w[5]; } Obj14;

extern S D_80102CA4[];
extern u8 D_800F0FA7;
extern s32 D_800E9628;
extern Obj14 D_800ECDD0[];
void draw_box_fill(Obj14 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void hud_shot_power_bar_draw(s32 arg0) {
    s32 x2;
    s32 x;
    s32 w;

    if (D_80102CA4[arg0].c != 0) {
        D_80102CA4[arg0].c--;
        w = D_80102CA4[arg0].b * 4;
        if (arg0 != D_800F0FA7) {
            x2 = 0x58;
            x = 0x99 - w;
        } else {
            x2 = -0x9A;
            x = -0x99;
        }
        draw_box_fill(&D_800ECDD0[D_800E9628], 2, 4, x, 0x3E, w, 6, 0x80, 0x80, 0xFF);
        draw_box_fill(&D_800ECDD0[D_800E9628], 3, 4, x2, 0x3D, 0x42, 8, 0, 0, 0);
    }
}
