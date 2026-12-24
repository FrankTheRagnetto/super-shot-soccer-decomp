/* player_marker_sprites_draw - Draws one marker over a player's head: the team's own tag with an arrow for the controlled player, a different symbol for the star player, or the tag with that symbol when he is both. (name and description are a best reading, not yet confirmed) */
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

typedef struct { u8 pad[0x14]; } GsOT;

extern GsSPRITE D_800DB990[];
extern s32 D_800E9628;
extern GsOT D_800ECDD0[];

void GsSortFastSprite();

#define SPR ((GsSPRITE *)0x1F800000)
#define SPR_X (*(s16 *)0x1F800004)
#define SPR_Y (*(s16 *)0x1F800006)
#define SPR_CY (*(s16 *)0x1F800012)

void player_marker_sprites_draw(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    switch (arg3) {
    case 0:
        *SPR = D_800DB990[arg0];
        SPR_X = arg1 - 8;
        SPR_Y = arg2 - 0x1E;
        if (arg0 != 0) {
            SPR_CY = 0x18D;
        }
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 4);
        *SPR = D_800DB990[3];
        SPR_X = arg1 - 8;
        SPR_Y = arg2 - 0xE;
        if (arg0 != 0) {
            SPR_CY = 0x18D;
        }
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 4);
        break;
    case 1:
        *SPR = D_800DB990[2];
        SPR_X = arg1 - 8;
        SPR_Y = arg2 - 0xE;
        if (arg0 != 0) {
            SPR_CY = 0x18D;
        }
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 4);
        break;
    case 2:
        *SPR = D_800DB990[arg0];
        SPR_X = arg1 - 8;
        SPR_Y = arg2 - 0x1E;
        if (arg0 != 0) {
            SPR_CY = 0x18D;
        }
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 4);
        *SPR = D_800DB990[2];
        SPR_X = arg1 - 8;
        SPR_Y = arg2 - 0xE;
        if (arg0 != 0) {
            SPR_CY = 0x18D;
        }
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 4);
        break;
    }
}
