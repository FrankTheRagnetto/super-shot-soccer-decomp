/* hud_special_panels_draw - Draws the special-shot part of the match overlay for both teams: the two gauge bars and three small button pictures each, which light up when the controlled player has a special shot he can use at that moment. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x0; s16 x4; s16 x6; s16 x8, xA, xC, xE, x10; u16 x12; s32 rest[4]; } S;
typedef struct { s32 w[5]; } T;
extern S D_800DCEB8[];
extern T D_800ECDD0[];
extern s32 D_800E9628;
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800F0FA7;
extern u8 D_800F7C70;
extern u16 D_800FB536;
extern u8 D_80102C78[][3];
void GsSortFastSprite(S *, T *, s32);
void GsSortSprite_v3(S *, T *, u16);
void hud_special_gauge_bar_draw(T *, s32);
u32 special_shot_available(u8, s32, s32);

void hud_special_panels_draw(void) {
    u8 flag[2][3];
    u8 pl[2];
    u8 off[2];
    s32 i, j;
    u32 n;
    T *ot;
    S *c = (S *)0x1F800000;

    ot = &D_800ECDD0[D_800E9628];
    hud_special_gauge_bar_draw(ot, 0);
    hud_special_gauge_bar_draw(ot, 1);
    *c = D_800DCEB8[1];
    c->x4 = -0xB0;
    c->x6 = 0x48;
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 3);
    *c = D_800DCEB8[5];
    c->x4 = 0x34;
    c->x6 = 0x48;
    GsSortSprite_v3(c, &D_800ECDD0[D_800E9628], 3);
    if (D_800F0FA7 == 0) {
        pl[0] = D_800E974C;
        pl[1] = D_800E974D;
        if (D_800F7C70 == 0) {
            off[0] = 0;
            off[1] = 3;
        } else {
            off[0] = 3;
            off[1] = 0;
        }
    } else {
        pl[0] = D_800E974D;
        pl[1] = D_800E974C;
        if (D_800F7C70 == 0) {
            off[0] = 3;
            off[1] = 0;
        } else {
            off[0] = 0;
            off[1] = 3;
        }
    }
    if (D_800FB536 == 9) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                D_80102C78[i][j] = special_shot_available(pl[i], j + off[i], 0);
                if (D_80102C78[i][j] != 0x6A) {
                    flag[i][j] = 1;
                } else {
                    flag[i][j] = 0;
                }
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            flag[i][0] = flag[i][1] = flag[i][2] = 0;
            n = special_shot_available(pl[i], 6, 0);
            if (n != 0x6A) {
                switch ((u8)(n / 3)) {
                case 7:
                    if (D_800FB536 == 5 || D_800FB536 == 6) {
                        flag[i][0] = 1;
                    }
                    break;
                case 0x14:
                    if (D_800FB536 == 1) {
                        flag[i][1] = 1;
                    }
                    break;
                case 0x1D:
                    if (D_800FB536 == 4) {
                        flag[i][2] = 1;
                    }
                    break;
                }
            }
        }
    }
    *c = D_800DCEB8[6];
    c->x4 = -0xA0;
    c->x6 = 0x47;
    c->x12 = c->x12 + flag[0][0];
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 2);
    c->x4 = 0x90;
    c->x12 = c->x12 - flag[0][0];
    c->x12 = c->x12 + flag[1][0];
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 2);
    *c = D_800DCEB8[7];
    c->x4 = -0xA8;
    c->x6 = 0x50;
    c->x12 = c->x12 + flag[0][1];
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 2);
    c->x4 = 0x98;
    c->x12 = c->x12 - flag[0][1];
    c->x12 = c->x12 + flag[1][1];
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 2);
    *c = D_800DCEB8[2];
    c->x4 = -0xB0;
    c->x6 = 0x58;
    c->x12 = c->x12 + flag[0][2];
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 2);
    c->x4 = 0xA0;
    c->x12 = c->x12 - flag[0][2];
    c->x12 = c->x12 + flag[1][2];
    GsSortFastSprite(c, &D_800ECDD0[D_800E9628], 2);
}
