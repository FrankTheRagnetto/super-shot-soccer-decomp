/* scene_sort_team0_by_ball - Before an in-play scene, lists team 0's outfield players (leaving out the scene's two stars) from nearest to farthest from the ball, so the script can call on "the nearest team-mate". */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
extern u8 D_8010C77B; extern u8 D_8010C77C; extern u8 D_8010C790[]; extern s32 D_800E9780[];
void sort_ids_by_value(u8, u8 *, s32 *);
void scene_sort_team0_by_ball(void) {
    s32 buf[12];
    u16 n = 0;
    u16 i;
    for (i = 1; i < 11; i++) {
        if (D_8010C77B != i && D_8010C77C != i) {
            buf[n] = D_800E9780[i]; D_8010C790[n] = i; n++;
        }
    }
    sort_ids_by_value(n, D_8010C790, buf);
}
