/* match_scene_play_at_spot - Plays a scripted scene around the spot where the play is, such as a goal celebration or a referee's card, freezing the match until the scene ends or a player skips it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8  pad0E[0x18 - 0x0E];
    s32 x; s32 y;
    u8  pad20[0x100 - 0x20];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0FA7;
extern s32 D_800DF2FC[];
extern u8 D_800F7852;
extern u8 D_800F7C70;
extern s16 D_8010C778;
extern u8 D_8010C77A;
extern u8 D_8010C77B;
extern u8 D_8010C77C;
extern s32 D_8010C784;
extern s8 D_8010C7AB;
extern s32 D_8010C7AC;
extern s32 D_8010C7B0;
extern s8 D_8010C7B4;
extern s32 D_80092BA0;
void task_start(int, int);
void task_resume(s32);
void task_pause(s32);
void task_kill(s32);
s32 skip_button_pressed(u8);
void match_kill_object_tasks(void);
void match_scene_stop(void);
void scene_sort_team0_by_ball(void);
void scene_sort_team1_by_ball(void);
int task_sleep();
int fade_out_black_wait();

void match_scene_play_at_spot(u16 arg0, u8 arg1, u8 arg2, u16 arg3) {
    D_8010C77A = arg1;
    D_8010C77B = arg1;
    D_8010C77C = arg2;
    D_8010C7AC = D_800F7D28[D_800F0F42].x;
    D_8010C7B0 = D_800F7D28[D_800F0F42].y;
    if ((u16)(arg0 - 10) < 8) {
        if (D_8010C7AC > 0x1155559) {
            D_8010C7AC = 0x1155559;
        }
        if (D_8010C7AC < -0x1155559) {
            D_8010C7AC = -0x1155559;
        }
    } else {
        if (D_8010C7AC > 0x16AAAAD) {
            D_8010C7AC = 0x16AAAAD;
        }
        if (D_8010C7AC < -0x16AAAAD) {
            D_8010C7AC = -0x16AAAAD;
        }
    }
    if (D_8010C7B0 < -0xCCCAAD) {
        D_8010C7B0 = -0xCCCAAD;
    }
    if (D_8010C7B0 > 0xCCCAAD) {
        D_8010C7B0 = 0xCCCAAD;
    }
    if (D_800F7D28[0].x > 0x1B9C000) {
        D_800F7D28[0].x = 0x1B9C000;
    }
    if (D_800F7D28[11].x < -0x1B9C000) {
        D_800F7D28[11].x = -0x1B9C000;
    }
    task_pause(2);
    task_pause(4);
    match_kill_object_tasks();
    task_kill(0xC);
    task_kill(0xD);
    D_800F7852 = 2;
    scene_sort_team0_by_ball();
    scene_sort_team1_by_ball();
    if (D_800F0FA7 == 0 && D_800F7C70 != 0) {
        D_8010C7AB = 1;
    } else if (D_800F0FA7 != 0 && D_800F7C70 == 0) {
        D_8010C7AB = 1;
    } else {
        D_8010C7AB = 0;
    }
    D_8010C7B4 = 1;
    D_8010C778 = 4;
    D_8010C784 = D_800DF2FC[arg0];
    task_start((int)&D_80092BA0, 7);
    task_sleep(1);
    while (D_8010C7B4 == 1) {
        if (arg3 != 0) {
            arg3--;
        } else if (skip_button_pressed(0) == 1) {
            break;
        }
        task_sleep(1);
    }
    fade_out_black_wait(4);
    match_scene_stop();
    task_resume(2);
    task_resume(4);
}
