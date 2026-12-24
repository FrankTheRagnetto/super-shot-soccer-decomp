/* special_player_powerup - A special that boosts the controlled player's abilities by 60% for up to 5 seconds, moving the boost when control switches. */
typedef unsigned char u8;
extern u8 D_800E974C;
extern u8 D_800E974D;
void func_8004B47C(u8, int);
int func_8004E218(u8);
void func_800149AC(int);
void func_80045ADC(u8);
void func_80014AE0(void);
void func_8004B380(u8 arg0) {
    int cur;
    u8 cv;
    int i;
    if (arg0 < 11) {
        cur = D_800E974C;
    } else {
        cur = D_800E974D;
    }
    func_8004B47C(cur, 0x1999);
    for (i = 0; i < 300; i++) {
        if (arg0 < 11) {
            cv = D_800E974C;
        } else {
            cv = D_800E974D;
        }
        if (cv != cur) {
            func_8004B47C(cur, 0x1000);
            func_8004B47C(cv, 0x1999);
            cur = cv;
        }
        if (func_8004E218(arg0) == 0) break;
        func_800149AC(1);
    }
    func_8004B47C(cur, 0x1000);
    func_80045ADC(arg0);
    func_80014AE0();
}
