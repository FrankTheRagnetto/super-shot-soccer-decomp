/* pass_to_receiver_task - Plays a pass: the player kicks the ball to the team-mate already chosen as receiver (ahead of him if he is running into the attacking third), then goes back to normal play. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef signed char s8;
typedef struct { s8 kind; u8 b1; u8 b2; u8 pl; u8 b4; u8 b5; } T;
extern T D_80102850[];
typedef struct { char pad[0x30]; int v; char pad2[0xCC]; } Pl;
extern Pl D_800F7D28[];
int player_reach_ball_for_kick(int, u8, int);
int ball_dir_to_lead_point(u8, int);
void player_pass_kick_move(int, u8, u8, int);
void player_task_restart(u8);
void pass_to_receiver_task(int arg0, u8 arg1) {
    int i = arg1 >= 11;
    u8 pl = D_80102850[i].pl;
    int v;
    if (player_reach_ball_for_kick(arg0, arg1, 0x1210) == 0) {
        v = 0;
        if (D_80102850[i].kind == 1) {
            v = D_800F7D28[pl].v;
        }
        player_pass_kick_move(arg0, arg1, pl, ball_dir_to_lead_point(pl, v));
    }
    player_task_restart(arg1);
}
