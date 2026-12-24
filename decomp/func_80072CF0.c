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

void func_80073EE8();
void func_800149AC();
int func_8003FE70();
int func_800402A4();
u8 func_800739C0();
u8 func_8007350C();
int func_80073428();
int func_8004CB38();
void func_8002E960();

void func_80072CF0(void) {
    u8 s1;
    u8 s2;
    u8 s0;
    Obj *s3;
    s16 t;

    for (;;) {
        if (D_800F0F42 < 11) {
            s1 = D_800F0F42;
            func_80073EE8(s1);
            s3 = &D_800F7D28[s1];
            if (s1 != 0) {
                while (s1 == D_800F0EE5 && func_8003FE70(s3, s1) != 1) {
                    func_800149AC(1);
                }
            } else if (D_800F0EE5 == 0) {
                do {
                    func_800149AC(1);
                } while (s1 == D_800F0EE5);
            }
            func_800149AC(1);
            continue;
        }
        if (D_800F0EE5 < 11) {
            s1 = D_800F0EE5;
            func_80073EE8(s1);
            s3 = &D_800F7D28[s1];
            while (s1 != D_800F0F42 && s1 == D_800F0EE5 && func_800402A4(s3, s1) != 1) {
                func_800149AC(1);
            }
            continue;
        }
        if (D_800F7D28[23].unkCC < 10) {
            func_800149AC(2);
            s1 = func_800739C0(1);
            s2 = D_800F7D28[23].unk6C;
        } else {
            s0 = func_8007350C(1, 0x1F, 0);
            s2 = 4;
            if (s0 < 0x17) {
                s1 = s0;
            }
        }
        if (s1 != D_800E974C) {
            func_80073EE8(s1);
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
                if (func_800402A4(s3, s1) == 1) {
                    return;
                }
                if (func_80073428(s1) == 1) {
                    break;
                }
                if ((s3->flags & 0xA000) != 0x8000) {
                    break;
                }
                if (D_80102848 != 0x1F) {
                    s1 = D_80102848;
                    s2 = 4;
                    func_80073EE8(s1);
                    func_8002E960(s1);
                    D_80102848 = 0x1F;
                }
                func_800149AC(1);
                s2--;
            }
            s0 = func_8007350C(1, 0x1F, 1);
            if (s0 < 0x17) {
                if (s3->flags & 0x1000) {
                    t = func_8004CB38(D_800F9560[s1], D_800F7D28[23].heading);
                    if (D_800E9780[s1] > 0x12321 && t < 0x200) {
                        s1 = s0;
                    }
                } else {
                    s1 = s0;
                }
            }
            if (s1 != D_800E974C) {
                func_80073EE8(s1);
            }
            s3 = &D_800F7D28[s1];
            D_80102848 = 0x1F;
            func_800149AC(1);
            s2 = 4;
            if (D_800F0EE5 < 11) {
                break;
            }
        }
    }
}
