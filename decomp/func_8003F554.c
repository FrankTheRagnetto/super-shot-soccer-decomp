/* human_shoot_button - When the human presses shoot with the ball, starts the shot; in the opponents' half, holding the button fills the power bar (up to 16) for a stronger shot, in his own half he shoots at once. */
typedef unsigned char u8; typedef unsigned short u16;
typedef struct { u8 pad0[2]; u8 unk2; u8 pad3[0xBC]; u8 unkBF; } Obj;
extern u16 D_800F77BC[]; extern u16 D_800F7D0C[]; extern u8 D_800F0F42;
extern void D_8002F4EC(u16 *arg0, u8 arg1, u16);
void player_task_start(void *, Obj *, u8);
int obj_in_attacking_half(Obj *, u8);
void kick_charge_start(u8);
void shot_power_charge_78f0(u8);
void task_sleep(int);

void human_shoot_button(Obj *arg0, u8 arg1, u8 arg2) {
    arg0->unk2 = 0x16;
    player_task_start(D_8002F4EC, arg0, arg1);
    if (obj_in_attacking_half(arg0, arg1) == 0) {
        arg0->unkBF = 0;
        kick_charge_start(arg1);
        if (D_800F0F42 != arg1) goto end;
        while (D_800F7D0C[arg2] & D_800F77BC[arg2]) {
            shot_power_charge_78f0(arg1);
            task_sleep(1);
            if (D_800F0F42 != arg1) goto end;
        }
    } else {
        arg0->unkBF = 1;
    }
    while (D_800F0F42 == arg1) {
        task_sleep(1);
    }
end:
    task_sleep(1);
}
