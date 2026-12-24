/* scene_sort_team1_by_ball - Same as for team 0 but for team 1: lists its outfield players (minus the scene's two stars) from nearest to farthest from the ball for the scene script. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;

extern u8 D_8010C77B;
extern u8 D_8010C77C;
extern u8 D_8010C7A0[];
extern s32 D_800E9780[];

void sort_ids_by_value(u8, u8 *, s32 *);

void scene_sort_team1_by_ball(void) {
    s32 buf[12];
    u16 n = 0;
    u16 i;

    for (i = 12; i < 22; i++) {
        if (D_8010C77B != i && D_8010C77C != i) {
            buf[n] = D_800E9780[i];
            D_8010C7A0[n] = i;
            n++;
        }
    }
    sort_ids_by_value(n, D_8010C7A0, buf);
}
