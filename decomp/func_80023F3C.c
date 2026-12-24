/* shootout_kick_run - Runs one kick of the penalty shoot-out: places ball, kicker and goalkeeper, waits for the shot, decides whether it was scored or missed, makes the crowd react and updates the shoot-out score. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800E9620;
extern s8 D_800ECDC8;
extern u8 D_800F7C5A;
extern u8 D_800F7C5C;
extern u8 D_800F7C70;
extern u8 D_800FB558[];
extern u8 D_800FB568[];
extern s8 D_800FB574;
extern u16 D_800FB536;
extern u8 D_800F0F42;
extern u8 D_800FB53C;
extern u8 D_800FB53D;
extern u16 D_800FB59A;
extern u16 D_800FB59C;
extern u8 D_800F0FA7;
extern u8 D_800F0EE5;
extern u8 D_800F7CD6;
extern u16 D_800FB534;
extern u16 D_800E9614;
extern u16 D_800E9616;
void task_kill(s32);
void players_anim_blend_clear(void);
void restart_prepare(u8);
void restart_play_on(s8);
void shootout_record_kick(s8);
int penalty_shootout_setup();
void match_objects_reset(s8);
void players_start_all_tasks(void);
void match_kill_object_tasks(void);
void controlled_set_team0(u8, s8);
void controlled_set_team1(u8, s8);
void camera_script_start(u16);
void crowd_react_calm(void);
void crowd_react_goal(void);
void crowd_react_miss(void);
void task_sleep();
int shootout_event_next();
void GsSetLsMatrix_v2();
int fade_out_black_wait();
int task_exit();

void shootout_kick_run(void) {
    s32 r;
    u16 i;
    s8 c;

    D_800F7C5C = 0x1F;
    D_800F7C5A = 0x1F;
    restart_prepare(0);
    D_800ECDC8 = 0;
    D_800FB536 = 8;
    match_objects_reset(1);
    players_start_all_tasks();
    D_800F0F42 = 0x17;
    D_800FB59A = D_800FB558[D_800FB53C];
    D_800FB59C = D_800FB568[D_800FB53D];
    camera_script_start(0x2A);
    if (D_800F0FA7 != 0) {
        D_800E9620 = 0;
        D_800F7C70 = 0;
        penalty_shootout_setup(1);
        controlled_set_team0(D_800FB59A, 0xB);
        D_800F0EE5 = D_800FB59A;
        task_sleep(1);
        controlled_set_team1(0xB, 5);
    } else {
        D_800E9620 = 1;
        D_800F7C70 = 1;
        penalty_shootout_setup(0xC);
        controlled_set_team1(D_800FB59C, 0xB);
        D_800F0EE5 = D_800FB59C;
        task_sleep(1);
        controlled_set_team0(0, 5);
    }
    task_sleep(2);
    players_anim_blend_clear();
    task_sleep(8);
    GsSetLsMatrix_v2(1);
    D_800F7CD6 = 1;
    if (D_800FB534 == 0) {
        task_sleep(0x3C);
    } else {
        task_sleep(0x1E);
    }
    restart_play_on(1);
    do {
        task_sleep(1);
        c = (s8)shootout_event_next();
    } while (c != 3 && c != 4);
    task_sleep(2);
    do {
        task_sleep(1);
        r = 0;
        c = (s8)shootout_event_next();
        switch ((s8)(c - 8)) {
        case 0:
        case 7:
        case 8:
        case 9:
            r = 1;
            crowd_react_miss();
            break;
        case 5:
        case 6:
            r = 2;
            crowd_react_goal();
            break;
        case 2:
        case 10:
            r = 3;
            crowd_react_miss();
            break;
        }
    } while (r <= 0);
    if (r >= 3) {
        r = 1;
        for (i = 0; i < 7; i++) {
            c = (s8)shootout_event_next();
            if ((u32)(c - 15) < 3 || c == 8) {
                r = 1;
                break;
            }
            if (c == 13) {
                r = 2;
                break;
            }
            task_sleep(1);
        }
    }
    if (r == 1) {
        shootout_record_kick(0);
    } else {
        if (D_800F0FA7 != 0) {
            D_800E9614++;
        } else {
            D_800E9616++;
        }
        shootout_record_kick(1);
    }
    task_sleep(0x2D);
    crowd_react_calm();
    fade_out_black_wait(4);
    D_800FB574 = 1;
    task_kill(9);
    match_kill_object_tasks();
    task_exit();
}
