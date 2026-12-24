/* keeper_ball_meet_point_set - Chooses the spot where the goalkeeper goes to meet the ball (the first point he can reach in time, the nearest point of the ball's path, where it crosses his goal line or where it passes level with him) and says whether he can get there. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent;
extern Ent D_800F7918[];
int fixed_mul();
int keeper_nearest_to_loose_ball();
u32 keeper_first_reachable_ball_frame();
u32 keeper_nearest_ball_frame();
int keeper_target_set_clamped();
int ball_forecast_enters_own_goal();
int ball_path_cross_goal_line();
int ball_path_level_with_keeper();
u32 obj_dist2_to_target();

s32 keeper_ball_meet_point_set(u8 *arg0, u8 arg1, u8 arg2) {
    s32 r;
    s32 h;
    u32 idx;
    s32 ok;
    s32 buf[2];

    r = -1;
    h = fixed_mul(0xF5C28, *(s32 *)(arg0 + 0x64));
    if (arg2 != 2 && keeper_nearest_to_loose_ball(arg0, arg1) == 0) {
        arg2 = 2;
    }
    switch (arg2) {
    case 2:
        idx = keeper_first_reachable_ball_frame(arg0, arg1, h);
        if (idx < 6) {
            idx = keeper_nearest_ball_frame(arg0, arg1, h);
        }
        arg0[0xC0] = idx;
        keeper_target_set_clamped(arg0, D_800F7918[idx].a, D_800F7918[idx].b);
        ok = D_800F7918[idx].c < h;
        goto check;
    case 4:
        if (ball_forecast_enters_own_goal(arg1, buf) != 0) {
            goto c4ok;
        }
    case 3:
        idx = keeper_nearest_ball_frame(arg0, arg1, h);
        arg0[0xC0] = idx;
        keeper_target_set_clamped(arg0, D_800F7918[idx].a, D_800F7918[idx].b);
        r = 0;
        break;
    c4ok:
        if (ball_path_cross_goal_line(arg0, arg1, 0x1B33334, 0x2AAAA9) != 0) {
            goto set8c;
        }
        goto chk;
    case 5:
        if (ball_forecast_enters_own_goal(arg1, buf) != 0) {
            if (ball_path_level_with_keeper(arg0, arg1, *(s32 *)(arg0 + 0x1C), 0x111110, 0x199999) == 0) {
                goto chk;
            }
        }
    set8c:
        idx = keeper_nearest_ball_frame(arg0, arg1, h);
        arg0[0xC0] = idx;
        *(s32 *)(arg0 + 0x8C) = D_800F7918[idx].a;
        *(s32 *)(arg0 + 0x90) = D_800F7918[idx].b;
        r = 0;
        break;
    chk:
        ok = obj_dist2_to_target(arg0) < 0x4840;
    check:
        if (ok) {
            r = 0;
        }
        break;
    case 6:
        idx = keeper_nearest_ball_frame(arg0, arg1, h);
        arg0[0xC0] = idx;
        keeper_target_set_clamped(arg0, D_800F7918[idx].a, D_800F7918[idx].b);
        r = 0;
        break;
    }
    return r;
}
