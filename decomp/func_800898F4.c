/* result_match_stats_draw - Writes the match statistics of both teams on the result screen: shots, offsides, fouls, free kicks, corners, penalties and the percentage of ball possession. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; } E8;
typedef struct { s32 a; s32 b; } Pair;

extern Pair D_800FB548;
extern E8 D_8010C728[];

int fixed_div();
void num_to_2digits();
void text_draw_plain(s16, s16, s32);
u32 int_to_bcd();

void result_match_stats_draw(void) {
    char buf[4];
    u32 pct[2];
    s32 i;
    s32 x;
    u32 t;

    i = 0;
    t = fixed_div(D_800FB548.a << 12, (D_800FB548.a + D_800FB548.b) << 12) * 100;
    pct[0] = t >> 12;
    pct[1] = 100 - pct[0];
    do {
        buf[2] = 0;
        x = 0x3C;
        if (i == 0) {
            x = -0x4C;
        }
        num_to_2digits(D_8010C728[i].b0, buf);
        text_draw_plain(x, -8, (s32)buf);
        num_to_2digits(D_8010C728[i].b4, buf);
        text_draw_plain(x, 4, (s32)buf);
        num_to_2digits(D_8010C728[i].b6, buf);
        text_draw_plain(x, 0x10, (s32)buf);
        num_to_2digits(D_8010C728[i].b2, buf);
        text_draw_plain(x, 0x1C, (s32)buf);
        num_to_2digits(D_8010C728[i].b1, buf);
        text_draw_plain(x, 0x28, (s32)buf);
        num_to_2digits(D_8010C728[i].b3, buf);
        text_draw_plain(x, 0x34, (s32)buf);
        x = 0x34;
        if (i == 0) {
            x = -0x54;
        }
        {
        s32 one;
        t = int_to_bcd(pct[i]);
        one = 1;
        buf[0] = ((t >> 8) & 0xF) + 0x30;
        buf[1] = ((t >> 4) & 0xF) + 0x30;
        buf[2] = (t & 0xF) + 0x30;
        buf[3] = 0;
        if (t >= 0x100) {
            x -= 8;
            one = 0;
        }
        text_draw_plain(x, 0x40, (s32)buf | one);
        }
        i++;
    } while (i < 2);
}
