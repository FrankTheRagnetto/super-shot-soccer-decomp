/* special_player_powerup - A special that boosts the controlled player's abilities by 60% for up to 5 seconds, moving the boost when control switches. */
typedef unsigned char u8;
extern u8 D_800E974C;
extern u8 D_800E974D;
void player_stats_boost(u8, int);
int player_team_has_restart(u8);
void task_sleep(int);
void special_shot_finish(u8);
void task_exit(void);
void special_player_powerup(u8 arg0) {
    int cur;
    u8 cv;
    int i;
    if (arg0 < 11) {
        cur = D_800E974C;
    } else {
        cur = D_800E974D;
    }
    player_stats_boost(cur, 0x1999);
    for (i = 0; i < 300; i++) {
        if (arg0 < 11) {
            cv = D_800E974C;
        } else {
            cv = D_800E974D;
        }
        if (cv != cur) {
            player_stats_boost(cur, 0x1000);
            player_stats_boost(cv, 0x1999);
            cur = cv;
        }
        if (player_team_has_restart(arg0) == 0) break;
        task_sleep(1);
    }
    player_stats_boost(cur, 0x1000);
    special_shot_finish(arg0);
    task_exit();
}
