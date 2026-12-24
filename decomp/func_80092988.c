/* match_scene_play - Starts a scripted match scene (kick-off intro, winner's or draw celebration, end of match, half time) and, for most of them, waits until it ends or the player skips it with Start/Cross; says whether it was skipped. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8 pad00[0x18];
    s32 x;
    s32 z;
    u8 pad20[0x100 - 0x20];
} Obj;

extern u8 D_800F0FA7;
extern u8 D_8010C77A;
extern u8 D_8010C77B;
extern u8 D_8010C77C;
extern s32 D_8010C7AC;
extern s32 D_8010C7B0;
extern u8 D_8010C790[];
extern u8 D_8010C7A0[];
extern u8 D_8010C7AB;
extern s8 D_8010C7B4;
extern s16 D_8010C778;
extern s32 D_8010C784;
extern s32 D_800DF2FC[];
extern u8 D_800F7852;
extern Obj D_800F7D28[];

void match_scene_task();
int players_ball_distances_update();
int scene_sort_team0_by_ball();
int scene_sort_team1_by_ball();
int task_start();
int task_sleep();
int skip_button_pressed();
int fade_out_black_wait();
int match_scene_stop();

s32 match_scene_play(u16 arg0, u16 arg1, u8 arg2, u8 arg3) {
    s32 ret;
    u16 i;

    ret = 0;
    if (D_800F0FA7 == 0) {
        D_8010C77A = 1;
    } else {
        D_8010C77A = 0xC;
    }
    D_8010C77C = 0x17;
    D_8010C77B = 0x17;
    D_8010C7AC = 0;
    D_8010C7B0 = 0;
    if (arg0 != 0x12) {
        for (i = 1; i < 11; i++) {
            D_8010C790[i - 1] = i;
        }
        for (i = 12; i < 22; i++) {
            D_8010C7A0[i - 12] = i;
        }
    } else {
        D_800F7D28[23].z = 0;
        D_800F7D28[23].x = 0;
        players_ball_distances_update();
        scene_sort_team0_by_ball();
        scene_sort_team1_by_ball();
    }
    D_8010C7AB = arg2;
    D_8010C7B4 = 1;
    D_8010C778 = 4;
    D_8010C784 = D_800DF2FC[arg0];
    task_start(match_scene_task, 7);
    D_800F7852 = 2;
    if ((u16)(arg0 - 0x1B) >= 2) {
        while (D_8010C7B4 == 1) {
            if (arg1 != 0) {
                arg1--;
            } else if (skip_button_pressed(arg3) == 1) {
                ret = 1;
                break;
            }
            task_sleep(1);
        }
        if (arg0 != 0x12) {
            fade_out_black_wait(4);
        }
        match_scene_stop();
    }
    return ret;
}
