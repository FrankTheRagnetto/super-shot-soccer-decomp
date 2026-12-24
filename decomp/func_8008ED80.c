/* injury_time_pick - Chooses at random how many minutes of added time (1 to 5) the half will last beyond 45. */
typedef short s16; typedef unsigned char u8;
u8 rand_below(u8);
extern s16 D_800F1012;
void injury_time_pick(void) {
    D_800F1012 = (rand_below(5) + 1) << 8;
}
void injury_time_empty_stub(void) {
}
