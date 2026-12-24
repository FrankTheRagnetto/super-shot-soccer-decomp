/* hud_clock_draw - Draws the match clock in the box at the top of the screen, with the number of the half, or a special picture instead of the time once the regular time of that period is over. */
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
typedef struct { u32 length; void *org; u32 offset; u32 point; void *tag; } GsOT;
extern GsSPRITE D_800DCEB8;
extern u8 D_800F0E96[];
extern u16 D_800F0FAE[];
extern s32 D_800E9628[];
extern GsOT D_800ECDD0[];
int int_to_bcd(int);
void draw_box_fill(s32, s32, s32, s32, s32, s32, s32, u8, u8, u8);
void hud_digit_sprite_set(void *, u8);
void GsSortFastSprite();

extern s16 D_1F800004, D_1F800006, D_1F800008, D_1F80000A;
extern u8 D_1F80000E, D_1F80000F;
#define SPR ((GsSPRITE *)0x1F800000)

static inline void digit(u8 n) {
    hud_digit_sprite_set(SPR, n);
}

void hud_clock_draw(void) {
    u8 buf[8];
    s32 mins;
    s32 secs;
    s32 lim;
    s32 i;

    draw_box_fill((s32)&D_800ECDD0[D_800E9628[0]], 4, 0, 0x6E, -100, 0x44, 0xC, 0x50, 0x50, 0x50);
    mins = D_800F0FAE[0] >> 8;
    secs = D_800F0FAE[0] & 0xFF;
    if (mins >= 100) {
        mins = 99;
    }
    *(GsSPRITE *)0x1F800000 = D_800DCEB8;
    D_1F800006 = -100;
    D_1F800004 = 0x70;
    lim = D_800F0E96[0] < 2 ? 45 : 15;
    if (mins < lim) {
        mins = int_to_bcd(mins);
        secs = int_to_bcd(secs);
        digit(D_800F0E96[0] < 2 ? *(volatile u8 *)D_800F0E96 + 1 : *(volatile u8 *)D_800F0E96 - 1);
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628[0]], 3);
        D_1F800004 = 0x78;
        switch (D_800F0E96[0]) {
        case 0:
            D_1F80000E = 0x60;
            break;
        case 1:
            D_1F80000E = 0x6C;
            break;
        default:
            D_1F80000E = 0x78;
            break;
        }
        D_1F800008 = 0xD;
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628[0]], 3);
        D_1F800004 = 0x88;
        buf[0] = mins >> 4;
        buf[1] = mins & 0xF;
        buf[2] = 10;
        buf[3] = secs >> 4;
        buf[4] = secs & 0xF;
        for (i = 0; i < 5; i++) {
            hud_digit_sprite_set(SPR, buf[i]);
            GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628[0]], 3);
            D_1F800004 = D_1F800004 + 8;
        }
    } else {
        *(u8 *)0x1F80000E = 0;
        *(u8 *)0x1F80000F = 0x3C;
        *(s16 *)0x1F80000A = 0xC;
        *(s16 *)0x1F800008 = 0x40;
        GsSortFastSprite(SPR, &D_800ECDD0[D_800E9628[0]], 3);
    }
}
