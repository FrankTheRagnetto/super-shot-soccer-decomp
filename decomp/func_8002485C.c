/* play_state_is_pass_unused - Would tell whether the current moment of play is a pass (of either of two kinds, by either team); left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef int s32; typedef unsigned int u32; typedef unsigned short u16;
extern u16 D_800FB58C;
s32 play_state_is_pass_unused(void) {
    if ((u32)((D_800FB58C & 0x1F) - 5) < 2) {
        return 0;
    }
    return -1;
}
