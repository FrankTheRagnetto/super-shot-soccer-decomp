/* replay_goal_play - Shows the replay of a goal twice from different randomly chosen cameras, with the special-shot effects replayed too; the player can change camera with up or down on the pad, or skip it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef union { s16 v; struct { u8 a; u8 b; } c; } Tick;
typedef struct { u8 a; u8 b; u8 c; } Trio;

extern u8 D_800E9664;
extern u8 D_800F7C70;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u16 D_800F0FB0[];
extern u16 D_800FB58E;
extern u8 D_800FBE4C;
extern s8 D_800FBE4D;
extern s8 D_800FBE4E;
extern Tick D_800FBE50;
extern u16 D_800FBE52;
extern u16 D_800FBE58;
extern u16 D_800FBE5A;
extern u16 D_800FC1BC[];
extern u8 D_800FC1C0[];
extern s8 D_800FC1C2[];
extern u16 D_800FC1DA;
extern s8 D_800FC1DC;
extern Trio D_800FC374[2];
extern void D_800514F8(void);

void task_start_arg3(void (*)(void), s32, s32, s32, s32);
void task_sleep(s32);
s32 skip_button_pressed(s32);
s32 replay_wait_or_skip(u16);
void match_freeze();
void match_unfreeze(void);
void replay_frame_show(Tick);
void special_shots_cancel(s32);
void replay_special_end_normal(u8, s32);
void replay_special_end_interrupted(u8, s32);
void special_palette_swap_on(void);
void special_palette_restore(void);
u8 rand_below(u8);
void camera_script_start(u16);
s32 stub_8008BC34(void);
void stub_8008BC3C(void);
void fade_in_black(s32);
void fade_out_black_wait(s32);

void replay_goal_play(void) {
    u8 prev[2];
    s32 round;
    u8 cam;
    u16 k;
    s32 pad;
    u8 now;

    D_800FC1DA = 0x100;
    D_800FBE4D = 1;
    match_freeze(1);
    stub_8008BC34();
    if (D_800FBE5A == 0) {
        D_800FBE52 = 0x77;
    } else {
        D_800FBE52 = D_800FBE5A - 1;
    }
    if (D_800FBE4E == 1) {
        D_800FBE58 = D_800FBE5A;
    } else {
        D_800FBE58 = 0;
    }
    fade_in_black(0xF);
    D_800FC1DC = 0;
    cam = 0;
    round = 0;
    do {
        prev[0] = prev[1] = 0x6A;
        D_800FBE50.v = D_800FBE58 << 8;
        replay_frame_show(D_800FBE50);
        k = rand_below(8) + round * 8;
        if ((D_800FB58E == 5 || D_800FB58E == 9) && k == 2) {
            k = 3;
        }
        if ((D_800FB58E == 3 || D_800FB58E == 8 || D_800FB58E == 1 || D_800FB58E == 4 || D_800FB58E == 6) && k == 7) {
            k = 1;
        }
        camera_script_start(k);
        if (replay_wait_or_skip(4) == -1) {
            break;
        }
        while (skip_button_pressed(0) != 1) {
            if (D_800E9664 != 0) {
                switch (D_800E9664) {
                case 3:
                    if (D_800F7C70 == 0) {
                        pad = D_800F955C;
                    } else {
                        pad = D_800F955D;
                    }
                    break;
                case 1:
                    pad = D_800F955C;
                    break;
                case 2:
                    pad = D_800F955D;
                    break;
                }
                if (D_800F0FB0[pad] & 0x5000) {
                    k = ((k + 1) & 7) + round * 8;
                    if ((D_800FB58E == 5 || D_800FB58E == 9) && k == 2) {
                        k = 3;
                    }
                    if ((D_800FB58E == 3 || D_800FB58E == 8) && k == 7) {
                        k = 8;
                    }
                    camera_script_start(k);
                }
            }
            replay_frame_show(D_800FBE50);
            if (prev[0] != D_800FC1C0[0]) {
                prev[0] = D_800FC1C0[0];
                if (prev[0] != 0x6A) {
                    task_start_arg3(D_800514F8, 0xA, D_800FC1C2[0] & 0x7F, prev[0], D_800FC1BC[0]);
                    D_800FC374[0].a = prev[0] / 3;
                    D_800FC374[0].c = prev[0];
                } else {
                    if (D_800FC1C2[0] >= 0) {
                        replay_special_end_normal(D_800FC1C2[0] & 0x7F, D_800FC374[0].c);
                    } else {
                        replay_special_end_interrupted(D_800FC1C2[0] & 0x7F, D_800FC374[0].c);
                    }
                    D_800FC374[0].a = 0x6A;
                    D_800FC374[0].c = 0x6A;
                }
            }
            if (prev[1] != D_800FC1C0[1]) {
                prev[1] = D_800FC1C0[1];
                if (prev[1] != 0x6A) {
                    task_start_arg3(D_800514F8, 0xB, D_800FC1C2[1] & 0x7F, prev[1], D_800FC1BC[1]);
                    D_800FC374[1].a = prev[1] / 3;
                    D_800FC374[1].c = prev[1];
                } else {
                    if (D_800FC1C2[1] >= 0) {
                        replay_special_end_normal(D_800FC1C2[1] & 0x7F, D_800FC374[1].c);
                    } else {
                        replay_special_end_interrupted(D_800FC1C2[1] & 0x7F, D_800FC374[1].c);
                    }
                    D_800FC374[1].a = 0x6A;
                    D_800FC374[1].c = 0x6A;
                }
            }
            if (cam != D_800FBE4C) {
                cam = D_800FBE4C;
                if (cam == 1) {
                    special_palette_swap_on();
                } else {
                    special_palette_restore();
                }
            }
            D_800FBE50.v += D_800FC1DA;
            if (D_800FBE50.c.b >= 0x78) {
                D_800FBE50.c.b = 0;
            }
            if (D_800FBE50.c.b == D_800FBE52) {
                break;
            }
            task_sleep(1);
        }
        special_shots_cancel(1);
        if (replay_wait_or_skip(4) == -1) {
            break;
        }
        round++;
    } while (round < 2);
    fade_out_black_wait(0xF);
    special_shots_cancel(1);
    stub_8008BC3C();
    match_unfreeze();
}
