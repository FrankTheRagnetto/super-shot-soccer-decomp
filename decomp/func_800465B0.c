/* special_offball_steer_loop - Keeps a player moving while his no-ball special (kinds 23 and 28) is running: a human steers him with the d-pad, a computer player follows his own plan and, in kind 28, also lunges at the ball by himself. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u16 D_800E9750[];
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern void D_80034824();
int task_is_active();
void task_sleep();
int human_offball_input();
int pad_direction_world();
int point_behind_obj();
int human_defend_steer();
int stub_return_zero();
int auto_tackle_in_reach();
int player_task_start();

void special_offball_steer_loop(u16 *arg0, u8 arg1, s32 arg2, s32 arg3) {
    s32 r;
    s32 r2;
    s32 a;
    s32 res;
    u16 k;
    u8 e;
    u8 c;
    s32 buf[2];

    if (arg0[0] & 4) {
        k = arg0[0] & 3;
        while ((r = task_is_active(arg2)) == 1) {
            res = 0;
            if (arg3 == 0x1C) {
                human_offball_input(arg0, arg1, (u8)k, 0);
            } else {
                a = pad_direction_world(k);
                point_behind_obj(arg0, arg1, 0x88888, a, buf);
                if ((u32)(buf[1] + 0x15DDBB9) < 0x2BBB773 && a >= 0) {
                    res = human_defend_steer(arg0, arg1, a, k, r);
                }
                ((u8 *)arg0)[0xC9] = res;
            }
            task_sleep(1);
        }
    } else {
        while ((r2 = task_is_active(arg2)) == 1) {
            arg0[0x40] = D_800E9750[arg1];
            if (stub_return_zero(arg1) == 0) {
                ((u8 *)arg0)[0xC9] = 2;
            } else {
                ((u8 *)arg0)[0xC9] = r2;
            }
            if (arg3 == 0x1C && auto_tackle_in_reach(arg0, arg1) == 0) {
                ((u8 *)arg0)[2] = 0x1B;
                player_task_start(D_80034824, arg0, arg1);
                e = D_800F0EE5;
                c = D_800F7C71;
                task_sleep(1);
                while (((u8 *)arg0)[2] == 0x1B && e == D_800F0EE5 && c == D_800F7C71) {
                    task_sleep(1);
                }
            }
            task_sleep(1);
        }
    }
}
