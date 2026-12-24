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

void func_80073EA4();
void func_800149AC();
int func_8003E630();
int func_8003E9E4();
u8 func_800739C0();
u8 func_8007350C();
int func_80073428();
int func_8004CB38();
void func_8002E960();

void func_800728B4(void) {
    u8 s0;
    s32 n;
    u8 t;
    Obj *s2;
    s16 h;

    for (;;) {
        if (D_800F0F42 >= 11 && D_800F0F42 < 23) {
            s0 = D_800F0F42;
            func_80073EA4(s0);
            s2 = &D_800F7D28[s0];
            if (s0 != 11) {
                while (s0 == D_800F0EE5 && func_8003E630(s2, s0, 1) != 1) {
                    func_800149AC(1);
                }
            } else if (D_800F0EE5 == s0) {
                do {
                    func_800149AC(1);
                } while (s0 == D_800F0EE5);
            }
            func_800149AC(1);
            continue;
        }
        if (D_800F0EE5 >= 11 && D_800F0EE5 < 23) {
            s0 = D_800F0EE5;
            func_80073EA4(s0);
            s2 = &D_800F7D28[s0];
            while (s0 != D_800F0F42 && s0 == D_800F0EE5) {
                if (func_8003E9E4(s2, s0, 1, 0) == 1) {
                    break;
                }
                func_800149AC(1);
            }
            continue;
        }
        if (D_800F7D28[23].unkCC < 10) {
            func_800149AC(2);
            s0 = func_800739C0(12);
            n = D_800F7D28[23].unk6C;
        } else {
            t = func_8007350C(12, 0x1F, 0);
            if (t < 0x17) {
                s0 = t;
            }
            n = 4;
        }
        if (s0 != D_800E974D) {
            func_80073EA4(s0);
        }
        s2 = &D_800F7D28[s0];
        D_8010284A = 0x1F;
        while (D_800F0EE5 < 11 || D_800F0EE5 == 23) {
            if (n > 0) {
                do {
                    if (D_800F0EE5 >= 11 && D_800F0EE5 < 23) {
                        return;
                    }
                    if (func_8003E9E4(s2, s0, 1, 0) == 1) {
                        return;
                    }
                    if ((D_800ECDFC[1] & D_800F0FB0[1]) || (s2->flags & 0xA000) != 0x8000) {
                        s0 = func_8007350C(12, s0, 0);
                        func_80073EA4(s0);
                        s2 = &D_800F7D28[s0];
                        D_8010284A = 0x1F;
                        n = 30;
                    }
                    if (D_8010284A != 0x1F) {
                        s0 = D_8010284A;
                        n = 4;
                        func_80073EA4(s0);
                        func_8002E960(s0);
                        break;
                    }
                    if (func_80073428(s0) == 1) {
                        n = 0;
                        break;
                    }
                    func_800149AC(1);
                    n--;
                } while (n > 0);
            }
            if (n == 0) {
                t = func_8007350C(12, 0x1F, 1);
                if (t < 0x17) {
                    if (!(s2->flags & 0x1000)) {
                        s0 = t;
                    } else {
                        h = func_8004CB38(D_800F9560[s0], D_800F7D28[23].heading);
                        if (D_800E9780[s0] > 0x12321 && h < 0x200) {
                            s0 = t;
                        }
                    }
                    if (s0 != D_800E974D) {
                        func_80073EA4(s0);
                    }
                }
            }
            s2 = &D_800F7D28[s0];
            D_8010284A = 0x1F;
            func_800149AC(1);
            n = 4;
        }
    }
}
