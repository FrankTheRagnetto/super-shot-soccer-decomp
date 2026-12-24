/* ball_forecast_enters_own_goal - Looks through the ball's 48-frame forecast for the first moment it will be inside the player's own goal (past the line, between the posts, under the bar) and says which frame. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

typedef struct TrailPoint {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} TrailPoint;

extern TrailPoint D_800F7918[48];

s32 player_attack_dir(u8);

s32 ball_forecast_enters_own_goal(u8 team, u8 *out)
{
    u16 i;

    if (player_attack_dir(team) == 0) {
        for (i = 0; i < 0x30; i++) {
            if (D_800F7918[i].x > 0x1C00000 && D_800F7918[i].x < 0x1CF5C21
                && D_800F7918[i].y > -0x21E098 && D_800F7918[i].y < 0x21E098
                && D_800F7918[i].z < 0x162FC9) {
                *out = i;
                return 0;
            }
        }
    } else {
        for (i = 0; i < 0x30; i++) {
            if (D_800F7918[i].x < -0x1C00000 && D_800F7918[i].x > -0x1CF5C21
                && D_800F7918[i].y > -0x21E098 && D_800F7918[i].y < 0x21E098
                && D_800F7918[i].z < 0x162FC9) {
                *out = i;
                return 0;
            }
        }
    }
    return -1;
}
