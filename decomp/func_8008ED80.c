/* injury_time_pick - Chooses at random how many minutes of added time (1 to 5) the half will last beyond 45. */
typedef short s16; typedef unsigned char u8;
u8 func_80075118(u8);
extern s16 D_800F1012;
void func_8008ED80(void) {
    D_800F1012 = (func_80075118(5) + 1) << 8;
}
void func_8008EDB4(void) {
}
