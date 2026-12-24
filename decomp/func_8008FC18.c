/* tournament_new_start - Starts a new competition: the player picks his team, then the draw is made, the first opponent chosen and both squads set up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800F9550;
extern u16 D_800E971E;
extern u8 D_8010C558[];
extern char D_8009D00E[];
extern char D_8009D05A[];
extern char D_8009D0AE[];

int team_select_home();
int player_team_set_from_home();
void cup_groups_init();
int next_opponent();
void tournament_teams_draw();
void league8_init();
int league_opponent_on_matchday();
void knockout_init16();
int knockout_opponent_call();
void rosters_init_both();
void script_channel_start();
void task_sleep();

s32 tournament_new_start(s32 arg0) {
    s32 ret;
    s32 t;

    ret = team_select_home();
    if (ret == 0) {
        D_800F9550 = 0;
        t = player_team_set_from_home();
        switch (arg0) {
        case 1:
            cup_groups_init(t);
            D_800E971E = next_opponent(t, 0);
            break;
        case 2:
            tournament_teams_draw(8);
            league8_init(t, D_8010C558);
            D_800E971E = league_opponent_on_matchday(t, 0);
            break;
        case 3:
            tournament_teams_draw(0x10);
            knockout_init16(t, D_8010C558);
            D_800E971E = knockout_opponent_call(t, 0);
            break;
        }
        rosters_init_both();
        return ret;
    }
    switch (arg0) {
    case 1:
        script_channel_start(0, D_8009D00E);
        break;
    case 2:
        script_channel_start(0, D_8009D05A);
        break;
    case 3:
        script_channel_start(0, D_8009D0AE);
        break;
    }
    task_sleep(1);
    return ret;
}
