/* goal_celebration_run - After a goal stops play, makes the crowd cheer, shows the goal banner with the scorer and plays a celebration scene, with a different version for own goals. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
extern u8 D_800E9620;
extern u8 D_800ECDF8;
extern u8 D_800F0E96;
extern u8 D_800F7C70;
extern u16 D_800FB586;
extern u16 D_800FB58E;
extern u8 D_800FBE5C;
extern u8 D_800F0F42;
extern VECTOR D_800E9638;
extern u16 D_800F0FAE;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
void ball_pos_save();
void restart_prepare(u8);
int player_attack_dir();
u16 point_box_region(s32, s32, s32, s32, s32, s32);
void special_shots_cancel(s32);
u8 rand_below(u8);
void camera_cutscene_end(void);
void goal_scene_start(void);
void goal_scene_stop(void);
void own_goal_scene_start(void);
void overlay_objects_stop_b(void);
void crowd_react_goal(void);
void task_sleep();
void match_scene_play_at_spot();

void goal_celebration_run(u8 id, u8 mode) {
    s32 x;
    s32 z;
    s32 nz;
    s32 k;

    D_800F7C70 = D_800E9620 = id;
    D_800ECDF8 = 0;
    ball_pos_save(-0x1D11110);
    restart_prepare(0);
    crowd_react_goal();
    D_800FBE5C = 2;
    task_sleep(0xA);
    if (D_800F0F42 == D_800FB586) {
        D_800FB58E = 9;
    } else {
        x = D_800E9638.vy;
        z = D_800E9638.vz;
        nz = -z;
        if (player_attack_dir(D_800FB586) != 1) {
            x = -x;
            nz = z;
        }
        D_800FB58E = point_box_region(x, nz, 0x111110C, 0x17FFFF9, -0xAAAAA7, 0xAAAAA7);
    }
    if (mode == 0) {
        goal_scene_start();
        task_sleep(0x32);
        special_shots_cancel(1);
        k = rand_below(8);
        if (D_800F0FAE > 0x2800 && D_800F0E96 != 0) {
            if (id == 0 && D_800F0E90 <= D_800F0E92) {
                k = 8;
            }
            if (id == 1 && D_800F0E90 >= D_800F0E92) {
                k = 8;
            }
        }
        if (id == 0) {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 1;
            }
            if (D_800FB586 == 0) {
                k = 3;
            }
            match_scene_play_at_spot(k, (u8)D_800FB586, 0, 0xA);
        } else {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 0xC;
            }
            if (D_800FB586 == 0xB) {
                k = 3;
            }
            match_scene_play_at_spot(k, (u8)D_800FB586, 0xB, 0xA);
        }
        goal_scene_stop();
    } else {
        own_goal_scene_start();
        task_sleep(0x32);
        special_shots_cancel(1);
        if (id == 0) {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 0xC;
            }
            match_scene_play_at_spot(9, (u8)D_800FB586, 0xB, 0xA);
        } else {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 1;
            }
            match_scene_play_at_spot(9, (u8)D_800FB586, 0, 0xA);
        }
        overlay_objects_stop_b();
        D_800E9620 = id;
        D_800F7C70 = id;
    }
    task_sleep(1);
    D_800FBE5C = 3;
    task_sleep(1);
    camera_cutscene_end();
}
