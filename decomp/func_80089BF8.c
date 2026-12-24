/* result_goal_list_rows_draw - Draws three rows of the goal list on the result screen: for each goal the two teams and the score at that moment, the period and minute, the scorer, the distance and, if it was a special shot, its name. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x0; s16 x4; s16 x6; s16 x8, xA, xC, xE, x10; u16 x12; s32 rest[4]; } S;
typedef struct { char d[0x14]; } T;
typedef struct { u8 team; u8 who; u8 e; u8 f; u8 c; u8 d; u8 s0; u8 s1; s32 time; } Rec;
extern S D_800DD83C[];
extern T D_800ECDD0[];
extern T D_800ECE48[];
extern s32 D_800E9628[];
extern u16 D_800E971C[];
extern u16 D_800E971E[];
extern u8 D_8010C774[];
extern Rec D_8010C5A8[];
extern u8 D_800971DC[][10];
void GsSortFastSprite(S *, T *, s32);
void text_draw_plain(s16, s16, s32);
void text_draw_name10(void *, u16, s16, s16, u8 *, u8, u8, u8);
void num_to_2digits(u8, s8 *);
int int_to_bcd(int);
int fixed_div();
u8 *team_player_name_get(u8, u8);
void team_name_label_draw(s32, s32, s32);
void result_digit_draw(s32, s32, u32);
void sprite_set_field56(s32, u16);
#define REC (&D_8010C5A8[n])

void result_goal_list_rows_draw(s32 arg0, s32 arg1) {
    s8 buf[3];
    u8 side[3];
    s32 i;
    s32 y;
    s32 n;
    u8 d;
    u8 *q;
    u8 team;
    u8 who;
    u16 a, b;
    S *c = (S *)0x1F800000;

    y = -0x40;
    buf[2] = 0;
    for (i = 0; i < 3; i++) {
        side[i] = 0;
    }
    for (i = 0; i < 3 && (n = i + arg0) < D_8010C774[0]; i++) {
        who = REC->who;
        if (who != 0x1F) {
            team = REC->team;
            side[i] = team;
            if (team == 0) {
                team_name_label_draw(D_800E971C[0], -0x73, y);
                team_name_label_draw(D_800E971E[0], -0x4D, y);
                team_name_label_draw(D_800E971C[0], -0x14, y + 0x10);
                sprite_set_field56(i + 4, arg1);
                a = int_to_bcd(REC->s0);
                b = int_to_bcd(REC->s1);
            } else {
                team_name_label_draw(D_800E971E[0], -0x73, y);
                team_name_label_draw(D_800E971C[0], -0x4D, y);
                team_name_label_draw(D_800E971E[0], -0x14, y + 0x10);
                sprite_set_field56(i + 4, arg1 + 1);
                a = int_to_bcd(REC->s1);
                b = int_to_bcd(REC->s0);
            }
            if (a >= 0x9A) {
                a = 0x99;
            }
            if (b >= 0x9A) {
                b = 0x99;
            }
            result_digit_draw(-0x6C, y + 0x10, a >> 4);
            result_digit_draw(-0x62, y + 0x10, a & 0xF);
            result_digit_draw(-0x4A, y + 0x10, b >> 4);
            result_digit_draw(-0x40, y + 0x10, b & 0xF);
            *c = D_800DD83C[REC->c];
            c->x4 = -0x14;
            c->x6 = y;
            GsSortFastSprite(c, &D_800ECDD0[D_800E9628[0]], 3);
q = team_player_name_get(team, who);
            text_draw_name10(&D_800ECDD0[D_800E9628[0]], 3, 0x46, y + 0x14, q, 0x80, 0x80, 0x80);
            d = REC->d;
            if (d < 0x2D) {
                num_to_2digits(d, buf);
                text_draw_plain(0x20, y + 8, (s32)buf);
                *c = D_800DD83C[4];
                c->x4 = 0x30;
                c->x6 = y + 8;
                GsSortFastSprite(c, &D_800ECDD0[D_800E9628[0]], 3);
            } else {
                *c = D_800DD83C[5];
                c->x4 = 0x13;
                c->x6 = y + 8;
                GsSortFastSprite(c, &D_800ECDD0[D_800E9628[0]], 3);
            }
            num_to_2digits(fixed_div(D_8010C5A8[n].time, 0x88888) >> 12, buf);
            text_draw_plain(0x56, y + 8, (s32)buf);
            if (REC->f != 0x6A) {
q = D_800971DC[REC->f];
                text_draw_name10(&D_800ECDD0[D_800E9628[0]], 3, 0x46, y + 0x20, q, 0x80,0x80,0x80);
            }
            y += 0x34;
        }
    }
    y = -0x40;
    for (i = 0; i < 3; i++) {
        *c = D_800DD83C[16];
        c->x4 = -0x1C;
        c->x6 = y;
        c->x12 += side[i];
        GsSortFastSprite(c, &D_800ECE48[D_800E9628[0]], 0x63);
        y += 0x34;
    }
}
