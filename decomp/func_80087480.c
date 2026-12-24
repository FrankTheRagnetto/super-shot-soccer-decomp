/* hud_shootout_board_draw - Draws the penalty shoot-out board: the two teams' names and five boxes each, with a scored or missed mark for every kick taken. */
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
typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;

extern GsSPRITE D_800DCEB8[];
extern s32 D_800E9628;
extern GsOT D_800ECDD0[];
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u8 D_80102C98[2][5];
extern void GsSortFastSprite(GsSPRITE *, GsOT *, u16);
void draw_line(void *, s32, s32, s32, s32, s32, s32, u8, u8, u8);
void team_name_label_draw(s32, s32, s32);
void shootout_mark_scored_draw(s32, s32);
void shootout_mark_missed_draw(s32, s32);


void hud_shootout_board_draw(void)
{
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    GsSPRITE *c = (GsSPRITE *)0x1F800000;

    *c = D_800DCEB8[11];
    c->x = 0x18;
    c->y = 0x48;
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 4);
    c->y = 0x58;
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 4);
    *c = D_800DCEB8[12];
    c->x = 0x38;
    for (i = 0; i < 5; i++) {
        c->y = 0x48;
        GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 4);
        c->y = 0x58;
        GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 4);
        c->x += 0x18;
    }
    team_name_label_draw(D_800E971C, 0x18, 0x4A);
    team_name_label_draw(D_800E971E, 0x18, 0x5A);
    y = 0x48;
    for (i = 0; i < 2; i++) {
        x = 0x38;
        for (j = 0; j < 5; j++) {
            if (D_80102C98[i][j] != 0) {
                if (D_80102C98[i][j] == 1) {
                    shootout_mark_scored_draw(x, y);
                } else {
                    shootout_mark_missed_draw(x, y);
                }
            }
            x += 0x18;
        }
        y += 0x10;
    }
    draw_line(&D_800ECDD0[D_800E9628], 2, 4, 0x18, 0x48, 0x18, 0x66, 0xFF, 0xFF, 0xFF);
}
