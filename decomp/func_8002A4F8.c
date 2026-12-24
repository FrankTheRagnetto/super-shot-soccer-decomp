/* goal_scene_info_draw - Draws the goal's details panel during the celebration: half, minute, shot distance, team name, scorer's name and the special shot's name if there was one, sliding it up into view. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy; u8 r, g, b; s16 mx, my; s16 scalex, scaley; s32 rotate; } GsSPRITE;
typedef struct { u32 length, org, offset, point, tag; } GsOT;
typedef struct { u8 *p; s16 x; s16 y; u8 f8; } G;
extern G D_800FB648;
extern GsSPRITE D_800DD83C[];
extern GsSPRITE D_800D1398[];
extern GsOT D_800ECDD0[];
extern s32 D_800E9628;
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u8 D_800971DC[][10];
void GsSortFastSprite();
void num_to_2digits(u8, u8 *);
void text_draw_plain(s16, s16, u8 *);
s32 fixed_div(s32, s32);
u8 *team_player_name_get(u8, u8);
void team_name_label_draw(u16, s32, s32);
void text_draw_name10(void *, u16, s16, s16, u8 *, u8, u8, u8);
#define SPR ((GsSPRITE *)0x1F800000)
#define SPR_X (*(s16 *)0x1F800004)
#define SPR_Y (*(s16 *)0x1F800006)

void goal_scene_info_draw(s32 arg0)
{
    u8 buf[8];
    u8 n;
    u8 *t;

    buf[2] = 0;
    *SPR = D_800DD83C[D_800FB648.p[3]];
    SPR_X = D_800FB648.x + 8;
    SPR_Y = D_800FB648.y;
    GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 3);
    n = D_800FB648.p[4];
    if (n < 45) {
        num_to_2digits(n, buf);
        text_draw_plain(D_800FB648.x + 0x3C, D_800FB648.y + 8, buf);
        *SPR = D_800DD83C[4];
        SPR_X = D_800FB648.x + 0x4C;
        SPR_Y = D_800FB648.y + 8;
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 3);
    } else {
        *SPR = D_800DD83C[5];
        SPR_X = D_800FB648.x + 0x2F;
        SPR_Y = D_800FB648.y + 8;
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 3);
    }
    num_to_2digits(fixed_div(*(s32 *)(D_800FB648.p + 8), 0x88888) >> 12, buf);
    text_draw_plain(D_800FB648.x + 0x72, D_800FB648.y + 8, buf);
    if (D_800FB648.p[0] == 0) {
        team_name_label_draw(D_800E971C, D_800FB648.x + 8, D_800FB648.y + 0x10);
    } else {
        team_name_label_draw(D_800E971E, D_800FB648.x + 8, D_800FB648.y + 0x10);
    }
    t = team_player_name_get(D_800FB648.p[0], D_800FB648.p[1]);
    text_draw_name10(&D_800ECDD0[D_800E9628], 3, D_800FB648.x + 0x62, D_800FB648.y + 0x14,
                  t, 0x80, 0x80, 0x80);
    *SPR = D_800D1398[2];
    SPR_X = D_800FB648.x + 4;
    SPR_Y = D_800FB648.y + 0x1C;
    GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 3);
    if (D_800FB648.p[6] != 0x6A) {
        u8 m = D_800FB648.p[6];
        t = D_800971DC[m];
        text_draw_name10(&D_800ECDD0[D_800E9628], 3, D_800FB648.x + 0x62, D_800FB648.y + 0x20,
                      t, 0x80, 0x80, 0x80);
    }
    *SPR = D_800D1398[D_800FB648.f8];
    SPR_X = D_800FB648.x;
    SPR_Y = D_800FB648.y;
    GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628], 3);
    if (arg0 != 0) {
        D_800FB648.y -= 2;
    }
}
