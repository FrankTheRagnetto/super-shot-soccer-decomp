/* special_offball_move_start - Starts the special move a player uses without having the ball: takes its price from the special bar, then sets off the right routine for its kind (charge, tackle, barrier, wall, wind, shockwave, power-up, goalkeeper move). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad0[2]; u8 state; u8 pad3[0x15]; s32 x18; s32 x1C; } Obj;
typedef struct { u8 pad0[0x18]; s32 x18; s32 x1C; u8 pad20[0xE0]; } Player;

extern u16 D_800FC360;
extern s32 D_800FC388[];
extern Player D_800F7D28[];
extern u8 D_800F0F42;

void D_800487F8();
void D_8004A680();
void D_8004A978();
void D_80049A68();
void D_8004A448();
void D_8004B380();
void D_8004B4F8();
void D_8004B1C0();

int fatal_error();
void task_start_arg1();
int task_start_arg2();
void task_sleep();
int player_attack_dir();
void player_task_start();
void special_gauge_spend();
void special_shot_start();
int special_offball_steer_loop();
void special_shockwave();

void special_offball_move_start(Obj *arg0, u8 arg1, u8 arg2) {
    s32 pri;
    s32 sel;
    s32 t;

    pri = 0xF;
    if (arg1 < 0xB) {
        pri = 0xE;
    }
    special_gauge_spend(arg1, arg2);
    D_800FC360 = arg1;
    sel = (u8)(arg2 / 3);
    switch (sel) {
    case 5:
        special_shot_start(arg1, arg2);
        arg0->state = 0x15;
        player_task_start(D_800487F8, arg0, arg1);
        while (arg0->state == 0x15) {
            task_sleep(1);
        }
        break;
    case 21:
        special_shot_start(arg1, arg2);
        arg0->state = 0x1B;
        player_task_start(D_8004A680, arg0, arg1);
        break;
    case 22:
        special_shot_start(arg1, arg2);
        arg0->state = 0x1B;
        player_task_start(D_8004A978, arg0, arg1);
        while (arg0->state == 0x1B) {
            task_sleep(1);
        }
        break;
    case 23:
        D_800FC388[0] = arg0->x18;
        D_800FC388[1] = arg0->x1C;
        D_800FC388[2] = 0xFFB33335;
        special_shot_start(arg1, arg2);
        task_start_arg2(D_80049A68, pri, arg1, arg2);
        special_offball_steer_loop(arg0, arg1, pri, sel);
        break;
    case 31:
        t = 0xB;
        if (arg1 < 0xB) {
            t = 0;
        }
        D_800FC388[0] = D_800F7D28[t].x18;
        D_800FC388[1] = D_800F7D28[t].x1C;
        D_800FC388[2] = 0;
        special_shot_start(arg1, arg2);
        task_start_arg2(D_80049A68, pri, arg1, arg2);
        break;
    case 24:
    case 25:
        D_800FC388[2] = 0x4CCCCB;
        D_800FC388[1] = 0;
        {
            s32 x = D_800F7D28[D_800F0F42].x18;
            if (player_attack_dir(arg1) == 0) {
                x += 0x555553;
            } else {
                x -= 0x555553;
            }
            D_800FC388[0] = x;
        }
        special_shot_start(arg1, arg2);
        task_start_arg2(D_80049A68, pri, arg1, arg2);
        break;
    case 26:
        special_shot_start(arg1, arg2);
        task_start_arg1(D_8004A448, pri, arg1);
        break;
    case 27:
        special_shot_start(arg1, arg2);
        special_shockwave(arg0, arg1);
        break;
    case 28:
        special_shot_start(arg1, arg2);
        task_start_arg1(D_8004B380, pri, arg1);
        task_sleep(1);
        special_offball_steer_loop(arg0, arg1, pri, sel);
        break;
    case 30:
        t = 0xB;
        if (arg1 < 0xB) {
            t = 0;
        }
        D_800FC360 = t;
        special_shot_start(t, arg2);
        task_start_arg1(D_8004B4F8, pri, t);
        break;
    case 32:
        special_shot_start(arg1, arg2);
        task_start_arg2(D_8004B1C0, pri, arg1, arg2);
        break;
    default:
        fatal_error(0x53, 0x33);
        break;
    }
}
