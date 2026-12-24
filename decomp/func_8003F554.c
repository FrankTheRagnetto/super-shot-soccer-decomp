/* human_shoot_button - When the human presses shoot with the ball, starts the shot; in the opponents' half, holding the button fills the power bar (up to 16) for a stronger shot, in his own half he shoots at once. */
typedef unsigned char u8; typedef unsigned short u16;
typedef struct { u8 pad0[2]; u8 unk2; u8 pad3[0xBC]; u8 unkBF; } Obj;
extern u16 D_800F77BC[]; extern u16 D_800F7D0C[]; extern u8 D_800F0F42;
extern void D_8002F4EC(u16 *arg0, u8 arg1, u16);
void func_8002E9C0(void *, Obj *, u8);
int func_8004F4F8(Obj *, u8);
void func_800878B4(u8);
void func_800878F0(u8);
void func_800149AC(int);

void func_8003F554(Obj *arg0, u8 arg1, u8 arg2) {
    arg0->unk2 = 0x16;
    func_8002E9C0(D_8002F4EC, arg0, arg1);
    if (func_8004F4F8(arg0, arg1) == 0) {
        arg0->unkBF = 0;
        func_800878B4(arg1);
        if (D_800F0F42 != arg1) goto end;
        while (D_800F7D0C[arg2] & D_800F77BC[arg2]) {
            func_800878F0(arg1);
            func_800149AC(1);
            if (D_800F0F42 != arg1) goto end;
        }
    } else {
        arg0->unkBF = 1;
    }
    while (D_800F0F42 == arg1) {
        func_800149AC(1);
    }
end:
    func_800149AC(1);
}
