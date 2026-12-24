/* shot_power_charge - When the human presses the charged-kick button with the ball, starts the kick and raises its power while the button is held (8 power levels). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { char p0[2]; u8 x2; char p1[0xBF - 3]; u8 xBF; u8 xC0; } S;
extern u8 D_800F0F42; extern u16 D_800F77C4[]; extern u16 D_800F77BC[];
void D_8002F298(void);
void player_task_start(void (*)(void), S *, u8); void task_sleep(s32);
void shot_power_charge(S *arg0, u8 arg1, u8 arg2) {
    arg0->xBF = 0;
    arg0->xC0 = 0;
    arg0->x2 = 0x16;
    player_task_start(D_8002F298, arg0, arg1);
    while (D_800F0F42 == arg1) {
        task_sleep(1);
        if (!(D_800F77C4[arg2] & D_800F77BC[arg2])) {
            break;
        }
        arg0->xC0 += 3;
    }
}
