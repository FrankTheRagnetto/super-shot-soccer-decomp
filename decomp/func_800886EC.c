/* hud_player_tag_draw - Draws a player's name and his position icon (keeper/defender/...) on the match overlay. */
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
extern s32 func_80079470(u8);
extern void func_80075374(s32, u16, s32, s32, s32, s32, s32, s32);
extern s8 func_80078D8C(u8);
extern void func_800AB668(GsSPRITE *, GsOT *, u16);

#define SPR ((GsSPRITE *)0x1F800000)

void func_800886EC(s32 arg0, u16 pri, u8 idx, s32 x, s32 y, s32 flip)
{
    if (idx < 0x17) {
        func_80075374(arg0, pri, (s16)x, (s16)y, func_80079470(idx), 0x80, 0x80, 0x80);
        *SPR = D_800DCEB8[8];
        if (flip == 0) {
            x += 0x18;
        } else {
            x -= 0x28;
        }
        *(u8 *)0x1F80000E = -0x50 - func_80078D8C(idx) * 16;
        *(u16 *)0x1F800008 = 0x10;
        *(s16 *)0x1F800004 = x;
        *(s16 *)0x1F800006 = y + 5;
        func_800AB668(SPR, &D_800ECDD0[D_800E9628], pri);
    }
}
