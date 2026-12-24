/* goal_scene_task - The background job of the goal celebration: plays the goal jingle, flies the 3D pieces in, lines them up and sends them off, then drops in the new score and the scorer's details and keeps them on screen until the job is stopped. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F7C70;
extern s8 D_801034E8;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
void goal_scene_pieces_show(s32);
void goal_scene_side_pieces_show(int);
void music_request_play(u8, s8);
void task_sleep();
int goal_scene_pieces_move();
void fx_side_pieces_park();
int goal_scene_score_setup();
void goal_scene_info_setup();
int goal_scene_draw();
void goal_scene_score_draw();
void goal_scene_info_draw();
int goal_scene_side_pieces_wave();

void goal_scene_task(void)
{
    s32 r;
    s32 i;

    task_sleep(1);
    music_request_play(4, 0);
    goal_scene_pieces_move(0);
    fx_side_pieces_park();
    goal_scene_score_setup(D_800F0E90, D_800F0E92);
    if (D_800F7C70 == 0) {
        goal_scene_info_setup(0);
    } else {
        goal_scene_info_setup(1);
    }
    D_801034E8 = 0;
    goal_scene_pieces_show(1);
    goal_scene_side_pieces_show(0);
    goal_scene_draw();
    task_sleep(1);
    do {
        r = goal_scene_pieces_move(1);
        goal_scene_draw();
        task_sleep(1);
    } while (r != 0);
    goal_scene_pieces_move(2);
    do {
        r = goal_scene_pieces_move(3);
        goal_scene_draw();
        task_sleep(1);
    } while (r != 0);
    i = 0xE;
    do {
        i--;
        goal_scene_draw();
        task_sleep(1);
    } while (i >= 0);
    do {
        r = goal_scene_pieces_move(4);
        goal_scene_draw();
        task_sleep(1);
    } while (r != 0);
    D_801034E8 = 1;
    goal_scene_pieces_show(0);
    goal_scene_side_pieces_show(1);
    goal_scene_pieces_move(5);
    do {
        r = goal_scene_pieces_move(6);
        goal_scene_score_draw(1);
        goal_scene_info_draw(1);
        goal_scene_side_pieces_wave();
        goal_scene_draw();
        task_sleep(1);
    } while (r != 0);
    while (1) {
        goal_scene_score_draw(0);
        goal_scene_info_draw(0);
        goal_scene_side_pieces_wave();
        goal_scene_draw();
        task_sleep(1);
    }
}

void D_8008B024(void)
{
    s32 r;
    s32 i;

    music_request_play(4, 0);
    goal_scene_pieces_move(7);
    fx_side_pieces_park();
    goal_scene_score_setup(D_800F0E90, D_800F0E92);
    D_801034E8 = 0;
    goal_scene_pieces_show(1);
    goal_scene_side_pieces_show(0);
    goal_scene_draw();
    task_sleep(1);
    goal_scene_pieces_move(2);
    do {
        r = goal_scene_pieces_move(3);
        goal_scene_draw();
        task_sleep(1);
    } while (r != 0);
    i = 0x3B;
    do {
        i--;
        goal_scene_draw();
        task_sleep(1);
    } while (i >= 0);
    do {
        r = goal_scene_pieces_move(8);
        goal_scene_draw();
        task_sleep(1);
    } while (r != 0);
    D_801034E8 = 1;
    goal_scene_pieces_show(0);
    goal_scene_side_pieces_show(1);
    goal_scene_pieces_move(5);
    do {
        r = goal_scene_pieces_move(6);
        goal_scene_score_draw(1);
        goal_scene_side_pieces_wave();
        goal_scene_draw();
        task_sleep(1);
    } while (r != 0);
    while (1) {
        goal_scene_score_draw(0);
        goal_scene_side_pieces_wave();
        goal_scene_draw();
        task_sleep(1);
    }
}
