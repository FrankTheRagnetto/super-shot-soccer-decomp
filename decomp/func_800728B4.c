/* control_switch_human_team1 - Decides moment by moment which team-1 player the human controls: the one with the ball, the one about to receive it, otherwise the best placed one, and switches when the button is pressed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  pad02[0x04 - 0x02];
    s16 heading;
    u8  pad06[0x6C - 0x06];
    u16 unk6C;
    u8  pad6E[0xCC - 0x6E];
    u32 unkCC;
    u8  padD0[0x100 - 0xD0];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800E974D;
extern u16 D_8010284A;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
extern u16 D_800ECDFC[];
extern u16 D_800F0FB0[];

void control_give_team1();
void task_sleep();
int human_onball_input();
int human_offball_input();
u8 player_nearest_landing_selectable();
u8 player_best_to_control();
int player_behind_ball();
int angle_diff();
void player_task_restart();

void control_switch_human_team1(void) {
    u8 s0;
    s32 n;
    u8 t;
    Obj *s2;
    s16 h;

    for (;;) {
        if (D_800F0F42 >= 11 && D_800F0F42 < 23) {
            s0 = D_800F0F42;
            control_give_team1(s0);
            s2 = &D_800F7D28[s0];
            if (s0 != 11) {
                while (s0 == D_800F0EE5 && human_onball_input(s2, s0, 1) != 1) {
                    task_sleep(1);
                }
            } else if (D_800F0EE5 == s0) {
                do {
                    task_sleep(1);
                } while (s0 == D_800F0EE5);
            }
            task_sleep(1);
            continue;
        }
        if (D_800F0EE5 >= 11 && D_800F0EE5 < 23) {
            s0 = D_800F0EE5;
            control_give_team1(s0);
            s2 = &D_800F7D28[s0];
            while (s0 != D_800F0F42 && s0 == D_800F0EE5) {
                if (human_offball_input(s2, s0, 1, 0) == 1) {
                    break;
                }
                task_sleep(1);
            }
            continue;
        }
        if (D_800F7D28[23].unkCC < 10) {
            task_sleep(2);
            s0 = player_nearest_landing_selectable(12);
            n = D_800F7D28[23].unk6C;
        } else {
            t = player_best_to_control(12, 0x1F, 0);
            if (t < 0x17) {
                s0 = t;
            }
            n = 4;
        }
        if (s0 != D_800E974D) {
            control_give_team1(s0);
        }
        s2 = &D_800F7D28[s0];
        D_8010284A = 0x1F;
        while (D_800F0EE5 < 11 || D_800F0EE5 == 23) {
            if (n > 0) {
                do {
                    if (D_800F0EE5 >= 11 && D_800F0EE5 < 23) {
                        return;
                    }
                    if (human_offball_input(s2, s0, 1, 0) == 1) {
                        return;
                    }
                    if ((D_800ECDFC[1] & D_800F0FB0[1]) || (s2->flags & 0xA000) != 0x8000) {
                        s0 = player_best_to_control(12, s0, 0);
                        control_give_team1(s0);
                        s2 = &D_800F7D28[s0];
                        D_8010284A = 0x1F;
                        n = 30;
                    }
                    if (D_8010284A != 0x1F) {
                        s0 = D_8010284A;
                        n = 4;
                        control_give_team1(s0);
                        player_task_restart(s0);
                        break;
                    }
                    if (player_behind_ball(s0) == 1) {
                        n = 0;
                        break;
                    }
                    task_sleep(1);
                    n--;
                } while (n > 0);
            }
            if (n == 0) {
                t = player_best_to_control(12, 0x1F, 1);
                if (t < 0x17) {
                    if (!(s2->flags & 0x1000)) {
                        s0 = t;
                    } else {
                        h = angle_diff(D_800F9560[s0], D_800F7D28[23].heading);
                        if (D_800E9780[s0] > 0x12321 && h < 0x200) {
                            s0 = t;
                        }
                    }
                    if (s0 != D_800E974D) {
                        control_give_team1(s0);
                    }
                }
            }
            s2 = &D_800F7D28[s0];
            D_8010284A = 0x1F;
            task_sleep(1);
            n = 4;
        }
    }
}
