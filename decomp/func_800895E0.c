/* result_screen_run - Shows the score screen at half time and at the end of a match (goals per period and the match statistics), lets the player pick between the goal list and continuing, and returns when he continues. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_80098FAC[];
extern u16 D_800F0FB0[2];

void fade_in_black();
void script_start();
void result_goals_by_period_draw();
void result_match_stats_draw();
void task_sleep();
u16 sprite_get_clut_y();
void goal_scene_pieces_move();
void goal_scene_side_pieces_show();
void goal_scene_side_pieces_flatten();
void goal_scene_side_pieces_wave();
void goal_scene_draw();
void sfx_play();
void sprite_set_field56();
void result_goal_list_scroll();
void script_stop();

void result_screen_run(void)
{
    s32 cur;
    s32 prev;
    u16 a;
    u16 b;

    fade_in_black(0xF);
    script_start(D_80098FAC, 0);
    prev = 0;
    result_goals_by_period_draw();
    cur = 0;
    result_match_stats_draw();
    task_sleep(1);
    a = sprite_get_clut_y(9);
    b = sprite_get_clut_y(8) - 1;
    goal_scene_pieces_move(9);
    goal_scene_side_pieces_show(1);
    goal_scene_side_pieces_flatten();
    while (1) {
        result_goals_by_period_draw();
        result_match_stats_draw();
        goal_scene_side_pieces_wave();
        goal_scene_draw();
        if (D_800F0FB0[0] & 0x8000) {
            cur = 0;
        } else if (D_800F0FB0[0] & 0x2000) {
            cur = 1;
        } else if (D_800F0FB0[0] & 0x10) {
            cur = 1;
            if (cur == prev) {
                sfx_play(5);
            }
        }
        if (cur != prev) {
            sfx_play(5);
            prev = cur;
            if (cur == 0) {
                sprite_set_field56(9, a);
                sprite_set_field56(8, (u16)(b + 1));
            } else {
                sprite_set_field56(9, (u16)(a + 1));
                sprite_set_field56(8, b);
            }
        }
        if (D_800F0FB0[0] & 0x40) {
            sfx_play(3);
            task_sleep(1);
            if (cur == 1) {
                break;
            }
            result_goal_list_scroll();
            script_start(D_80098FAC, 0);
            result_goals_by_period_draw();
            result_match_stats_draw();
        }
        task_sleep(1);
    }
    goal_scene_side_pieces_show(0);
    goal_scene_pieces_move(5);
    script_stop();
}
