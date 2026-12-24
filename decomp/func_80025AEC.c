/* ball_place_penalty - Puts the ball still on the penalty spot and sets the penalty shape. */
typedef unsigned short u16; typedef int s32;
typedef struct {
    char p0[0x1718]; s32 x1718; s32 x171C; s32 x1720; s32 x1724; s32 x1728; s32 x172C; s32 x1730; s32 x1734;
} S;
extern S D_800F7D28;
s32 player_attack_dir(u16);
void ball_trail_reset(void); void formation_zone_set(s32, s32); void team_positions_update(void);
void ball_place_penalty(u16 arg0) {
    s32 v;
    if (player_attack_dir(arg0) == 0) {
        v = -0x01592C5A;
    } else {
        v = 0x01592C5A;
    }
    D_800F7D28.x1718 = v;
    D_800F7D28.x171C = 0;
    D_800F7D28.x1724 = 0;
    D_800F7D28.x1720 = 0;
    D_800F7D28.x1734 = 0;
    D_800F7D28.x1730 = 0;
    D_800F7D28.x1728 = 0;
    ball_trail_reset();
    formation_zone_set(0, 0x2B);
    team_positions_update();
}
