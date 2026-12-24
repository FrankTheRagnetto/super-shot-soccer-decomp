/* crowd_reaction_task - The background job that makes the crowd react to the match: cheering up at a shot, celebrating a goal, groaning at a miss, going quiet for a special shot, and reacting to a foul. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_8010C550;
extern u8 D_800F0F42;
void func_8008E0E4(s32, s32, s32, s32);
void func_8008E288(s32, s32, s32);
void func_8008E3B8(s32);
void func_800149AC();

void func_8008EF10(void) {
    s32 i;
    s32 s;

    while (1) {
        while (D_8010C550 == 0) {
            func_800149AC(1);
        }
        switch (D_8010C550) {
        case 1:
            func_8008E0E4(2, 0, 0x119, 1);
            func_8008E0E4(3, 0, 0x119, 7);
            D_8010C550 = 0;
            for (i = 0; i < 60; i++) {
                if (D_800F0F42 != 0x17) {
                    func_8008E0E4(5, 0, 0x119, 6);
                    break;
                }
                s = D_8010C550;
                switch (s) {
                case 2:
                    func_8008E288(3, 0x119, 0xF);
                    while (D_8010C550 == 2) {
                        func_800149AC(1);
                    }
                    break;
                case 4:
                    func_8008E0E4(4, 0, 0x119, 1);
                    D_8010C550 = 0;
                    i = 0;
                    do {
                        func_800149AC(1);
                        i++;
                    } while (i < 60 && D_8010C550 == 0);
                    break;
                case 5:
                    if (i < 30) {
                        func_800149AC(30 - i);
                    }
                    func_8008E0E4(5, 0, 0x119, 6);
                    D_8010C550 = 0;
                    break;
                case 1:
                    D_8010C550 = 0;
                    i = 60;
                    break;
                }
                func_800149AC(1);
                if (D_8010C550 != 0) {
                    break;
                }
            }
            func_8008E288(3, 0, 0x1E);
            func_8008E3B8(2);
            break;
        case 2:
            func_8008E0E4(2, 0, 0x119, 1);
            func_8008E0E4(3, 0, 0x119, 7);
            while (D_8010C550 == 2) {
                func_800149AC(1);
            }
            func_8008E288(3, 0, 0x1E);
            break;
        case 3:
            func_8008E288(0, 0xC, 0x2D);
            func_8008E288(1, 0xC, 0x2D);
            D_8010C550 = 0;
            i = 0;
            do {
                func_800149AC(1);
                i++;
            } while (i < 60 && D_8010C550 == 0);
            func_8008E288(0, 0x80, 0x3C);
            func_8008E288(1, 0x80, 0x3C);
            break;
        case 4:
            func_8008E0E4(4, 0, 0x119, 1);
            func_8008E0E4(3, 0, 0x119, 7);
            D_8010C550 = 0;
            i = 0;
            do {
                s = D_8010C550;
                switch (s) {
                case 2:
                    func_8008E288(3, 0x140, 0xF);
                    while (D_8010C550 == 2) {
                        func_800149AC(1);
                    }
                    break;
                case 1:
                    func_8008E0E4(2, 0, 0x140, 1);
                    func_8008E288(3, 0x140, 0xF);
                    for (i = 0; i < 60; i++) {
                        if (D_8010C550 == 2) {
                            func_800149AC(0x78);
                        }
                        func_800149AC(1);
                    }
                    break;
                case 5:
                    func_8008E0E4(5, 0, 0x119, 6);
                    i = 60;
                    break;
                }
                func_800149AC(1);
                i++;
            } while (i < 60);
            func_8008E288(3, 0, 0x1E);
            func_8008E3B8(2);
            break;
        case 5:
            while (D_8010C550 == 5) {
                func_800149AC(1);
            }
            break;
        case 6:
            func_8008E0E4(6, 0, 0x80, 6);
            D_8010C550 = 0;
            i = 0;
            do {
                func_800149AC(1);
                i++;
            } while (i < 60 && D_8010C550 == 0);
            func_8008E288(6, 0, 0x1E);
            break;
        }
    }
}
