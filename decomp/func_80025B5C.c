/* penalty_shootout_setup - For the penalty shoot-out puts the ball on the spot and lines up the outfield players of both teams along the halfway line. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u16 flags;
    char pad2[0x98 - 2];
    s32 x;
    s32 z;
    char padA0[0x100 - 0xA0];
} Player;
typedef struct {
    Player pl[22];
    char pad1600[0x1718 - 0x1600];
    s32 x;
    s32 z;
    s32 u1720;
    s32 u1724;
    s32 u1728;
    char pad172C[4];
    s32 u1730;
    s32 u1734;
} Game;
extern Game D_800F7D28;
void ball_trail_reset();
void formation_zone_set(s32, s32);
void team_positions_update();

void penalty_shootout_setup(void) {
    u16 i;
    s32 pos;

    D_800F7D28.x = 0x01592C5A;
    D_800F7D28.z = 0;
    D_800F7D28.u1724 = 0;
    D_800F7D28.u1720 = 0;
    D_800F7D28.u1734 = 0;
    D_800F7D28.u1730 = 0;
    D_800F7D28.u1728 = 0;
    ball_trail_reset();
    formation_zone_set(0, 0x2F);
    team_positions_update();
    pos = -0x488887;
    for (i = 1; i < 11; i++) {
        if (D_800F7D28.pl[i].flags & 0x8000) {
            D_800F7D28.pl[i].x = 0;
            D_800F7D28.pl[i].z = pos;
            pos += 0x740DA;
        }
    }
    pos = 0x488887;
    for (i = 12; i < 22; i++) {
        if (D_800F7D28.pl[i].flags & 0x8000) {
            D_800F7D28.pl[i].x = 0;
            D_800F7D28.pl[i].z = pos;
            pos -= 0x740DA;
        }
    }
}
