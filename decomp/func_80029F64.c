/* goal_scene_score_setup - Prepares the big score numbers for the goal celebration: picks the digits of both teams' goals (99 at most) and places them above the top of the screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 x0; s16 y0; s16 x1; s16 y1; } Pos;
typedef struct { Pos e[2]; u8 digit[2]; } Score;
typedef struct { u8 pad[8]; u16 w; u8 pad2[0x24 - 0xA]; } Glyph;

extern Score D_800FB630;
extern Glyph D_800D1230[];
extern u8 D_800F0FA7;

void goal_scene_score_setup(u8 a, u8 b) {
    s16 sign;
    s32 i;
    Glyph *g;
    s32 w;

    if (a >= 100) {
        a = 99;
    }
    if (b >= 100) {
        b = 99;
    }
    if (D_800F0FA7 != 0) {
        D_800FB630.digit[0] = b;
        D_800FB630.digit[1] = a;
    } else {
        D_800FB630.digit[0] = a;
        D_800FB630.digit[1] = b;
    }
    sign = -1;
    for (i = 0; i < 2; i++) {
        D_800FB630.e[i].y0 = -0x118;
        D_800FB630.e[i].y1 = -0x118;
        if (D_800FB630.digit[i] >= 10) {
            g = &D_800D1230[(u8)(D_800FB630.digit[i] / 10)];
            w = g->w * 2 + 5;
            D_800FB630.e[i].x1 = sign * 0x50 + 5;
            D_800FB630.e[i].x0 = sign * 0x50 - w;
        } else {
            g = &D_800D1230[(u8)(D_800FB630.digit[i] % 10)];
            D_800FB630.e[i].x1 = sign * 0x50 - g->w;
        }
        sign *= sign;
    }
}
