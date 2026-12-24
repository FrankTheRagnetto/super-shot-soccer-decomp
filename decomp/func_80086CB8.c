/* hud_score_draw - Draws the score (like 2-1) at the top-left, home side first, capped at 99. */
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

extern u8 D_800F0FA7[];
extern u16 D_800F0E90[];
extern u16 D_800F0E92[];
extern GsSPRITE D_800DCEB8;
extern s32 D_800E9628[];
extern s16 D_1F800004;
extern s16 D_1F800006;
extern GsOT D_800ECDD0[];
int int_to_bcd();
void hud_digit_sprite_set();
void GsSortFastSprite();

void hud_score_draw(void)
{
    u8 digits[8];
    s32 a;
    s32 b;
    s32 i;

    if (D_800F0FA7[0] == 0) {
        a = D_800F0E90[0];
        b = D_800F0E92[0];
    } else {
        a = D_800F0E92[0];
        b = D_800F0E90[0];
    }
    if (a >= 100) {
        a = 0x99;
    } else {
        a = int_to_bcd(a);
    }
    if (b >= 100) {
        b = 0x99;
    } else {
        b = int_to_bcd(b);
    }
    digits[0] = a >> 4;
    digits[1] = a & 0xF;
    digits[2] = 0xB;
    digits[3] = b >> 4;
    digits[4] = b & 0xF;
    *(GsSPRITE *)0x1F800000 = D_800DCEB8;
    D_1F800004 = -0x90;
    D_1F800006 = -0x64;
    for (i = 0; i < 5; i++) {
        hud_digit_sprite_set((GsSPRITE *)0x1F800000, digits[i]);
        GsSortFastSprite((GsSPRITE *)0x1F800000, &D_800ECDD0[D_800E9628[0]], 3);
        D_1F800004 += 8;
    }
}
