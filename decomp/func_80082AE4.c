/* keeper_decide_reaction - Decides what the goalkeeper should do about the ball right now: nothing, go and play it away, make a save in one of four ways, chase the player with the ball or rush out at him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800F9458;
extern u8 D_800F0F42;
extern u32 D_800E9780[];
s32 ball_shown_no_special(void);
u8 special_shot_family_get(u8);
s32 ball_in_own_penalty_area(u8, s32);
s32 ball_in_keeper_box(u8);
s32 keeper_may_rush_out(u8);
u32 ball_frames_to_point();
s32 keeper_ball_clear_of_attackers(u8);
s32 ball_forecast_enters_own_goal(u8, u8 *);
s32 keeper_restart_role(u8);
s32 ball_path_cross_goal_line(u8 *, u8, s32, s32);
s32 ball_path_level_with_keeper(u8 *, s32, s32, s32, s32);
int keeper_nearest_to_loose_ball();
int keeper_carrier_unmarked_rush_ok();

u8 keeper_decide_reaction(u8 *p, u8 id, u8 *out, s32 mode)
{
    u8 r = 0;
    s32 k;
    s32 t;
    s32 v;

    k = (p[0xD3] << 12) + 0x199999;
    *out = 0x3C;
    if (D_800F0F42 == 0x17) {
        if (keeper_nearest_to_loose_ball(p, id) == 0) {
            if (ball_in_keeper_box(id) == 0) {
                if (keeper_restart_role(id) != 0) {
                    r = 2;
                } else {
                    r = D_800E9780[id] <= 0x48C83;
                }
            }
        } else {
            if (D_800E9780[id] <= 0x1C70E38) {
                if (keeper_restart_role(id) != 0) {
                    if (ball_path_cross_goal_line(p, id, 0x1C00000, 0x2AAAA9) == 0) {
                        if (ball_frames_to_point(p, id) < 0x2D) {
                            if (ball_forecast_enters_own_goal(id, out) == 0) r = 3;
                            if (keeper_ball_clear_of_attackers(id) == -1) r = 4;
                        }
                    } else if (ball_path_level_with_keeper(p, id, *(s32 *)(p + 0x1C), 0x111110, k) == 0) {
                        if (ball_frames_to_point(p, id) < 0x1E) {
                            if (keeper_ball_clear_of_attackers(id) == -1) r = 5;
                        }
                    } else {
                        if (D_800E9780[id] <= 0x28D70) {
                            if (D_800F9458 <= 0x3BFFF) r = 3;
                        }
                    }
                } else {
                    if (ball_path_cross_goal_line(p, id, 0x1C00000, 0x2AAAA9) == 0) {
                        if (ball_frames_to_point(p, id) < 0x1E) {
                            if (D_800E9780[id] <= 0x1C6E38) r = 1;
                        }
                    }
                }
            }
        }
    } else {
        t = keeper_restart_role(id);
        if (t == 1) {
            v = 0x199999;
            if (mode == t) v = 0x222221;
            if (ball_in_own_penalty_area(id, v) == 0) {
                if (special_shot_family_get(id) == 0x1E) {
                    r = 6;
                } else if (ball_shown_no_special() == t) {
                    if (keeper_carrier_unmarked_rush_ok(id) == 0) {
                        r = 6;
                    } else if (keeper_may_rush_out(id) == 0) {
                        r = 7;
                    }
                }
            }
        }
    }
    return r;
}
