/* league_play_matchday - Plays one league matchday: computer-vs-computer games are simulated and the player's own result is written in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 unk0; s32 a[8]; } Slots;

extern u8 D_800D08AC[8][8];

Slots *group_get();
void group_simulate_match();
void group_set_result();

void league_play_matchday(s32 id, s32 arg1, s32 arg2) {
    Slots *p;
    s32 j, i;

    p = group_get(0);
    if (p != 0) {
        for (i = 0; i < 8; i++) {
            for (j = i; j < 8; j++) {
                if (D_800D08AC[i][j] == arg1 + 1) {
                    group_simulate_match(p->a[i], p->a[j]);
                }
            }
        }
        for (j = 0; j < 8; j++) {
            if (p->a[j] == id) {
                break;
            }
        }
        for (i = 0; i < 8; i++) {
            if (D_800D08AC[j][i] == arg1 + 1) {
                group_set_result(p, j, i, arg2);
            }
        }
    }
}
