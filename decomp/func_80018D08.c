/* cup_play_round - Plays out one round of the Cup: in the group stage simulates the other matches and records the player's result, and after the third matchday puts the top two of each group into the 16-team bracket. */
typedef short s16; typedef int s32;
typedef struct { s32 a; s32 b; } Pair;
extern Pair D_800D086C[8];
s32 group_simulate_matchday(s32, s32);
s32 group_set_result_matchday(s16 *, s32, s32);
s32 group_top_two(s16 *, s32, s32 *);
s32 knockout_init(s32, s32 *);
s32 knockout_advance_round(s16 *);

s32 cup_play_round(s16 *arg0, s32 arg1, s32 arg2) {
    s32 buf[16];
    s32 v[2];
    s32 i;

    if (arg1 < 3) {
        for (i = 0; i < 8; i++) {
            group_simulate_matchday(i, arg1);
        }
        group_set_result_matchday(arg0, arg1, arg2);
        if (arg1 == 2) {
            for (i = 0; i < 8; i++) {
                s32 *pa;
                s32 *pb;
                group_top_two(arg0, i, v);
                pa = &buf[D_800D086C[i].a];
                pb = &buf[D_800D086C[i].b];
                *pa = v[0];
                *pb = v[1];
            }
            knockout_init(0x10, buf);
        }
    } else {
        knockout_advance_round(arg0);
    }
}
