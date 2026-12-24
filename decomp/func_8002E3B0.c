/* player_behaviour_loop - A player's never-ending job: looks at what he has been told to do (run, wait, tackle, shoot...) and runs the matching behaviour. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
} Obj;

void player_take_restart_position(); void kickoff_take(); void player_free_play_move(); void keeper_position_behaviour();
void keeper_penalty_behaviour(); void pass_receiver_wait_and_meet(); void player_meet_incoming_ball(); void controlled_player_move_loop();
void throwin_take(); void corner_take(); void penalty_take(); void freekick_take();
void keeper_with_ball_behaviour(); void keeper_goal_kick_behaviour(); void player_run_route_loop(); void freekick_wall_player();
void one_two_return_pass_wait(); void task_sleep();

void player_behaviour_loop(Obj *obj, u8 idx) {
    for (;;) {
        obj->unk02 = obj->action;
        obj->flags &= 0xBFFF;
        switch (obj->unk02) {
        case 0:
            player_take_restart_position(obj, idx);
            break;
        case 1:
            kickoff_take(obj, idx);
            break;
        case 2:
        case 3:
            player_free_play_move(obj, idx);
            break;
        case 4:
            keeper_position_behaviour(obj, idx);
            break;
        case 5:
            keeper_penalty_behaviour(obj, idx);
            break;
        case 6:
            pass_receiver_wait_and_meet(obj, idx);
            break;
        case 7:
            player_meet_incoming_ball(obj, idx);
            break;
        case 8:
            controlled_player_move_loop(obj, idx);
            break;
        case 9:
            throwin_take(obj, idx);
            break;
        case 10:
            corner_take(obj, idx);
            break;
        case 11:
            penalty_take(obj, idx);
            break;
        case 12:
        case 13:
            freekick_take(obj, idx);
            break;
        case 14:
            keeper_with_ball_behaviour(obj, idx);
            break;
        case 15:
            keeper_goal_kick_behaviour(obj, idx);
            break;
        case 16:
        case 17:
            player_run_route_loop(obj, idx);
            break;
        case 18:
            freekick_wall_player(obj, idx);
            break;
        case 25:
            one_two_return_pass_wait(obj, idx);
            break;
        default:
            task_sleep(1);
            break;
        }
    }
}
