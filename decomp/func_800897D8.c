/* result_goals_by_period_draw - Writes on the result screen how many goals each team scored in each period (two halves, two extra-time halves, penalties), with -- for periods not played. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

void num_to_2digits(u8 n, char *buf);
void text_draw_plain(s16 x, s16 y, char *buf);

extern u8 D_800F0E96;
extern u8 D_800E9614;
extern u8 D_800E9616;
extern u8 D_8010C598[2][5];

void result_goals_by_period_draw(void) {
    char buf[3];
    s32 i;
    s32 j;
    s32 n;
    s32 y;
    s16 x;

    n = D_800F0E96 + 1;
    if (n >= 5) {
        n = 5;
        D_8010C598[0][4] = D_800E9614;
        D_8010C598[1][4] = D_800E9616;
    }
    buf[2] = 0;
    for (i = 0; i < 2; i++) {
        y = -0x50;
        for (j = 0; j < 5; j++) {
            if (j < n) {
                num_to_2digits(D_8010C598[i][j], buf);
            } else {
                buf[1] = 0x2D;
                buf[0] = 0x2D;
            }
            x = 0xE;
            if (i == 0) {
                x = -0x1B;
            }
            text_draw_plain(x, y, buf);
            y += 0xC;
        }
    }
}
