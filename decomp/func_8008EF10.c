/* crowd_reaction_task - The background job that makes the crowd react to the match: cheering up at a shot, celebrating a goal, groaning at a miss, going quiet for a special shot, and reacting to a foul. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_8010C550;
extern u8 D_800F0F42;
void ambient_play(s32, s32, s32, s32);
void ambient_fade_to(s32, s32, s32);
void ambient_stop(s32);
void task_sleep();

void crowd_reaction_task(void) {
    s32 i;
    s32 s;

    while (1) {
        while (D_8010C550 == 0) {
            task_sleep(1);
        }
        switch (D_8010C550) {
        case 1:
            ambient_play(2, 0, 0x119, 1);
            ambient_play(3, 0, 0x119, 7);
            D_8010C550 = 0;
            for (i = 0; i < 60; i++) {
                if (D_800F0F42 != 0x17) {
                    ambient_play(5, 0, 0x119, 6);
                    break;
                }
                s = D_8010C550;
                switch (s) {
                case 2:
                    ambient_fade_to(3, 0x119, 0xF);
                    while (D_8010C550 == 2) {
                        task_sleep(1);
                    }
                    break;
                case 4:
                    ambient_play(4, 0, 0x119, 1);
                    D_8010C550 = 0;
                    i = 0;
                    do {
                        task_sleep(1);
                        i++;
                    } while (i < 60 && D_8010C550 == 0);
                    break;
                case 5:
                    if (i < 30) {
                        task_sleep(30 - i);
                    }
                    ambient_play(5, 0, 0x119, 6);
                    D_8010C550 = 0;
                    break;
                case 1:
                    D_8010C550 = 0;
                    i = 60;
                    break;
                }
                task_sleep(1);
                if (D_8010C550 != 0) {
                    break;
                }
            }
            ambient_fade_to(3, 0, 0x1E);
            ambient_stop(2);
            break;
        case 2:
            ambient_play(2, 0, 0x119, 1);
            ambient_play(3, 0, 0x119, 7);
            while (D_8010C550 == 2) {
                task_sleep(1);
            }
            ambient_fade_to(3, 0, 0x1E);
            break;
        case 3:
            ambient_fade_to(0, 0xC, 0x2D);
            ambient_fade_to(1, 0xC, 0x2D);
            D_8010C550 = 0;
            i = 0;
            do {
                task_sleep(1);
                i++;
            } while (i < 60 && D_8010C550 == 0);
            ambient_fade_to(0, 0x80, 0x3C);
            ambient_fade_to(1, 0x80, 0x3C);
            break;
        case 4:
            ambient_play(4, 0, 0x119, 1);
            ambient_play(3, 0, 0x119, 7);
            D_8010C550 = 0;
            i = 0;
            do {
                s = D_8010C550;
                switch (s) {
                case 2:
                    ambient_fade_to(3, 0x140, 0xF);
                    while (D_8010C550 == 2) {
                        task_sleep(1);
                    }
                    break;
                case 1:
                    ambient_play(2, 0, 0x140, 1);
                    ambient_fade_to(3, 0x140, 0xF);
                    for (i = 0; i < 60; i++) {
                        if (D_8010C550 == 2) {
                            task_sleep(0x78);
                        }
                        task_sleep(1);
                    }
                    break;
                case 5:
                    ambient_play(5, 0, 0x119, 6);
                    i = 60;
                    break;
                }
                task_sleep(1);
                i++;
            } while (i < 60);
            ambient_fade_to(3, 0, 0x1E);
            ambient_stop(2);
            break;
        case 5:
            while (D_8010C550 == 5) {
                task_sleep(1);
            }
            break;
        case 6:
            ambient_play(6, 0, 0x80, 6);
            D_8010C550 = 0;
            i = 0;
            do {
                task_sleep(1);
                i++;
            } while (i < 60 && D_8010C550 == 0);
            ambient_fade_to(6, 0, 0x1E);
            break;
        }
    }
}
