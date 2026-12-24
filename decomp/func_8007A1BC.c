/* shot_direction_recheck - Works out the shot direction again at the moment of the kick, from the stick direction remembered earlier (or the player's facing), aimed at the goal mouth. (name and description are a best reading, not yet confirmed) */
typedef int s32; typedef short s16; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char pad[0xC]; s16 a; s16 pad2; s16 b; } G;
extern G D_801029C8;
extern u16 D_800F958C;
s32 shot_aim_into_goal(u8, s32, s32);
s32 shot_direction_recheck(u8 arg0) {
    G *g = &D_801029C8;
    s32 v;
    if (g->a < 0) {
        v = g->b;
    } else {
        v = (s16)(g->a + D_800F958C);
    }
    return shot_aim_into_goal(arg0, v & 0xFFF, 1) & 0xFFF;
}
