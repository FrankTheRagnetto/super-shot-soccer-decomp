/* match_flow_task - Runs a whole match from start to finish: kick-off scene, two halves, extra time and penalty shoot-out if needed, then the winner or draw scene and the result screen. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: The local `k` (`k = 0;` at the top of the function), used once far below as `side(k)` where a plain 0 would do.
   Why: Without it 469 of the 473 words come out identical. gcc hands out the registers of that stretch by how long each value lives, and the original order needs the zero to live one instruction longer than a plain 0 does. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u16 D_800E9614;
extern u16 D_800E9616;
extern u8 D_800E9620;
extern u16 D_800E962C;
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
extern u8 D_800F0E96;
extern u8 D_800F0E9C;
extern u8 D_800F0EE4;
extern u8 D_800F0FA7;
extern u8 D_800F7852;
extern s8 D_800F7C18;
extern u8 D_800F7C70;
extern u8 D_800F7C7C;
extern u16 D_800FB534;
extern u8 D_800FB53C;
extern u8 D_800FB53D;
extern u8 D_800FB53E;
extern u8 D_800FB53F;
extern u16 D_800FB542;
extern s32 D_800FB548[2];
extern s8 D_800FB574;
extern s8 D_800FB584;
extern u16 D_800FB590;
extern s16 D_800FB592;
extern s16 D_800FB594;
extern u8 D_80102C98[2][5];

void task_start();
void task_sleep();
void task_exit();
void period_end_whistle(s8);
s32 match_period_wait_end();
void half_time_break(void);
void match_play_task();
void match_event_listen_stop(void);
void match_period_reset(s8);
void match_reset_score(void);
void shootout_kick_run();
void team_active_lists_build(void);
s32 shootout_is_decided(void);
void teams_refresh_for_restart();
void replay_pause_task();
void match_kill_object_tasks(void);
void match_event_announce_current(s32);
void result_screen_run(void);
void overlay_objects_stop_c(void);
s32 music_request_play(u8, s8);
void music_request_stop(void);
void sfx_play(s32);
void ambient_start_crowd(void);
void ambient_stop_crowd(void);
s32 match_scene_play(u16, u16, u8, u8);
void match_scene_stop(void);
void fade_out_black_wait();

static __inline__ void side(s32 v) { D_800E9620 = v; D_800F7C70 = v; }
void match_flow_task(void)
{
    s32 i;
    s32 j;
    s32 k;

    k = 0;
    match_reset_score();
    D_800F0FA7 = 0;
    D_800F0E96 = 0;
    D_800FB548[0] = D_800FB548[1] = 0;
    D_800FB594 = 0;
    D_800FB592 = 0;
    match_period_reset(0);
    D_800F7852 = 2;
    D_800E974C = 1;
    D_800E974D = 12;
    D_800F7C70 = D_800E9620 = 0;
    D_800FB584 = 1;
    if (D_800F7C18 != 1) {
        music_request_play(2, 1);
        D_800FB584 = match_scene_play(0x12, 0x1E, 0, 1);
        if (D_800FB584 == 1) {
            fade_out_black_wait(2);
        } else {
            task_sleep(2);
        }
        music_request_stop();
    }
    D_800F7852 = 0;
    teams_refresh_for_restart(0);
    task_start(match_play_task, 3);
    task_start(replay_pause_task, 4);
    match_period_wait_end(0);
    match_event_listen_stop();
    match_event_announce_current(8);
    period_end_whistle(0);
    D_800F0FA7 = 1;
    D_800FB584 = 1;
    half_time_break();
    side(1);
    D_800F0E96++;
    match_period_reset(1);
    D_800F7852 = 0;
    sfx_play(1);
    task_start(match_play_task, 3);
    task_start(replay_pause_task, 4);
    match_period_wait_end(0);
    sfx_play(1);
    match_event_listen_stop();
    if (D_800F0E90 == D_800F0E92 && D_800E962C + D_800F7C7C != 0) {
        match_event_announce_current(9);
        period_end_whistle(0);
        if (D_800E962C != 0) {
            D_800F0FA7 = 0;
            half_time_break();
            side(k);
            D_800F0E96++;
            match_period_reset(1);
            D_800F7852 = 0;
            task_start(match_play_task, 3);
            task_start(replay_pause_task, 4);
            if (match_period_wait_end(1) != 1) {
                match_event_listen_stop();
                match_event_announce_current(8);
                period_end_whistle(0);
                D_800F0FA7 = 1;
                side(1);
                D_800F0E96++;
                task_sleep(15);
                match_period_reset(1);
                D_800F7852 = 0;
                task_start(match_play_task, 3);
                task_start(replay_pause_task, 4);
                if (match_period_wait_end(1) != 1) {
                    sfx_play(1);
                    match_event_listen_stop();
                }
            }
            if (D_800F0E90 != D_800F0E92 || D_800F7C7C == 0) {
                goto end;
            }
            match_event_announce_current(9);
            period_end_whistle(0);
        }
        if (D_800F7C7C != 0) {
            D_800F0EE4 = 0x1F;
            D_800F0E9C = 0x1F;
            match_kill_object_tasks();
            D_800F7852 = 0;
            task_start(replay_pause_task, 4);
            team_active_lists_build();
            task_sleep(30);
            ambient_start_crowd();
            music_request_play(3, 1);
            D_800FB534 = D_800FB590 = D_800FB542 = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    D_80102C98[i][j] = 0;
                }
            }
            while (1) {
                match_period_reset(0);
                D_800F0E96 = 4;
                D_800F0FA7 = 1;
                task_start(shootout_kick_run, 3);
                while (D_800FB574 != 1) {
                    task_sleep(1);
                }
                match_event_listen_stop();
                if (shootout_is_decided() == 1) {
                    break;
                }
                match_period_reset(0);
                D_800F0E96 = 5;
                D_800F0FA7 = 0;
                task_start(shootout_kick_run, 3);
                while (D_800FB574 != 1) {
                    task_sleep(1);
                }
                match_event_listen_stop();
                if (shootout_is_decided() == 1) {
                    break;
                }
                if (D_800FB542 < 4) {
                    D_800FB542++;
                    D_800FB590++;
                } else {
                    D_800FB590 = 0;
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 5; j++) {
                            D_80102C98[i][j] = 0;
                        }
                    }
                }
                D_800FB53C++;
                if (D_800FB53C >= D_800FB53E) {
                    D_800FB53C = 0;
                }
                D_800FB53D++;
                if (D_800FB53D >= D_800FB53F) {
                    D_800FB53D = 0;
                }
                D_800FB534++;
            }
            match_event_announce_current(9);
            period_end_whistle(1);
            music_request_play(2, 0);
            if (D_800E9614 > D_800E9616) {
                goto win;
            }
            goto lose;
        }
    }
end:
    match_event_announce_current(9);
    period_end_whistle(1);
    if (D_800F0E90 + D_800E9614 == D_800F0E92 + D_800E9616) {
        match_scene_play(0x15, 0x1E, D_800F0FA7, 1);
    } else {
        music_request_play(2, 0);
        if (D_800F0E90 + D_800E9614 > D_800F0E92 + D_800E9616) {
        win:
            side(0);
            match_scene_play(0x14, 0x1E, D_800F0FA7, 1);
        } else {
        lose:
            side(1);
            match_scene_play(0x14, 0x1E, D_800F0FA7 ^ 1, 1);
        }
    }
    match_scene_play(0x16, 0x1E, 0, 1);
    D_800F0FA7 = 0;
    ambient_stop_crowd();
    match_scene_play(0x1B, 0x1E, 0, 1);
    result_screen_run();
    overlay_objects_stop_c();
    match_scene_stop();
    music_request_stop();
    task_exit();
}
