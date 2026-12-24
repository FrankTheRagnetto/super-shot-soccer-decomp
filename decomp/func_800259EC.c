/* ball_place_goal_kick - Puts the ball still at the corner of the goal area for a goal kick and sets the goal-kick shape. */
typedef int s32; typedef unsigned short u16;
typedef struct { char pad[0x1718]; s32 x, z, a, b, c, d, e, f; } G;
extern G D_800F7D28;
s32 player_attack_dir(u16);
void ball_trail_reset(void);
void formation_zone_set(s32, s32);
void team_positions_update(void);
void ball_place_goal_kick(u16 arg0) {
    G *g = &D_800F7D28;
    s32 z;
    z = 0x4DA73F;
    if (g->z < 0) {
        z = -0x4DA73F;
    }
    g->x = player_attack_dir(arg0) == 0 ? 0x18B438F : -0x18B438F;
    g->z = z;
    g->b = 0;
    g->a = 0;
    g->f = 0;
    g->e = 0;
    g->c = 0;
    ball_trail_reset();
    formation_zone_set(0, 0x2D);
    team_positions_update();
}
