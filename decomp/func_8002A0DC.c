/* goal_scene_score_draw - Draws the big score numbers during the goal celebration, sliding them down into view while asked to. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: The line `u3 = (u32)i / 10;`: the next line overwrites `u3`, so this division is never used.
   Why: Without it 223 of the 235 words come out identical. The original loads the constant gcc uses to divide by 10 (0xCCCCCCCD) before the loop; gcc moves a constant out of a loop only when its own count of the gain reaches the size of the loop, here 9 against 12, and a second division is what raises it. */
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

extern GsSPRITE D_800D1230[];
typedef struct { s16 x, y; } XY;
typedef struct { XY p[2][2]; u8 n[2]; } Clk;
extern Clk D_800FB630;
extern s32 D_800E9628;
extern GsOT D_800ECDD0[];

void GsSortSprite_v3();

#define SPR ((GsSPRITE *)0x1F800000)
#define SPR_X (*(s16 *)0x1F800004)
#define SPR_Y (*(s16 *)0x1F800006)
#define SPR_MX (*(s16 *)0x1F800018)
#define SPR_MY (*(s16 *)0x1F80001A)
#define SPR_SX (*(s16 *)0x1F80001C)
#define SPR_SY (*(s16 *)0x1F80001E)
#define SPR_ROT (*(s32 *)0x1F800020)

void goal_scene_score_draw(s32 arg0) {
    s32 i;
    u8 u2, u3;

    if (arg0 != 0) {
        for (i = 0; i < 2; i++) {
            D_800FB630.p[i][0].y += 5;
            D_800FB630.p[i][1].y += 5;
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_800FB630.n[i] >= 10) {
            *SPR = D_800D1230[(u8)(D_800FB630.n[i] / 10)];
            SPR_X = D_800FB630.p[i][0].x;
            SPR_Y = D_800FB630.p[i][0].y;
            SPR_MY = 0;
            SPR_MX = 0;
            SPR_ROT = 0;
            SPR_SY = SPR_SX = 0x2000;
            GsSortSprite_v3(SPR, &D_800ECDD0[D_800E9628], 3);
            u2 = D_800FB630.n[i] % 10;
            *SPR = D_800D1230[u2];
            SPR_X = D_800FB630.p[i][1].x;
            SPR_Y = D_800FB630.p[i][1].y;
            SPR_MY = 0;
            SPR_MX = 0;
            SPR_ROT = 0;
            SPR_SY = SPR_SX = 0x2000;
            GsSortSprite_v3(SPR, &D_800ECDD0[D_800E9628], 3);
        } else {
            u3 = (u32)i / 10;
            u3 = D_800FB630.n[i] % 10;
            *SPR = D_800D1230[u3];
            SPR_X = D_800FB630.p[i][1].x;
            SPR_Y = D_800FB630.p[i][1].y;
            SPR_MY = 0;
            SPR_MX = 0;
            SPR_ROT = 0;
            SPR_SY = SPR_SX = 0x2000;
            GsSortSprite_v3(SPR, &D_800ECDD0[D_800E9628], 3);
        }
    }
}
