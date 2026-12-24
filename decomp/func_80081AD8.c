/* keeper_continue_move - Lets a goalkeeper keep doing his current positioning move (small step or backpedal) for as long as the move chooser still picks that same move, breaking off at once if he must react to the ball. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;

s32 keeper_watch_and_react(void *, u8, s32);
s32 player_aim_waypoint(void *, u8, s32);
s32 angle_from_anchor(void *);
u16 keeper_position_move_pick(void *, u8, s32, s32);

void keeper_continue_move(void *obj, u8 id, u16 want) {
    s32 a;

    do {
        if (keeper_watch_and_react(obj, id, 1) == 1) {
            return;
        }
        a = player_aim_waypoint(obj, id, 0);
    } while (keeper_position_move_pick(obj, id, a, angle_from_anchor(obj)) == want);
}
