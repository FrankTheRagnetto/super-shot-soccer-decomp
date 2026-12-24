/* formation_data_refresh - When a team's formation has changed loads its positioning data from the disc, and when its style or attitude has changed switches to the matching set of positions. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b; } Pair;
typedef struct { u8 x0, x1; u8 pad[2]; s32 x4; } Cmd;
extern u16 D_800F1016;
extern u16 D_800F1072;
extern u8 D_800F77AE;
extern u8 D_800F77AF;
extern u8 D_800F77B0;
extern u8 D_800F77B1;
extern u8 D_800F7C5E;
extern u8 D_800F7C5F;
extern u8 D_800F7C60;
extern u8 D_800F7C61;
extern u8 D_800F7C62;
extern u8 D_800E9618;
extern u8 D_800F7C63;
extern u8 D_800E9619;
extern u8 D_800F7C70;
extern s32 *D_800FB5A0;
extern s32 *D_800FB5A4;
typedef s32 Tbl;
extern Tbl *D_800FB614;
extern Tbl *D_800FB618;
extern s32 *D_800FB61C;
extern s32 *D_800FB620;
extern Pair *D_800FB60C;
extern Pair *D_800FB610;
extern Pair D_800E9668[];
extern Cmd D_800FB5D8;
extern Cmd D_800FB5A8;
extern u8 D_800FB609;
extern s32 D_800FC230;
extern s32 D_800FC250;
void formation_data_load();
void team_ai_plan_reset(void *, u8, s8, s8);

void formation_data_refresh(void)
{
    u16 i;
    u32 *p;
    s32 *t;
    s32 *b;
    s32 n;
    s32 *c;

    if (D_800F7C60 != D_800F77AE) {
        D_800F7C60 = D_800F77AE;
        formation_data_load(D_800F77AE, D_800FB614);
        p = (u32 *)D_800FB614;
        for (i = 0; i < 0xA2; i++) {
            *p += (u32)D_800FB614;
            p++;
        }
        for (i = 0; i < 11; i++) {
            D_800E9668[i].b = 0;
            D_800E9668[i].a = 0;
        }
        if (D_800F7C70 == 0) {
            D_800FB5D8.x0 = 1;
            D_800FB5D8.x1 = 0;
            D_800FB5D8.x4 = D_800FB60C[D_800F1016].a;
            team_ai_plan_reset(&D_800FC230, 1, 1, 0);
        } else {
            D_800FB5A8.x0 = 1;
            D_800FB5A8.x1 = 0;
            D_800FB5A8.x4 = D_800FB60C[D_800F1016].b;
            team_ai_plan_reset(&D_800FC230, 1, 0, 0);
        }
        D_800E9618 = D_800F7C62 = 0xFF;
    }
    if (D_800F7C5E != D_800E9618 || D_800F77B0 != D_800F7C62) {
        t = D_800FB614; D_800FB609 = 1; D_800E9618 = D_800F7C5E; D_800F7C62 = D_800F77B0; b = t + 15; c = t + 30; n = (D_800F7C5E * 5 + D_800F77B0) * 4; D_800FB5A0 = (s32 *)((u32)t + n); D_800FB61C = (s32 *)((u32)b + n); D_800FB60C = (Pair *)c;
    }
    if (D_800F7C61 != D_800F77AF) {
        D_800F7C61 = D_800F77AF;
        formation_data_load(D_800F77AF, D_800FB618);
        p = (u32 *)D_800FB618;
        for (i = 0; i < 0xA2; i++) {
            *p += (u32)D_800FB618;
            p++;
        }
        for (i = 0; i < 11; i++) {
            D_800E9668[i].b = 0;
            D_800E9668[i].a = 0;
        }
        if (D_800F7C70 == 1) {
            D_800FB5D8.x0 = 1;
            D_800FB5D8.x1 = 0;
            D_800FB5D8.x4 = D_800FB610[D_800F1072].a;
            team_ai_plan_reset(&D_800FC250, 0xC, 1, 0);
        } else {
            D_800FB5A8.x0 = 1;
            D_800FB5A8.x1 = 0;
            D_800FB5A8.x4 = D_800FB610[D_800F1072].b;
            team_ai_plan_reset(&D_800FC250, 0xC, 0, 0);
        }
        D_800E9619 = D_800F7C63 = 0xFF;
    }
    if (D_800F7C5F != D_800E9619 || D_800F77B1 != D_800F7C63) {
        t = D_800FB618; D_800FB609 = 1; D_800E9619 = D_800F7C5F; D_800F7C63 = D_800F77B1; b = t + 15; c = t + 30; n = (D_800F7C5F * 5 + D_800F77B1) * 4; D_800FB5A4 = (s32 *)((u32)t + n); D_800FB620 = (s32 *)((u32)b + n); D_800FB610 = (Pair *)c;
    }
}
