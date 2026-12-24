/* control_switch_loop_team0 - The never-ending background job that keeps choosing which team-0 player is under control, with the human rules if a controller drives the team and the computer rules otherwise. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 b[0x100]; } Obj;
extern s8 D_800F955C, D_800F955D;
extern u8 D_800E974C, D_800E974D;
extern Obj D_800F7D28[];
void control_switch_human_team0(); void control_switch_cpu_team0(); void control_switch_human_team1(); void control_switch_cpu_team1(); void task_sleep();
int human_offball_input(); int ai_offball_control();

void control_switch_loop_team0(void) {
    while (1) {
        if (D_800F955C != -1) control_switch_human_team0();
        else control_switch_cpu_team0();
    }
}
void control_switch_loop_team1(void) {
    while (1) {
        if (D_800F955D != -1) control_switch_human_team1();
        else control_switch_cpu_team1();
    }
}
void controlled_player_loop_team0(void) {
    s32 n;
    Obj *o;
    while (1) {
        n = D_800E974C;
        o = &D_800F7D28[n];
        while (1) {
            if (D_800F955C != -1) {
                if (human_offball_input(o, n, 0, 0) == 1) break;
            } else {
                if (ai_offball_control(o, n) == 1) break;
            }
            task_sleep(1);
        }
    }
}
void controlled_player_loop_team1(void) {
    s32 n;
    Obj *o;
    while (1) {
        n = D_800E974D;
        o = &D_800F7D28[n];
        while (1) {
            if (D_800F955D != -1) {
                if (human_offball_input(o, n, 1, 0) == 1) break;
            } else {
                if (ai_offball_control(o, n) == 1) break;
            }
            task_sleep(1);
        }
    }
}
