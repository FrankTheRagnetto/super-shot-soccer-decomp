/* competition_after_match - After each match decides what comes next in the competition: records the result, picks the next opponent, or sends the player to the winner's ending or the game-over screen. */
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;
extern u8 D_800ECDF9;
extern u16 D_800F0E8E;
extern u8 D_800F77AD;
extern u8 D_800F9550;
extern u16 D_800F0E90;
extern u16 D_800E9614;
extern u16 D_800F0E92;
extern u16 D_800E9616;
extern u16 D_800E971E;
extern u16 D_800E971C;
void screen_mode_set(s32);
void heap_reset(void);
void tournament_round_screen(s32, s32);
void cup_won_ending(u16);
void league_won_ending(u16);
void knockout_won_ending(u16);
void competition_over_screen(void);
int next_opponent(s32, s32);
int knockout_opponent_call();
void knockout_advance_round_call();
void league_play_matchday(s32, s32, s32);
void squad_match_to_kept_team0(void);
void fade_clear(void);
void cup_play_round();
int league_opponent_on_matchday();
void squad_prepare_next_match();
int league_player_is_champion();
void league_table_screen();

s32 competition_after_match(void) {
    s32 a;
    s32 b;
    s32 flag;
    u16 id;
    s32 ret;

    a = D_800F0E90 + D_800E9614;
    b = D_800F0E92 + D_800E9616;
    if (a == b) {
        flag = 2;
    } else {
        flag = a <= b;
    }
    id = D_800F0E8E;
    switch (D_800ECDF9) {
    case 1:
        cup_play_round(id, D_800F9550, flag);
        squad_match_to_kept_team0();
        if (D_800F9550 < 3) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = next_opponent(id, D_800F9550);
            if (D_800F9550 == 3) {
                D_800F77AD = 0;
                fade_clear();
                heap_reset();
                screen_mode_set(3);
                if (D_800E971E < 0x23) {
                    tournament_round_screen(1, 2);
                } else {
                    tournament_round_screen(0, 2);
                }
                D_800F77AD = 0;
            }
            squad_prepare_next_match();
            if (D_800E971E < 0x23) {
                ret = 0;
            } else {
                goto fail;
            }
        } else if (flag != 0) {
            goto fail;
        } else if (D_800F9550 < 6) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = next_opponent(id, D_800F9550);
            squad_prepare_next_match();
            ret = 0;
        } else {
            cup_won_ending(D_800E971C);
            ret = 2;
        }
        break;
    case 2:
        league_play_matchday(id, D_800F9550, flag);
        squad_match_to_kept_team0();
        if (D_800F9550 < 6) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = league_opponent_on_matchday(id, D_800F9550);
            squad_prepare_next_match();
            ret = 0;
        } else {
            D_800F77AD = 0;
            fade_clear();
            heap_reset();
            screen_mode_set(3);
            league_table_screen(0);
            if (league_player_is_champion() != 0) {
                goto fail;
            } else {
                league_won_ending(D_800E971C);
                ret = 2;
            }
        }
        break;
    case 3:
        knockout_advance_round_call(id, D_800F9550);
        squad_match_to_kept_team0();
        if (flag != 0) {
            goto fail;
        } else if (D_800F9550 < 3) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = knockout_opponent_call(id, D_800F9550);
            squad_prepare_next_match();
            ret = 0;
        } else {
            knockout_won_ending(D_800E971C);
            ret = 2;
        }
        break;
    fail:
        heap_reset();
        competition_over_screen();
    case 0:
        ret = 1;
        break;
    }
    return ret;
}
