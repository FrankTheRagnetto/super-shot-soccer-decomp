/* competition_after_match - After each match decides what comes next in the competition: records the result, picks the next opponent, or sends the player to the winner's ending or the game-over screen. */
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;
extern u8 D_800ECDF9;
extern u16 D_800F0E8E;
extern u8 D_800F77AD;
extern u8 D_800F9550;
extern u16 D_800F0E90;
extern u16 D_800E9614;
extern u16 D_800F0E92;
extern u16 D_800E9616;
extern u16 D_800E971E;
extern u16 D_800E971C;
void func_80013324(s32);
void func_800137A0(void);
void func_80015C94(s32, s32);
void func_800176B8(u16);
void func_80017760(u16);
void func_80017808(u16);
void func_80017A70(void);
int func_80018CD0(s32, s32);
int func_80018E50();
void func_80018E70();
void func_800190CC(s32, s32, s32);
void func_80019618(void);
void func_8009688C(void);
void func_80018D08();
int func_80019000();
void func_800192BC();
int func_800175EC();
void func_80016C94();

s32 func_80017310(void) {
    s32 a;
    s32 b;
    s32 flag;
    u16 id;
    s32 ret;

    a = D_800F0E90 + D_800E9614;
    b = D_800F0E92 + D_800E9616;
    if (a == b) {
        flag = 2;
    } else {
        flag = a <= b;
    }
    id = D_800F0E8E;
    switch (D_800ECDF9) {
    case 1:
        func_80018D08(id, D_800F9550, flag);
        func_80019618();
        if (D_800F9550 < 3) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = func_80018CD0(id, D_800F9550);
            if (D_800F9550 == 3) {
                D_800F77AD = 0;
                func_8009688C();
                func_800137A0();
                func_80013324(3);
                if (D_800E971E < 0x23) {
                    func_80015C94(1, 2);
                } else {
                    func_80015C94(0, 2);
                }
                D_800F77AD = 0;
            }
            func_800192BC();
            if (D_800E971E < 0x23) {
                ret = 0;
            } else {
                goto fail;
            }
        } else if (flag != 0) {
            goto fail;
        } else if (D_800F9550 < 6) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = func_80018CD0(id, D_800F9550);
            func_800192BC();
            ret = 0;
        } else {
            func_800176B8(D_800E971C);
            ret = 2;
        }
        break;
    case 2:
        func_800190CC(id, D_800F9550, flag);
        func_80019618();
        if (D_800F9550 < 6) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = func_80019000(id, D_800F9550);
            func_800192BC();
            ret = 0;
        } else {
            D_800F77AD = 0;
            func_8009688C();
            func_800137A0();
            func_80013324(3);
            func_80016C94(0);
            if (func_800175EC() != 0) {
                goto fail;
            } else {
                func_80017760(D_800E971C);
                ret = 2;
            }
        }
        break;
    case 3:
        func_80018E70(id, D_800F9550);
        func_80019618();
        if (flag != 0) {
            goto fail;
        } else if (D_800F9550 < 3) {
            D_800F9550 = D_800F9550 + 1;
            D_800E971E = func_80018E50(id, D_800F9550);
            func_800192BC();
            ret = 0;
        } else {
            func_80017808(D_800E971C);
            ret = 2;
        }
        break;
    fail:
        func_800137A0();
        func_80017A70();
    case 0:
        ret = 1;
        break;
    }
    return ret;
}
