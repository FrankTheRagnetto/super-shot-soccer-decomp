/* play_state_is_loose_ball_unused - Would tell whether the ball is currently loose, with no player in charge of it; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef int s32; typedef unsigned short u16;
extern u16 D_800FB58C;
s32 play_state_is_loose_ball_unused(void) {
    if (D_800FB58C == 3) {
        return 0;
    }
    return -1;
}
