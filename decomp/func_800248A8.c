/* foul_card_check - After a foul, if it was bad enough, books or sends off the player who made it and plays the matching referee scene, then gets all players ready again. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef int s32; typedef unsigned int u32;
extern s8 D_800F7D10;
extern u8 D_800FB550;
extern u16 D_800E9658;
s32 player_yellow_card(u8);
s32 player_red_card(u8);
void task_sleep();
void task_pause(s32);
void task_resume(s32);
void match_scene_play_at_spot();
void match_kill_object_tasks(void);
void players_load_abilities(void);

void foul_card_check(u8 arg0, u8 arg1) {
    s32 r;
    u16 k;

    D_800FB550 = 0;
    if (D_800F7D10 >= 2) {
        if (D_800F7D10 == 2) {
            r = player_yellow_card(arg0);
            if (r > 0) {
                D_800FB550 = 1;
                if (r == 1) {
                    task_sleep(2);
                    k = (D_800E9658 & 1) + 0xA;
                    task_pause(0xA);
                    task_pause(0xB);
                    match_scene_play_at_spot(k, arg0, arg1, 0x2D);
                    task_resume(0xA);
                    task_resume(0xB);
                    task_sleep(1);
                } else {
                    task_sleep(2);
                    task_pause(0xA);
                    task_pause(0xB);
                    k = 0xE;
                    match_scene_play_at_spot(k, arg0, arg1, 0x2D);
                    task_resume(0xA);
                    task_resume(0xB);
                    task_sleep(1);
                }
            } else {
                task_sleep(2);
            }
        } else {
            if (player_red_card(arg0) > 0) {
                D_800FB550 = 1;
                task_sleep(2);
                k = (D_800E9658 & 1) | 0xC;
                match_scene_play_at_spot(k, arg0, arg1, 0x2D);
                task_sleep(1);
            } else {
                task_sleep(2);
            }
        }
        match_kill_object_tasks();
        players_load_abilities();
    } else {
        task_sleep(2);
    }
    D_800F7D10 = 0;
}
