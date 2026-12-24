/* kickoff_setup - Prepares a kick-off: picks the kicker of the team starting, gives him control and sets the kick-off shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800EC58E;
extern u8 D_800F0EE5;
extern s32 D_800F78D8[];
extern u8 D_800F7C70;
void formation_zone_set(s32, s32);
void team_positions_update(void);
u8 player_nearest_center(s32);
u8 kickoff_partner_pick(s32, u8);
void controlled_set_team0(u8, s32);
void controlled_set_team1(u8, s32);
void player_set_action(s32, s32, u8);

void kickoff_setup(void) {
    formation_zone_set(0, 0x28);
    team_positions_update();
    D_800F78D8[1] = 0;
    D_800F78D8[0] = 0;
    if (D_800F7C70 == 0) {
        D_800F0EE5 = D_800E974C = player_nearest_center(1);
        controlled_set_team0(D_800E974C, 1);
        player_set_action(1, 1, D_800E974C);
        D_800EC58E = kickoff_partner_pick(1, D_800E974C);
    } else {
        D_800F0EE5 = D_800E974D = player_nearest_center(0xC);
        controlled_set_team1(D_800E974D, 1);
        player_set_action(1, 1, D_800E974D);
        D_800EC58E = kickoff_partner_pick(0xC, D_800E974D);
    }
}
