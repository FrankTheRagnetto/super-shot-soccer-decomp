/* special_onball_start - Starts the special shot or move a player has chosen with the ball: takes its price from the team's special bar and launches the routine for that kind, waiting until it is under way or over. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad0[2]; u8 state; u8 pad3[0xBF - 3]; u8 unkBF; u8 padC0[0xD1 - 0xC0]; u8 kick; } Obj;

extern u8 D_800F0F42;

void D_80046C20();
void D_800474A8();
void D_8004703C();
void D_800476E0();
void D_80049074();
void D_800479D8();
void D_80048EA8();
void D_80048428();
void D_80049478();
void D_800482E8();
void D_80048244();
void D_80047F84();
void D_80048B38();
void D_8004B1C0();

void fatal_error();
void task_start_arg2();
void task_sleep();
void player_task_start();
void special_gauge_spend();
void special_shot_start();
void special_move_steer_loop();
void special_steer_run();

void special_onball_start(Obj *arg0, u8 arg1, u8 arg2) {
    s32 pri;
    s32 pri2;
    s32 sel;

    special_gauge_spend(arg1, arg2);
    if (arg1 < 0xB) {
        pri2 = 0xA;
        pri = 0xE;
    } else {
        pri2 = 0xB;
        pri = 0xF;
    }
    sel = (u8)(arg2 / 3);
    switch (sel) {
    case 0:
    case 1:
    case 2:
    case 6:
        arg0->state = 0x16;
        arg0->kick = arg2;
        player_task_start(D_80046C20, arg0, arg1);
        while (D_800F0F42 == arg1) {
            task_sleep(1);
        }
        break;
    case 4:
        arg0->state = 0x1C;
        arg0->kick = arg2;
        player_task_start(D_800474A8, arg0, arg1);
        while (D_800F0F42 == arg1 && arg0->state == 0x1C) {
            task_sleep(1);
        }
        break;
    case 7:
        special_shot_start(arg1, arg2);
        while (D_800F0F42 == arg1) {
            task_sleep(1);
        }
        break;
    case 3:
    case 8:
    case 18:
        arg0->state = 0x16;
        arg0->kick = arg2;
        player_task_start(D_8004703C, arg0, arg1);
        while (D_800F0F42 == arg1) {
            task_sleep(1);
        }
        break;
    case 9:
        arg0->kick = arg2;
        player_task_start(D_800476E0, arg0, arg1);
        while (D_800F0F42 == arg1) {
            task_sleep(1);
        }
        break;
    case 10:
        arg0->state = 0x1C;
        arg0->kick = arg2;
        player_task_start(D_80049074, arg0, arg1);
        while (arg0->state == 0x1C && arg1 == D_800F0F42) {
            task_sleep(1);
        }
        break;
    case 11:
        arg0->kick = arg2;
        player_task_start(D_800479D8, arg0, arg1);
        while (D_800F0F42 == arg1) {
            task_sleep(1);
        }
        special_move_steer_loop(arg0, arg1, pri2, sel);
        break;
    case 12:
        special_steer_run(arg0, arg1, arg2);
        break;
    case 13:
        special_shot_start(arg1, arg2);
        task_start_arg2(D_80048EA8, pri, arg0, arg1);
        special_move_steer_loop(arg0, arg1, pri2, sel);
        break;
    case 14:
        arg0->kick = arg2;
        arg0->state = 0x1C;
        player_task_start(D_80048428, arg0, arg1);
        while (arg2 == arg0->kick && arg0->state == 0x1C) {
            task_sleep(1);
        }
        break;
    case 15:
        arg0->kick = arg2;
        arg0->unkBF = 0;
        arg0->state = 0x1C;
        player_task_start(D_80049478, arg0, arg1);
        while (arg0->unkBF == 0 && arg0->state == 0x1C) {
            task_sleep(1);
        }
        break;
    case 16:
        arg0->kick = arg2;
        arg0->state = 0x1A;
        player_task_start(D_800482E8, arg0, arg1);
        task_start_arg2(D_80048244, pri, arg0, arg1);
        while (arg0->state == 0x1A) {
            task_sleep(1);
        }
        break;
    case 17:
        arg0->kick = arg2;
        player_task_start(D_80047F84, arg0, arg1);
        while (D_800F0F42 == arg1) {
            task_sleep(1);
        }
        break;
    case 19:
        special_shot_start(arg1, arg2);
        task_start_arg2(D_80048B38, pri, arg0, arg1);
        task_sleep(8);
        break;
    case 32:
        special_shot_start(arg1, arg2);
        task_start_arg2(D_8004B1C0, pri, arg1, arg2);
        break;
    case 20:
    case 29:
        special_shot_start(arg1, arg2);
        break;
    default:
        fatal_error(0x53, 0x32);
        break;
    }
}
