/* sprite_draw_player_name - Draws the name of a player of a team on screen, taken from the team's data file. */
typedef int s32; typedef short s16; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { s32 r, g, b; } C;
typedef struct { u16 h0; u16 h2; s32 a; s32 x; s32 y; char pad[0x40]; u8 k; char pad2[7]; s32 cr, cg, cb; } O;
extern u16 D_801165B2;
s32 lineup_player_name_get(u8, u8);
void text_draw_name10(void *, u16, s16, s16, s32, u8, u8, u8);
void sprite_draw_player_name(O *arg0, void *arg1, u8 arg2) {
    C c;
    u16 h; s32 x; s32 y;
    c.r = arg0->cr >> 12;
    c.g = arg0->cg >> 12;
    c.b = arg0->cb >> 12;
    h = arg0->h2; x = arg0->x >> 12; y = arg0->y >> 12;
    text_draw_name10(arg1, h << D_801165B2, x, y, lineup_player_name_get(arg2, arg0->k), c.r, c.g, c.b);
}
