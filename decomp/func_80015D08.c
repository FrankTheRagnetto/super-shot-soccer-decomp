/* cup_group_table_draw - Draws the results grid of one four-team cup group: a win, draw or loss mark for every match played, and each team's points. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct { s16 a; s16 b; s16 c; s16 d; } S8a;
typedef struct { u8 a; u8 b; u8 c; u8 d; s32 e; } S8b;

extern GsSPRITE D_800D079C[];
extern s32 D_800E9628;
extern u8 D_800ECDD0[];
int group_get_result();
int GsSortFastSprite();
void group_team_points();
void num_to_2digits();
int text_draw_plain();

void cup_group_table_draw(s32 arg0) {
    S8a sp10;
    S8b sp18;
    s32 i, j;
    s8 r;
    s32 y;
    s32 x;
    s32 f;
    s32 n;

    n = arg0 * 4;
    for (i = 0; i < 4; i++) {
        y = i * 24 - 26;
        for (j = 0; j < 4; j++) {
            if (i != j) {
                r = group_get_result(n + i, n + j);
                x = j * 48 - 68;
                if (r >= 0) {
                    if (r == 3) {
                        r = 2;
                    }
                    *(GsSPRITE *)0x1F800000 = D_800D079C[r];
                    *(s16 *)0x1F800004 = x;
                    *(s16 *)0x1F800006 = y;
                    GsSortFastSprite((GsSPRITE *)0x1F800000, D_800ECDD0 + D_800E9628 * 20, 3);
                }
            }
        }
        group_team_points(arg0, i, &sp10);
        num_to_2digits((u8)sp10.b, &sp18);
        sp18.c = 0;
        if (sp10.b < 10) {
            x = 0x7C;
            f = 1;
        } else {
            x = 0x78;
            f = 0;
        }
        text_draw_plain((s16)x, (s16)y, (s32)&sp18 | f);
    }
}
