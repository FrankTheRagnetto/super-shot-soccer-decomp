/* match_play_task - The referee's main loop during play: reacts to everything that happens (passes, shots, loose balls, offside, fouls, goals, throw-ins, corners, goal kicks) and starts the right action or restart. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 unk0; u8 unk2; u8 unk3; u8 pad[0xFC]; } Player;
extern Player D_800F7D28[];
extern u8 D_800F7C5C, D_800F7C5A, D_8010285D, D_8010285C, D_800FB573, D_800E9620, D_800F7C70;
extern u8 D_800E9719, D_800E971A, D_800FB598, D_800F0F42, D_800F0EE5, D_800FB530, D_800FB540;
extern u16 D_800FB532, D_800FB536, D_800FB58C, D_800FB586, D_800FB588, D_800FB596, D_800FB538;
extern u16 D_800F9494, D_800F1070, D_800F77A8, D_800F0E90, D_800F0E92;
extern s32 D_800FB548[];
extern s32 D_800722FC, D_8007239C;
void restart_kickoff(s32); void music_request_play(s32, s32); void pass_receiver_lock(u8);
void team_positions_update_play(s32); s32 match_event_wait(s32); u8 offside_player_involved(void);
void offside_line_compute(s32); void offside_players_mark(s32, u8); void task_pause(s32);
void control_switch_task_team0(void); void marked_player_release_team0(void); void control_to_pass_receiver_team0(void);
void task_start(void *, s32); void one_two_receiver_set_team0(u8); void marked_players_release(void);
void control_switch_tasks_start(void); void crowd_react_miss(void); void keeper_hold_run(s32, s32);
void restart_foul_or_offside(s32, s32, s32); void restart_throw_in(s32, s32); void restart_corner(s32, s32);
void restart_goal_kick(s32, s32); u16 goal_scorer_resolve(s32); void goal_celebration_run(s32, u8);
void task_sleep(s32); s32 offside_reset(void); void control_switch_task_team1(void);
void marked_player_release_team1(void); void control_to_pass_receiver_team1(void); void one_two_receiver_set_team1(u8);

void match_play_task(void) {
    u16 i;
    u32 v;
    u16 old;

    D_800F7C5A = D_800F7C5C = 0x1F;
    D_8010285C = D_8010285D = 0x1F;
    D_800FB573 = 0;
    restart_kickoff(0);
    music_request_play(3, 1);
    D_800FB532 = D_800FB536;
    D_800FB536 = 9;
    for (;;) {
        switch (D_800FB58C) {
        case 0:
            D_8010285C = D_8010285D = 0x1F;
            D_800FB573 = 0;
            restart_kickoff(1);
            music_request_play(3, 1);
            break;
        case 10:
        case 11:
            D_800F7C70 = 0;
            D_800FB596 = D_800FB586;
            marked_players_release();
            offside_reset();
            D_800FB58C = 3;
            break;
        case 42:
        case 43:
            D_800F7C70 = 1;
            D_800FB596 = D_800FB586;
            marked_players_release();
            offside_reset();
            D_800FB58C = 3;
            break;
        case 4:
            pass_receiver_lock(D_800FB588);
        case 2:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            while (1) {
                D_800FB548[0]++;
                team_positions_update_play(0);
                offside_line_compute(0xC);
                if (D_800F0F42 == 0x17 && D_800F0EE5 == D_800F0F42 && D_800F1070 == D_800F77A8) {
                    marked_players_release();
                    offside_reset();
                    D_800FB58C = 3;
                    goto next;
                }
                if (match_event_wait(1) == 1) {
                    if ((u32)(D_800FB58C - 5) > 1) {
                        marked_players_release();
                    }
                    break;
                }
            }
            break;
        case 36:
            pass_receiver_lock(D_800FB588);
        case 34:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            while (1) {
                D_800FB548[1]++;
                team_positions_update_play(0);
                offside_line_compute(1);
                if (D_800F0F42 == 0x17 && D_800F0EE5 == D_800F0F42 && D_800F1070 == D_800F77A8) {
                    marked_players_release();
                    offside_reset();
                    D_800FB58C = 3;
                    goto next;
                }
                if (match_event_wait(1) == 1) {
                    if ((u32)(D_800FB58C - 0x25) > 1) {
                        marked_players_release();
                    }
                    break;
                }
            }
            break;
        case 3:
            D_800FB573 = 1;
            for (; team_positions_update_play(0), match_event_wait(1) != 1;) {
                v = offside_player_involved();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            D_800FB573 = 0;
            break;
        case 5:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB596 = D_800E9719 = D_800FB586;
            if (D_8010285C != D_800FB588) {
                if (D_8010285C < 0xB && D_800F7D28[D_8010285C].unk3 == 6) {
                    D_800F7D28[D_8010285C].unk3 = 2;
                }
                D_8010285C = D_800FB588;
                D_800F7D28[D_8010285C].unk3 = 7;
                D_800F7D28[D_8010285C].unk0 &= 0xFFF8;
            }
            D_800F7C5A = D_8010285C;
            task_pause(0xC);
            offside_line_compute(0xC);
            offside_players_mark(1, D_800FB586);
            if (match_event_wait(2) == 1) {
                control_switch_task_team0();
                marked_player_release_team0();
                D_800F7C5A = 0x1F;
                break;
            }
            D_800FB548[0] += 2;
            control_to_pass_receiver_team0();
            task_start(&D_800722FC, 0xC);
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 0xC;
            for (i = 0; i < D_800FB538; i++) {
                team_positions_update_play(0);
                D_800FB548[0]++;
                if (match_event_wait(1) == 1) break;
                v = offside_player_involved();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            D_800F7C5A = 0x1F;
            marked_player_release_team0();
            if (D_800FB58C != 0x30) {
                control_switch_task_team0();
            }
            break;
        case 37:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB596 = D_800E971A = D_800FB586;
            if (D_8010285D != D_800FB588) {
                if (D_8010285D < 0x17 && D_800F7D28[D_8010285D].unk3 == 6) {
                    D_800F7D28[D_8010285D].unk3 = 2;
                }
                D_8010285D = D_800FB588;
                D_800F7D28[D_8010285D].unk3 = 7;
                D_800F7D28[D_8010285D].unk0 &= 0xFFF8;
            }
            D_800F7C5C = D_800FB588;
            task_pause(0xD);
            offside_line_compute(1);
            offside_players_mark(0xC, D_800FB586);
            if (match_event_wait(2) == 1) {
                control_switch_task_team1();
                marked_player_release_team1();
                D_800F7C5C = 0x1F;
                break;
            }
            D_800FB548[1] += 2;
            control_to_pass_receiver_team1();
            task_start(&D_8007239C, 0xD);
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 0xC;
            for (i = 0; i < D_800FB538; i++) {
                team_positions_update_play(0);
                D_800FB548[1]++;
                if (match_event_wait(1) == 1) break;
                v = offside_player_involved();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            D_800F7C5C = 0x1F;
            marked_player_release_team1();
            if (D_800FB58C != 0x10) {
                control_switch_task_team1();
            }
            break;
        case 6:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB596 = D_800E9719 = D_800FB586;
            one_two_receiver_set_team0(D_800FB588);
            task_start(&D_800722FC, 0xC);
            offside_line_compute(0xC);
            offside_players_mark(1, D_800FB586);
            D_800FB538 = D_800F9494 + 6;
            for (i = 0; i < D_800FB538; i++) {
                team_positions_update_play(0);
                D_800FB548[0]++;
                if (match_event_wait(1) == 1) break;
                v = offside_player_involved();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if (i == D_800FB538) {
                D_800FB58C = 3;
            }

            D_800F7C5A = 0x1F;
            marked_player_release_team0();
            if (D_800FB58C != 0x30) {
                control_switch_task_team0();
            }
            break;
        case 38:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB596 = D_800E971A = D_800FB586;
            one_two_receiver_set_team1(D_800FB588);
            task_start(&D_8007239C, 0xD);
            offside_line_compute(1);
            offside_players_mark(0xC, D_800FB586);
            D_800FB538 = D_800F9494 + 6;
            for (i = 0; i < D_800FB538; i++) {
                team_positions_update_play(0);
                D_800FB548[1]++;
                if (match_event_wait(1) == 1) break;
                v = offside_player_involved();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if (i == D_800FB538) {
                D_800FB58C = 3;
            }

            D_800F7C5C = 0x1F;
            marked_player_release_team1();
            if (D_800FB58C != 0x10) {
                control_switch_task_team1();
            }
            break;
        case 7:
        case 8:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB596 = D_800E9719 = D_800FB586;
            offside_line_compute(0xC);
            offside_players_mark(1, D_800FB586);
        case 12:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            marked_players_release();
            control_switch_tasks_start();
            old = D_800FB58C;
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 8;
            for (i = 0; i < D_800FB538; i++) {
                team_positions_update_play(1);
                if (match_event_wait(1) == 1) break;
                v = offside_player_involved();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if ((old & 0x1F) == 8) {
                crowd_react_miss();
            }
            break;
        case 39:
        case 40:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB596 = D_800E971A = D_800FB586;
            offside_line_compute(1);
            offside_players_mark(0xC, D_800FB586);
        case 44:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            marked_players_release();
            control_switch_tasks_start();
            old = D_800FB58C;
            D_800FB58C = 3;
            D_800FB538 = D_800F9494 + 8;
            for (i = 0; i < D_800FB538; i++) {
                team_positions_update_play(1);
                if (match_event_wait(1) == 1) break;
                v = offside_player_involved();
                if (v != 0x1F) {
                    if ((D_800FB598 = D_800FB586 = v) < 0xB) {
                        D_800FB58C = 0x30;
                    } else {
                        D_800FB58C = 0x10;
                    }
                    break;
                }
            }
            if ((old & 0x1F) == 8) {
                crowd_react_miss();
            }
            break;
        case 9:
            D_800E9620 = 0;
            D_800F7C70 = 0;
            marked_players_release();
            D_800FB58C = 2;
            break;
        case 41:
            D_800E9620 = 1;
            D_800F7C70 = 1;
            marked_players_release();
            D_800FB58C = 0x22;
            break;
        case 14:
            keeper_hold_run(0, 0);
            break;
        case 46:
            keeper_hold_run(1, 0xB);
            break;
        case 19:
            restart_goal_kick(0, 0);
            break;
        case 51:
            restart_goal_kick(1, 0xB);
            break;
        case 17:
            restart_throw_in(0, 1);
            break;
        case 49:
            restart_throw_in(1, 0xC);
            break;
        case 18:
            restart_corner(0, 0);
            break;
        case 50:
            restart_corner(1, 0xB);
            break;
        case 20:
            D_800FB530 = 1;
            D_800FB586 = goal_scorer_resolve(0);
            D_800F0E90++;
            goal_celebration_run(0, D_800FB540);
            D_800FB530 = 0;
            D_800E9620 = 1;
            D_800F7C70 = 1;
            D_800FB58C = 0;
            task_sleep(2);
            break;
        case 52:
            D_800FB530 = 1;
            D_800FB586 = goal_scorer_resolve(1);
            D_800F0E92++;
            goal_celebration_run(1, D_800FB540);
            D_800FB530 = 0;
            D_800E9620 = 0;
            D_800F7C70 = 0;
            D_800FB58C = 0;
            task_sleep(2);
            break;
        case 15:
            restart_foul_or_offside(0xF, 0, 0);
            break;
        case 47:
            restart_foul_or_offside(0xF, 1, 0xB);
            break;
        case 16:
            restart_foul_or_offside(0x10, 0, 0);
            break;
        case 48:
            restart_foul_or_offside(0x10, 1, 0xB);
            break;
        }
    next:
        D_800FB532 = D_800FB536;
        D_800FB536 = 9;
    }
}
