/* ai_shot_power_by_goal_distance - Chooses how long a computer player holds the shoot button (so how strong the shot is) from his distance to the goal, with a small random wobble. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
u32 dist2_to_attacked_goal(void *, u8); s32 rand_byte(void);
u8 ai_shot_power_by_goal_distance(void *arg0, u8 arg1) {
    u32 d = dist2_to_attacked_goal(arg0, arg1);
    u8 r = 4;
    s8 j;
    if (d > 0x123210) {
        r = 6;
    }
    if (d > 0x5C1D71) {
        r += 4;
    }
    if (d > 0xDEE544) {
        r += 4;
    }
    if (d > 0x148CC84) {
        r += 6;
    }
    j = (rand_byte() & 3) - 2;
    return r + j;
}
