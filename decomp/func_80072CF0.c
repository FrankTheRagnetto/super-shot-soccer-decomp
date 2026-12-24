/* control_switch_cpu_team0 - Decides moment by moment which team-0 player is the computer's key player: the one with the ball, the one about to receive it, otherwise the best placed one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  pad02[0x04 - 0x02];
    s16 heading;
    u8  pad06[0x6C - 0x06];
    u8  unk6C;
    u8  pad6D[0xCC - 0x6D];
    u32 unkCC;
    u8  padD0[0x100 - 0xD0];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800E974C;
extern u16 D_80102848;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];

void control_give_team0_cpu();
void task_sleep();
int ai_onball_control();
int ai_offball_control();
u8 player_nearest_landing_selectable();
u8 player_best_to_control();
int player_behind_ball();
int angle_diff();
void player_task_restart();

void control_switch_cpu_team0(void) {
    u8 s1;
    u8 s2;
    u8 s0;
    Obj *s3;
    s16 t;

    for (;;) {
        if (D_800F0F42 < 11) {
            s1 = D_800F0F42;
            control_give_team0_cpu(s1);
            s3 = &D_800F7D28[s1];
            if (s1 != 0) {
                while (s1 == D_800F0EE5 && ai_onball_control(s3, s1) != 1) {
                    task_sleep(1);
                }
            } else if (D_800F0EE5 == 0) {
                do {
                    task_sleep(1);
                } while (s1 == D_800F0EE5);
            }
            task_sleep(1);
            continue;
        }
        if (D_800F0EE5 < 11) {
            s1 = D_800F0EE5;
            control_give_team0_cpu(s1);
            s3 = &D_800F7D28[s1];
            while (s1 != D_800F0F42 && s1 == D_800F0EE5 && ai_offball_control(s3, s1) != 1) {
                task_sleep(1);
            }
            continue;
        }
        if (D_800F7D28[23].unkCC < 10) {
            task_sleep(2);
            s1 = player_nearest_landing_selectable(1);
            s2 = D_800F7D28[23].unk6C;
        } else {
            s0 = player_best_to_control(1, 0x1F, 0);
            s2 = 4;
            if (s0 < 0x17) {
                s1 = s0;
            }
        }
        if (s1 != D_800E974C) {
            control_give_team0_cpu(s1);
        }
        s3 = &D_800F7D28[s1];
        D_80102848 = 0x1F;
        if (D_800F0EE5 < 11) {
            continue;
        }
        for (;;) {
            while (s2 != 0) {
                if (D_800F0EE5 < 11) {
                    return;
                }
                if (ai_offball_control(s3, s1) == 1) {
                    return;
                }
                if (player_behind_ball(s1) == 1) {
                    break;
                }
                if ((s3->flags & 0xA000) != 0x8000) {
                    break;
                }
                if (D_80102848 != 0x1F) {
                    s1 = D_80102848;
                    s2 = 4;
                    control_give_team0_cpu(s1);
                    player_task_restart(s1);
                    D_80102848 = 0x1F;
                }
                task_sleep(1);
                s2--;
            }
            s0 = player_best_to_control(1, 0x1F, 1);
            if (s0 < 0x17) {
                if (s3->flags & 0x1000) {
                    t = angle_diff(D_800F9560[s1], D_800F7D28[23].heading);
                    if (D_800E9780[s1] > 0x12321 && t < 0x200) {
                        s1 = s0;
                    }
                } else {
                    s1 = s0;
                }
            }
            if (s1 != D_800E974C) {
                control_give_team0_cpu(s1);
            }
            s3 = &D_800F7D28[s1];
            D_80102848 = 0x1F;
            task_sleep(1);
            s2 = 4;
            if (D_800F0EE5 < 11) {
                break;
            }
        }
    }
}
